/**
 * @file test_aceitacao_gui.cpp
 * @brief Testes de aceitação sobre a GUI Qt, com fechar e reabrir o app e conferir o arquivo SQLite.
 *
 * O app é montado como no @c main (app/src/main.cpp): pelas três funções de entrada,
 * com a família de views @c "qt" e a fábrica de repositórios SQLite apontando para um
 * banco temporário em @c bin/. As telas são dirigidas por um Roteiro, uma lista de
 * passos que um QTimer tenta a cada volta do laço de eventos, como no modo
 * @c --fumaca do @c gui_qt_demo: cada passo age sobre o diálogo modal aberto
 * (@c QApplication::activeModalWidget()) ou sobre uma janela visível, pelos nomes de
 * objeto dos campos.
 *
 * Cada cenário tem três fases:
 *  1. **Execução:** a ação pela GUI, até a saída pelo menu.
 *  2. **Fechar e reabrir:** tudo o que a montagem criou é destruído (a fábrica de GUI,
 *     que leva junto o QApplication criado por ela, os serviços, os repositórios e a
 *     conexão com o banco) e o app é montado de novo sobre o mesmo arquivo.
 *  3. **Verificação:** pela GUI reaberta (consulta) e direto no arquivo pela API do
 *     @c sqlite3, sem os mapeadores, para a verificação não depender do código testado.
 *
 * Roda sem monitor: @c QT_QPA_PLATFORM=offscreen é definido no início do @c main.
 * Compile com `make compile-test-aceitacao-gui` e execute com
 * `make run-test-aceitacao-gui`, a partir da raiz do projeto.
 */
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <sqlite3.h>
#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QPointer>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTimer>
#include "app/MotorSimulado.hpp"
#include "fabrica/EntradaDataAccess.hpp"
#include "fabrica/EntradaLogicaNegocio.hpp"
#include "gui/EntradaGui.hpp"
#include "historico/RegraTotalAteCapacidade.hpp"
#include "usuario/Sessao.hpp"
#include "usuario/Usuario.hpp"

namespace {

/** @brief Linhas de uma consulta ou de uma tabela da tela: cada linha é uma lista de textos. */
typedef std::vector<std::vector<std::string>> Linhas;

/**
 * @brief Encerra o teste com uma mensagem de falha.
 * @param mensagem O que deu errado.
 */
[[noreturn]] void falhar(const std::string& mensagem) {
    std::cerr << "test_aceitacao_gui: FALHOU: " << mensagem << std::endl;
    std::exit(1);
}

/**
 * @brief Confere uma condição e encerra o teste se ela for falsa.
 *
 * Ao contrário do @c assert, vale também com @c NDEBUG e diz o que falhou.
 *
 * @param condicao Condição esperada.
 * @param mensagem O que deu errado se a condição for falsa.
 */
void verificar(bool condicao, const std::string& mensagem) {
    if (!condicao) falhar(mensagem);
}

// ---------- Banco temporário e verificação direta no arquivo ----------

/**
 * @brief Caminho de um banco novo para o cenário, apagando o que sobrou de uma execução anterior.
 * @param cenario Nome do cenário (ex.: "cadastrar_pasto").
 * @return Caminho `bin/test_aceitacao_gui_<cenario>.db`, que ainda não existe.
 */
std::string bancoNovo(const std::string& cenario) {
    const std::string caminho = "bin/test_aceitacao_gui_" + cenario + ".db";
    std::remove(caminho.c_str());
    std::remove((caminho + "-journal").c_str());
    return caminho;
}

/**
 * @brief Executa um SELECT direto no arquivo pela API do sqlite3, sem os mapeadores.
 *
 * Abre o arquivo só para leitura, então não cria um banco se ele não existir.
 *
 * @param banco Caminho do arquivo SQLite.
 * @param sql   Consulta a executar.
 * @return As linhas devolvidas, com cada coluna em texto (NULL vira texto vazio).
 */
Linhas consultarBanco(const std::string& banco, const std::string& sql) {
    sqlite3* conexao = nullptr;
    if (sqlite3_open_v2(banco.c_str(), &conexao, SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
        sqlite3_close(conexao);
        falhar("nao abriu o banco " + banco);
    }
    sqlite3_stmt* comando = nullptr;
    if (sqlite3_prepare_v2(conexao, sql.c_str(), -1, &comando, nullptr) != SQLITE_OK) {
        const std::string erro = sqlite3_errmsg(conexao);
        sqlite3_close(conexao);
        falhar("SQL invalido (" + erro + "): " + sql);
    }
    Linhas linhas;
    while (sqlite3_step(comando) == SQLITE_ROW) {
        std::vector<std::string> linha;
        for (int coluna = 0; coluna < sqlite3_column_count(comando); ++coluna) {
            const unsigned char* texto = sqlite3_column_text(comando, coluna);
            linha.push_back(texto != nullptr ? reinterpret_cast<const char*>(texto) : "");
        }
        linhas.push_back(linha);
    }
    sqlite3_finalize(comando);
    sqlite3_close(conexao);
    return linhas;
}

// ---------- Roteiro das telas ----------

/**
 * @brief Lista de passos que dirige as telas Qt enquanto o app roda.
 *
 * Um QTimer, filho do QApplication da montagem atual, tenta o passo da vez a cada
 * volta. Um passo devolve @c true quando encontrou o que esperava e agiu; aí o
 * roteiro passa ao próximo. Se um passo não acontecer em ESPERA_MAXIMA voltas, o
 * teste falha com a descrição dele. Como o temporizador é filho do QApplication,
 * cada montagem precisa do seu roteiro.
 */
class Roteiro {
public:
    /** @brief Um passo: tenta agir e devolve @c true se agiu. */
    typedef std::function<bool()> Tentativa;

    /** @brief Cria um roteiro vazio. */
    Roteiro() : passos(), atual(0), voltas(0), relogio(nullptr) {}

    /** @brief Cópia proibida: o temporizador guarda um ponteiro para este roteiro. */
    Roteiro(const Roteiro&) = delete;

    /** @brief Atribuição proibida: o temporizador guarda um ponteiro para este roteiro. */
    Roteiro& operator=(const Roteiro&) = delete;

    /** @brief Destrutor: para o temporizador, se ele ainda existir (some junto com o QApplication). */
    ~Roteiro() {
        if (relogio != nullptr) relogio->stop();
    }

    /**
     * @brief Acrescenta um passo ao fim do roteiro.
     * @param descricao Texto mostrado se o passo não acontecer.
     * @param tentativa Ação do passo.
     * @return O próprio roteiro, para encadear.
     */
    Roteiro& passo(const std::string& descricao, const Tentativa& tentativa) {
        passos.push_back(Passo{descricao, tentativa});
        return *this;
    }

    /** @brief Liga o temporizador no QApplication atual; chame depois de montar o app. */
    void iniciar() {
        verificar(QApplication::instance() != nullptr, "roteiro iniciado sem QApplication");
        relogio = new QTimer(QApplication::instance());
        QObject::connect(relogio.data(), &QTimer::timeout, relogio.data(), [this]() { avancar(); });
        relogio->start(INTERVALO_MS);
    }

    /**
     * @brief Informa se todos os passos aconteceram.
     * @return @c true se o roteiro chegou ao fim.
     */
    bool concluido() const { return atual == passos.size(); }

private:
    /** @brief Intervalo entre as tentativas, em milissegundos. */
    static const int INTERVALO_MS = 20;
    /** @brief Voltas que um passo pode esperar antes de o teste falhar (10 s). */
    static const int ESPERA_MAXIMA = 500;

    /** @brief Um passo com a sua descrição. */
    struct Passo {
        std::string descricao; ///< Texto mostrado se o passo não acontecer.
        Tentativa tentar;      ///< Ação do passo.
    };

    /** @brief Tenta o passo da vez; falha o teste se ele demorar demais. */
    void avancar() {
        if (concluido()) {
            relogio->stop();
            return;
        }
        if (passos[atual].tentar()) {
            ++atual;
            voltas = 0;
        } else if (++voltas > ESPERA_MAXIMA) {
            falhar("o passo \"" + passos[atual].descricao + "\" nao aconteceu");
        }
    }

    std::vector<Passo> passos; ///< Passos na ordem.
    std::size_t atual;         ///< Índice do passo da vez.
    int voltas;                ///< Voltas já esperadas pelo passo da vez.
    QPointer<QTimer> relogio;  ///< Temporizador (filho do QApplication; vira nulo quando ele some).
};

/**
 * @brief Procura uma janela visível pelo nome de objeto.
 * @param nome Nome de objeto da janela.
 * @return A janela, ou @c nullptr se não estiver aberta.
 */
QWidget* janelaVisivel(const char* nome) {
    for (QWidget* janela : QApplication::topLevelWidgets()) {
        if (janela->isVisible() && janela->objectName() == QLatin1String(nome)) return janela;
    }
    return nullptr;
}

/**
 * @brief Diálogo modal aberto, se tiver o nome de objeto pedido.
 * @param nome Nome de objeto esperado.
 * @return O diálogo, ou @c nullptr se não houver modal ou se for outro.
 */
QDialog* modalChamado(const char* nome) {
    QWidget* modal = QApplication::activeModalWidget();
    if (modal == nullptr || modal->objectName() != QLatin1String(nome)) return nullptr;
    return qobject_cast<QDialog*>(modal);
}

/**
 * @brief Passo: entra pelo diálogo de login.
 * @param papel   Índice do papel na lista (0 Gestor, 1 Funcionário, 2 Administrador).
 * @param id      Id do usuário.
 * @param fazenda Id da fazenda.
 * @return A tentativa do passo.
 */
Roteiro::Tentativa entrar(int papel, int id, int fazenda) {
    return [=]() {
        QDialog* dialogo = modalChamado("dialogoLogin");
        if (dialogo == nullptr) return false;
        dialogo->findChild<QComboBox*>(QStringLiteral("papel"))->setCurrentIndex(papel);
        dialogo->findChild<QSpinBox*>(QStringLiteral("idUsuario"))->setValue(id);
        dialogo->findChild<QSpinBox*>(QStringLiteral("idFazenda"))->setValue(fazenda);
        dialogo->accept();
        return true;
    };
}

/**
 * @brief Passo: clica numa opção do menu, quando ele espera a escolha (sem diálogo aberto).
 *
 * Toda opção do menu abre um diálogo em seguida, então o passo seguinte nunca
 * confunde o menu de agora com o da próxima escolha.
 *
 * @param opcao Número da opção (botão @c opcao<n>).
 * @return A tentativa do passo.
 */
Roteiro::Tentativa escolher(int opcao) {
    return [opcao]() {
        QWidget* menu = janelaVisivel("janelaMenu");
        if (QApplication::activeModalWidget() != nullptr || menu == nullptr) return false;
        QPushButton* botao = menu->findChild<QPushButton*>(QStringLiteral("opcao%1").arg(opcao));
        verificar(botao != nullptr, "o menu nao tem a opcao " + std::to_string(opcao));
        botao->click();
        return true;
    };
}

/**
 * @brief Passo: preenche e confirma o formulário de pasto (cadastro ou edição).
 * @param nome        Nome a digitar.
 * @param localizacao Localização a digitar.
 * @param capacidade  Capacidade a escolher.
 * @return A tentativa do passo.
 */
Roteiro::Tentativa preencherPasto(const std::string& nome, const std::string& localizacao, int capacidade) {
    return [=]() {
        QDialog* dialogo = modalChamado("dialogoPasto");
        if (dialogo == nullptr) return false;
        dialogo->findChild<QLineEdit*>(QStringLiteral("nome"))->setText(QString::fromStdString(nome));
        dialogo->findChild<QLineEdit*>(QStringLiteral("localizacao"))->setText(QString::fromStdString(localizacao));
        dialogo->findChild<QSpinBox*>(QStringLiteral("capacidade"))->setValue(capacidade);
        dialogo->accept();
        return true;
    };
}

/**
 * @brief Passo: confirma um QInputDialog, opcionalmente com um texto (busca vazia = todos).
 * @param texto Texto a digitar antes de confirmar.
 * @return A tentativa do passo.
 */
Roteiro::Tentativa confirmarEntrada(const std::string& texto = "") {
    return [texto]() {
        QInputDialog* dialogo = qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
        if (dialogo == nullptr) return false;
        dialogo->setTextValue(QString::fromStdString(texto));
        dialogo->accept();
        return true;
    };
}

/**
 * @brief Passo: escolhe, na lista de um QInputDialog, o item que contém o trecho e confirma.
 *
 * É a escolha do pasto a editar ou remover, cujos itens são "[id] nome | localização".
 *
 * @param trecho Parte do texto do item (UTF-8).
 * @return A tentativa do passo.
 */
Roteiro::Tentativa escolherItem(const std::string& trecho) {
    return [trecho]() {
        QInputDialog* dialogo = qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
        if (dialogo == nullptr) return false;
        for (const QString& item : dialogo->comboBoxItems()) {
            if (item.contains(QString::fromStdString(trecho))) {
                dialogo->setTextValue(item);
                dialogo->accept();
                return true;
            }
        }
        falhar("a lista nao tem um item com \"" + trecho + "\"");
    };
}

/**
 * @brief Passo: fecha a caixa de mensagem aberta, conferindo o começo do texto.
 *
 * Se abrir uma mensagem com outro texto (uma recusa no lugar de um sucesso, por
 * exemplo), o teste falha na hora, mostrando o texto encontrado.
 *
 * @param prefixo Começo esperado do texto (UTF-8).
 * @return A tentativa do passo.
 */
Roteiro::Tentativa responderMensagem(const std::string& prefixo) {
    return [prefixo]() {
        QMessageBox* caixa = qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
        if (caixa == nullptr) return false;
        verificar(caixa->text().startsWith(QString::fromStdString(prefixo)),
                  "esperava a mensagem \"" + prefixo + "\", veio \"" + caixa->text().toStdString() + "\"");
        caixa->accept();
        return true;
    };
}

/**
 * @brief Passo: copia o conteúdo de uma tabela de uma janela não modal, quando ela estiver à vista.
 * @param janela  Nome de objeto da janela.
 * @param tabela  Nome de objeto da tabela.
 * @param destino Recebe as linhas da tabela; deve viver até o roteiro terminar.
 * @return A tentativa do passo.
 */
Roteiro::Tentativa lerTabela(const char* janela, const char* tabela, Linhas& destino) {
    return [janela, tabela, &destino]() {
        QWidget* aberta = janelaVisivel(janela);
        if (QApplication::activeModalWidget() != nullptr || aberta == nullptr) return false;
        QTableWidget* conteudo = aberta->findChild<QTableWidget*>(QString::fromLatin1(tabela));
        verificar(conteudo != nullptr, std::string("a janela ") + janela + " nao tem a tabela " + tabela);
        destino.clear();
        for (int linha = 0; linha < conteudo->rowCount(); ++linha) {
            std::vector<std::string> celulas;
            for (int coluna = 0; coluna < conteudo->columnCount(); ++coluna) {
                const QTableWidgetItem* item = conteudo->item(linha, coluna);
                celulas.push_back(item != nullptr ? item->text().toStdString() : "");
            }
            destino.push_back(celulas);
        }
        return true;
    };
}

/**
 * @brief Acrescenta ao roteiro a saída pelo menu: opção 0 e a despedida.
 * @param roteiro Roteiro a completar.
 */
void sair(Roteiro& roteiro) {
    roteiro.passo("escolher sair (0)", escolher(0))
           .passo("fechar a despedida", responderMensagem("Até logo!"));
}

// ---------- Montagem do app ----------

/**
 * @brief O BoviCount montado como no main, com a GUI Qt e um banco SQLite.
 *
 * O construtor monta pelas três funções de entrada; o destrutor desmonta na ordem
 * inversa e devolve cada fábrica ao componente que a criou. Destruir o objeto é
 * "fechar o app": some a GUI (e o QApplication, que a fábrica Qt criou), os
 * serviços, os repositórios e a conexão com o arquivo.
 */
class AppMontado {
public:
    /**
     * @brief Monta o app sobre o arquivo indicado (criado com o esquema se não existir).
     * @param banco Caminho do arquivo SQLite.
     */
    explicit AppMontado(const std::string& banco)
        : motor(), regraTotal(), repositorios(nullptr), repoPastos(), repoHistorico(),
          servicos(nullptr), gui(nullptr) {
        repositorios = bovicount_dataaccess_criar_fabrica(banco.c_str());
        verificar(repositorios != nullptr, "nao abriu o banco " + banco);
        repoPastos = repositorios->criarRepositorioPastos();
        repoHistorico = repositorios->criarRepositorioHistorico();
        servicos = bovicount_logicanegocio_criar_fabrica(repoPastos.get(), repoHistorico.get(), &motor);
        verificar(servicos != nullptr, "nao criou a fabrica de servicos");
        gui = bovicount_gui_criar_fabrica("qt");
        verificar(gui != nullptr, "nao criou a fabrica de GUI qt");
    }

    /** @brief Cópia proibida: o app é dono das fábricas. */
    AppMontado(const AppMontado&) = delete;

    /** @brief Atribuição proibida: o app é dono das fábricas. */
    AppMontado& operator=(const AppMontado&) = delete;

    /** @brief Fecha o app: desmonta tudo na ordem inversa da montagem. */
    ~AppMontado() {
        bovicount_gui_destruir_fabrica(gui);
        bovicount_logicanegocio_destruir_fabrica(servicos);
        repoHistorico.reset();
        repoPastos.reset();
        bovicount_dataaccess_destruir_fabrica(repositorios);
    }

    /**
     * @brief Atende os usuários como o main, dirigido pelo roteiro, até a saída pelo menu.
     * @param roteiro Passos a executar; o teste falha se algum não acontecer.
     */
    void executar(Roteiro& roteiro) {
        roteiro.iniciar();
        gui->viewMenu().mostrarBoasVindas();
        IControladorPrincipal::Saida saida = IControladorPrincipal::Saida::TrocarUsuario;
        while (saida == IControladorPrincipal::Saida::TrocarUsuario) {
            const Usuario usuario = gui->viewMenu().lerLogin();
            const Sessao sessao(usuario);
            const std::unique_ptr<IServicoPastos> servicoPastos = servicos->criarServicoPastos(sessao);
            const std::unique_ptr<IServicoHistorico> servicoHistorico = servicos->criarServicoHistorico(sessao);
            servicoHistorico->add(regraTotal);
            const std::unique_ptr<contagem_gado::IServicoContagem> servicoContagem =
                servicos->criarServicoContagem(sessao);
            saida = gui->criarControladorPrincipal(usuario, *servicoPastos, *servicoHistorico,
                                                   *servicoContagem, motor)->executar();
        }
        verificar(roteiro.concluido(), "o app saiu antes do fim do roteiro");
    }

private:
    MotorSimulado motor;                                  ///< Motor de visão simulado.
    RegraTotalAteCapacidade regraTotal;                   ///< Regra de salvamento do app.
    IFabricaRepositorios* repositorios;                   ///< Fábrica de repositórios SQLite (dona da conexão).
    std::unique_ptr<IRepositorioPastos> repoPastos;       ///< Repositório de pastos.
    std::unique_ptr<IRepositorioHistorico> repoHistorico; ///< Repositório do histórico.
    IFabricaServicos* servicos;                           ///< Fábrica de serviços.
    IFabricaGui* gui;                                     ///< Fábrica de GUI Qt (dona do QApplication).
};

/**
 * @brief Abre o app sobre o banco.
 * @param banco Caminho do arquivo SQLite.
 * @return O app montado.
 */
std::unique_ptr<AppMontado> abrir(const std::string& banco) {
    return std::unique_ptr<AppMontado>(new AppMontado(banco));
}

/**
 * @brief Fecha o app e confere que não sobrou aplicação Qt no processo.
 * @param app App a fechar; fica vazio.
 */
void fechar(std::unique_ptr<AppMontado>& app) {
    app.reset();
    verificar(QCoreApplication::instance() == nullptr, "o QApplication sobreviveu ao fechamento do app");
}

/**
 * @brief Abre o app, executa o roteiro até a saída pelo menu e fecha o app.
 * @param banco   Caminho do arquivo SQLite.
 * @param roteiro Passos a executar.
 */
void rodar(const std::string& banco, Roteiro& roteiro) {
    std::unique_ptr<AppMontado> app = abrir(banco);
    app->executar(roteiro);
    fechar(app);
}

// ---------- Cenários ----------

/** @brief Colunas da tabela @c pasto conferidas pelos cenários, na ordem da tela (sem a fazenda). */
const char* const SELECT_PASTOS = "SELECT id, nome, localizacao, capacidade FROM pasto ORDER BY id";

/** @brief Login do Gestor (id 1) na fazenda 1, usado pelos cenários. */
Roteiro::Tentativa entrarComoGestor() { return entrar(0, 1, 1); }

/**
 * @brief Acrescenta ao roteiro o cadastro de um pasto aceito.
 * @param roteiro     Roteiro a completar.
 * @param nome        Nome do pasto.
 * @param localizacao Localização do pasto.
 * @param capacidade  Capacidade do pasto.
 */
void cadastrarPasto(Roteiro& roteiro, const std::string& nome, const std::string& localizacao, int capacidade) {
    roteiro.passo("escolher cadastrar pasto (2)", escolher(2))
           .passo("preencher o pasto " + nome, preencherPasto(nome, localizacao, capacidade))
           .passo("confirmar o cadastro de " + nome, responderMensagem("Operação realizada."));
}

/**
 * @brief Acrescenta ao roteiro a consulta de todos os pastos, guardando a tabela da tela.
 * @param roteiro Roteiro a completar.
 * @param tabela  Recebe as linhas da tabela de pastos.
 */
void consultarPastos(Roteiro& roteiro, Linhas& tabela) {
    roteiro.passo("escolher consultar pastos (3)", escolher(3))
           .passo("confirmar a busca vazia", confirmarEntrada())
           .passo("ler a tabela de pastos", lerTabela("janelaPastos", "tabelaPastos", tabela));
}

/**
 * @brief Reabre o app, consulta todos os pastos como o Gestor e fecha de novo.
 * @param banco Caminho do arquivo SQLite.
 * @return As linhas da tabela de pastos mostrada pela GUI reaberta.
 */
Linhas pastosNaGuiReaberta(const std::string& banco) {
    Linhas tela;
    Roteiro consulta;
    consulta.passo("entrar como Gestor", entrarComoGestor());
    consultarPastos(consulta, tela);
    sair(consulta);
    rodar(banco, consulta);
    return tela;
}

/**
 * @brief Confere que a tela e o banco mostram os mesmos pastos.
 *
 * A tela tem as colunas id, nome, localização e capacidade, as mesmas de SELECT_PASTOS.
 *
 * @param tela  Linhas da tabela de pastos da GUI.
 * @param banco Linhas de SELECT_PASTOS no arquivo.
 */
void verificarTelaIgualAoBanco(const Linhas& tela, const Linhas& banco) {
    verificar(tela == banco, "os pastos da tela reaberta diferem dos da tabela pasto");
}

/**
 * @brief Cenário 1: cadastrar pasto.
 *
 * - DADO um banco novo e o Gestor da fazenda 1;
 * - QUANDO ele cadastra "Pasto Fundo" pela tela e o app é fechado e reaberto;
 * - ENTÃO o pasto aparece na consulta da tela e na tabela @c pasto do arquivo, na fazenda 1.
 */
void cenarioCadastrarPasto() {
    const std::string banco = bancoNovo("cadastrar_pasto");

    Roteiro cadastro;
    cadastro.passo("entrar como Gestor", entrarComoGestor());
    cadastrarPasto(cadastro, "Pasto Fundo", "Divisa Norte", 200);
    sair(cadastro);
    rodar(banco, cadastro);

    const Linhas tela = pastosNaGuiReaberta(banco);
    verificar(tela.size() == 1, "a consulta reaberta deveria mostrar 1 pasto");
    verificar(tela[0][1] == "Pasto Fundo" && tela[0][2] == "Divisa Norte" && tela[0][3] == "200",
              "a tela reaberta mostra outro pasto");

    verificarTelaIgualAoBanco(tela, consultarBanco(banco, SELECT_PASTOS));
    const Linhas fazenda = consultarBanco(banco, "SELECT id_propriedade FROM pasto");
    verificar(fazenda[0][0] == "1", "o pasto deveria ser da fazenda 1");
    std::cout << "  cenario 1 (cadastrar pasto): OK" << std::endl;
}

/**
 * @brief Cenário 2: editar pasto.
 *
 * - DADO o pasto "Varzea" (Sul, 80) cadastrado pela tela;
 * - QUANDO o Gestor o edita para "Varzea Grande" (Sul Leste, 90) e o app é fechado e reaberto;
 * - ENTÃO a tela e a tabela @c pasto mostram só os dados novos, com o mesmo id.
 */
void cenarioEditarPasto() {
    const std::string banco = bancoNovo("editar_pasto");

    Roteiro edicao;
    edicao.passo("entrar como Gestor", entrarComoGestor());
    cadastrarPasto(edicao, "Varzea", "Sul", 80);
    edicao.passo("escolher editar pasto (4)", escolher(4))
          .passo("escolher o pasto Varzea", escolherItem("Varzea"))
          .passo("preencher os dados novos", preencherPasto("Varzea Grande", "Sul Leste", 90))
          .passo("confirmar a edicao", responderMensagem("Operação realizada."));
    sair(edicao);
    rodar(banco, edicao);

    const Linhas tela = pastosNaGuiReaberta(banco);
    verificar(tela.size() == 1, "a consulta reaberta deveria mostrar 1 pasto");
    verificar(tela[0][1] == "Varzea Grande" && tela[0][2] == "Sul Leste" && tela[0][3] == "90",
              "a tela reaberta nao mostra os dados editados");

    const Linhas pastos = consultarBanco(banco, SELECT_PASTOS);
    verificarTelaIgualAoBanco(tela, pastos);
    verificar(pastos[0][0] == "1", "a edicao deveria manter o id 1, sem criar outra linha");
    std::cout << "  cenario 2 (editar pasto): OK" << std::endl;
}

/**
 * @brief Cenário 3: remover pasto.
 *
 * - DADO os pastos "Pasto Fundo" e "Varzea" cadastrados pela tela;
 * - QUANDO o Gestor remove "Pasto Fundo" e o app é fechado e reaberto;
 * - ENTÃO ele não aparece nem na tela nem na tabela @c pasto, e "Varzea" continua nas duas.
 */
void cenarioRemoverPasto() {
    const std::string banco = bancoNovo("remover_pasto");

    Roteiro remocao;
    remocao.passo("entrar como Gestor", entrarComoGestor());
    cadastrarPasto(remocao, "Pasto Fundo", "Divisa Norte", 200);
    cadastrarPasto(remocao, "Varzea", "Sul", 80);
    remocao.passo("escolher remover pasto (5)", escolher(5))
           .passo("escolher o Pasto Fundo", escolherItem("Pasto Fundo"))
           .passo("confirmar a remocao", responderMensagem("Operação realizada."));
    sair(remocao);
    rodar(banco, remocao);

    const Linhas tela = pastosNaGuiReaberta(banco);
    verificar(tela.size() == 1 && tela[0][1] == "Varzea", "a tela reaberta deveria mostrar so a Varzea");

    const Linhas pastos = consultarBanco(banco, SELECT_PASTOS);
    verificarTelaIgualAoBanco(tela, pastos);
    verificar(consultarBanco(banco, "SELECT 1 FROM pasto WHERE nome = 'Pasto Fundo'").empty(),
              "o pasto removido continua na tabela pasto");
    std::cout << "  cenario 3 (remover pasto): OK" << std::endl;
}

/**
 * @brief Cenário 4: cadastro recusado.
 *
 * - DADO um banco novo e o Gestor da fazenda 1;
 * - QUANDO ele tenta cadastrar um pasto com capacidade 0 e outro sem nome, e a tela
 *   mostra a recusa nos dois, e o app é fechado e reaberto;
 * - ENTÃO a consulta da tela vem vazia e a tabela @c pasto não tem nenhuma linha.
 */
void cenarioCadastroRecusado() {
    const std::string banco = bancoNovo("cadastro_recusado");

    Roteiro recusas;
    recusas.passo("entrar como Gestor", entrarComoGestor())
           .passo("escolher cadastrar pasto (2)", escolher(2))
           .passo("preencher capacidade 0", preencherPasto("Pasto Zero", "Norte", 0))
           .passo("ver a recusa da capacidade", responderMensagem("Recusado"))
           .passo("escolher cadastrar pasto (2)", escolher(2))
           .passo("preencher sem nome", preencherPasto("", "Norte", 50))
           .passo("ver a recusa do nome", responderMensagem("Recusado"));
    sair(recusas);
    rodar(banco, recusas);

    verificar(pastosNaGuiReaberta(banco).empty(), "a consulta reaberta deveria vir vazia");
    verificar(consultarBanco(banco, "SELECT * FROM pasto").empty(), "a tabela pasto deveria estar vazia");
    std::cout << "  cenario 4 (cadastro recusado): OK" << std::endl;
}

} // namespace

/**
 * @brief Executa os cenários de aceitação sobre a GUI.
 * @return 0 se todos passarem; 1 na primeira falha.
 */
int main() {
    qputenv("QT_QPA_PLATFORM", "offscreen");  // as telas abrem sem monitor

    std::cout << "===== TESTE DE ACEITACAO: GUI QT COM PERSISTENCIA =====" << std::endl;
    cenarioCadastrarPasto();
    cenarioEditarPasto();
    cenarioRemoverPasto();
    cenarioCadastroRecusado();
    std::cout << "  test_aceitacao_gui: OK" << std::endl;
    std::cout << "=======================================================" << std::endl;
    return 0;
}
