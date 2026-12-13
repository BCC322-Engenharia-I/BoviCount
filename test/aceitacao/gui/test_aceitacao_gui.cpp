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
 * As ações são as de um usuário, simuladas pelo Qt Test: o texto é digitado com
 * @c QTest::keyClicks, os números são selecionados (Ctrl+A) e digitados, as listas
 * mudam de item pelas setas do teclado (@c QTest::keyClick) e os botões (os dos
 * formulários, o OK dos QInputDialog e os das caixas de mensagem) são clicados com
 * @c QTest::mouseClick. Nenhum diálogo é fechado por @c accept() direto: todos têm um
 * botão a clicar.
 *
 * Os sete cenários são slots privados de TesteAceitacaoGui, executados por
 * @c QTest::qExec, com as verificações em @c QVERIFY / @c QCOMPARE. Cada slot cria e
 * destrói o seu próprio QApplication (é a fábrica de GUI que o cria), o que o @c qExec
 * aceita. O relatório do Qt Test vai para @c bin/test_aceitacao_gui.txt e é repetido na
 * saída padrão; o código de saída é diferente de zero se algum cenário falhar.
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
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <sqlite3.h>
#include <QAbstractButton>
#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QPointer>
#include <QPushButton>
#include <QSpinBox>
#include <QStringList>
#include <QTableWidget>
#include <QTest>
#include <QTimer>
#include "app/MotorSimulado.hpp"
#include "fabrica/EntradaDataAccess.hpp"
#include "fabrica/EntradaLogicaNegocio.hpp"
#include "gui/EntradaGui.hpp"
#include "historico/RegraTotalAteCapacidade.hpp"
#include "usuario/Sessao.hpp"
#include "usuario/Usuario.hpp"

/**
 * @namespace aceitacao_gui
 * @brief Apoio e cenários do teste de aceitação sobre a GUI Qt (test_aceitacao_gui.cpp).
 *
 * Reúne a montagem do app (AppMontado, abrir(), fechar(), rodar()), o roteiro das telas
 * (Roteiro e os passos, como entrar(), escolher() e preencherPasto()), as ações de usuário
 * pelo Qt Test (clicar(), digitarTexto(), digitarNumero(), escolherNaLista()), a verificação
 * direta no arquivo (consultarBanco()), as evidências (pastaDeEvidencias(), capturar(),
 * gravarBanco()) e a classe de teste TesteAceitacaoGui, com os sete cenários
 * DADO/QUANDO/ENTÃO como slots. O nome próprio evita conflito com o Roteiro do teste
 * funcional e deixa tudo visível na documentação.
 */
namespace aceitacao_gui {

/** @brief Linhas de uma consulta ou de uma tabela da tela: cada linha é uma lista de textos. */
typedef std::vector<std::vector<std::string>> Linhas;

/**
 * @brief Registra a falha no Qt Test e encerra o processo.
 *
 * Só para falhas que não podem voltar ao slot do cenário: as de dentro de um passo do
 * Roteiro, que roda no laço de eventos com um diálogo modal aberto (um @c QVERIFY ali só
 * sairia do passo, e o diálogo continuaria esperando), e as da montagem do app e da
 * leitura do banco. A falha é registrada por @c QTest::qFail, com o cenário da vez, e
 * repetida em @c std::cerr, porque o relatório do Qt Test não chega a ser repetido na saída.
 * As verificações dos cenários usam @c QVERIFY / @c QCOMPARE.
 *
 * @param mensagem O que deu errado.
 */
[[noreturn]] void abortar(const std::string& mensagem) {
    QTest::qFail(mensagem.c_str(), __FILE__, __LINE__);
    std::cerr << "test_aceitacao_gui: FALHOU: " << mensagem << std::endl;
    std::exit(1);
}

/**
 * @brief Confere uma condição do roteiro ou da montagem e aborta o teste se ela for falsa.
 * @param condicao Condição esperada.
 * @param mensagem O que deu errado se a condição for falsa.
 * @see abortar()
 */
void exigir(bool condicao, const std::string& mensagem) {
    if (!condicao) abortar(mensagem);
}

/**
 * @brief Texto UTF-8 como QString, para comparar com @c QCOMPARE (que mostra os dois valores).
 * @param texto Texto UTF-8.
 * @return O mesmo texto em QString.
 */
QString texto(const std::string& texto) { return QString::fromStdString(texto); }

/**
 * @brief Linhas em um texto só (colunas separadas por " | ", linhas por quebra de linha),
 *        para comparar tabelas inteiras com @c QCOMPARE.
 * @param linhas Linhas de uma consulta ou de uma tabela da tela.
 * @return O texto das linhas.
 */
QString emTexto(const Linhas& linhas) {
    QStringList saida;
    for (const std::vector<std::string>& linha : linhas) {
        QStringList celulas;
        for (const std::string& celula : linha) celulas << texto(celula);
        saida << celulas.join(QStringLiteral(" | "));
    }
    return saida.join(QLatin1Char('\n'));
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
 * @param banco       Caminho do arquivo SQLite.
 * @param sql         Consulta a executar.
 * @param comCabecalho Se @c true, a primeira linha devolvida traz os nomes das colunas.
 * @return As linhas devolvidas, com cada coluna em texto (NULL vira texto vazio).
 */
Linhas consultarBanco(const std::string& banco, const std::string& sql, bool comCabecalho = false) {
    sqlite3* conexao = nullptr;
    if (sqlite3_open_v2(banco.c_str(), &conexao, SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
        sqlite3_close(conexao);
        abortar("nao abriu o banco " + banco);
    }
    sqlite3_stmt* comando = nullptr;
    if (sqlite3_prepare_v2(conexao, sql.c_str(), -1, &comando, nullptr) != SQLITE_OK) {
        const std::string erro = sqlite3_errmsg(conexao);
        sqlite3_close(conexao);
        abortar("SQL invalido (" + erro + "): " + sql);
    }
    Linhas linhas;
    if (comCabecalho) {
        std::vector<std::string> nomes;
        for (int coluna = 0; coluna < sqlite3_column_count(comando); ++coluna) {
            nomes.push_back(sqlite3_column_name(comando, coluna));
        }
        linhas.push_back(nomes);
    }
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
 * teste é abortado (abortar()) com a descrição dele. Como o temporizador é filho do QApplication,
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
        exigir(QApplication::instance() != nullptr, "roteiro iniciado sem QApplication");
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

    /** @brief Tenta o passo da vez; aborta o teste se ele demorar demais. */
    void avancar() {
        if (concluido()) {
            relogio->stop();
            return;
        }
        if (passos[atual].tentar()) {
            ++atual;
            voltas = 0;
        } else if (++voltas > ESPERA_MAXIMA) {
            abortar("o passo \"" + passos[atual].descricao + "\" nao aconteceu");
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

// ---------- Ações do usuário (Qt Test) ----------

/**
 * @brief Clica com o botão esquerdo do mouse no centro de um botão (@c QTest::mouseClick).
 * @param botao    Botão a clicar.
 * @param descricao Qual botão é, para a mensagem se ele não existir.
 */
void clicar(QAbstractButton* botao, const std::string& descricao) {
    exigir(botao != nullptr, "nao encontrou o botao " + descricao);
    QTest::mouseClick(botao, Qt::LeftButton);
}

/**
 * @brief Botão OK do QDialogButtonBox de um diálogo (no login, o texto dele é "Entrar").
 * @param dialogo Diálogo com os botões OK e Cancelar.
 * @return O botão, ou @c nullptr se o diálogo não tiver um.
 */
QAbstractButton* botaoOk(QDialog* dialogo) {
    QDialogButtonBox* botoes = dialogo->findChild<QDialogButtonBox*>();
    return botoes != nullptr ? botoes->button(QDialogButtonBox::Ok) : nullptr;
}

/**
 * @brief Limpa um campo de texto (Ctrl+A e Backspace) e digita o texto, tecla por tecla.
 * @param campo Campo de texto.
 * @param valor Texto a digitar (UTF-8).
 * @param nome  Nome do campo, para a mensagem de erro.
 */
void digitarTexto(QLineEdit* campo, const std::string& valor, const std::string& nome) {
    exigir(campo != nullptr, "nao encontrou o campo de texto " + nome);
    QTest::keyClick(campo, Qt::Key_A, Qt::ControlModifier);
    QTest::keyClick(campo, Qt::Key_Backspace);
    QTest::keyClicks(campo, texto(valor));
    exigir(campo->text() == texto(valor),
           "o campo " + nome + " ficou com \"" + campo->text().toStdString() + "\", esperava \"" + valor + "\"");
}

/**
 * @brief Seleciona o número de um campo (Ctrl+A) e digita o novo valor por cima, conferindo o valor final.
 * @param campo Campo numérico.
 * @param valor Valor a digitar.
 * @param nome  Nome do campo, para a mensagem de erro.
 */
void digitarNumero(QSpinBox* campo, int valor, const std::string& nome) {
    exigir(campo != nullptr, "nao encontrou o campo numerico " + nome);
    QTest::keyClick(campo, Qt::Key_A, Qt::ControlModifier);
    QTest::keyClicks(campo, QString::number(valor));
    exigir(campo->value() == valor,
           "o campo " + nome + " ficou com " + std::to_string(campo->value()) + ", esperava " + std::to_string(valor));
}

/**
 * @brief Escolhe um item de uma lista pelo teclado: Home vai ao primeiro e a seta para baixo desce.
 * @param lista  Lista (QComboBox), que recebe o foco.
 * @param indice Índice do item a escolher.
 * @param nome   Nome da lista, para a mensagem de erro.
 */
void escolherNaLista(QComboBox* lista, int indice, const std::string& nome) {
    exigir(lista != nullptr, "nao encontrou a lista " + nome);
    lista->setFocus(Qt::OtherFocusReason);
    QTest::keyClick(lista, Qt::Key_Home);
    for (int i = 0; i < indice; ++i) QTest::keyClick(lista, Qt::Key_Down);
    exigir(lista->currentIndex() == indice,
           "a lista " + nome + " ficou no item " + std::to_string(lista->currentIndex()) +
               ", esperava " + std::to_string(indice));
}

// ---------- Passos do roteiro ----------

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
        escolherNaLista(dialogo->findChild<QComboBox*>(QStringLiteral("papel")), papel, "papel");
        digitarNumero(dialogo->findChild<QSpinBox*>(QStringLiteral("idUsuario")), id, "idUsuario");
        digitarNumero(dialogo->findChild<QSpinBox*>(QStringLiteral("idFazenda")), fazenda, "idFazenda");
        clicar(botaoOk(dialogo), "Entrar do login");
        return true;
    };
}

/**
 * @brief Passo: clica numa opção do menu, quando ele espera a escolha (sem diálogo aberto).
 *
 * Toda opção do menu abre um diálogo em seguida, então o passo seguinte nunca
 * confunde o menu de agora com o da próxima escolha.
 *
 * @param opcao Número da opção (botão `opcao<n>`).
 * @return A tentativa do passo.
 */
Roteiro::Tentativa escolher(int opcao) {
    return [opcao]() {
        QWidget* menu = janelaVisivel("janelaMenu");
        if (QApplication::activeModalWidget() != nullptr || menu == nullptr) return false;
        clicar(menu->findChild<QPushButton*>(QStringLiteral("opcao%1").arg(opcao)),
               "da opcao " + std::to_string(opcao) + " do menu");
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
        digitarTexto(dialogo->findChild<QLineEdit*>(QStringLiteral("nome")), nome, "nome");
        digitarTexto(dialogo->findChild<QLineEdit*>(QStringLiteral("localizacao")), localizacao, "localizacao");
        digitarNumero(dialogo->findChild<QSpinBox*>(QStringLiteral("capacidade")), capacidade, "capacidade");
        clicar(botaoOk(dialogo), "OK do formulario de pasto");
        return true;
    };
}

/**
 * @brief Passo: digita no campo de um QInputDialog de texto e clica em OK (busca vazia = todos).
 * @param valor Texto a digitar antes de confirmar.
 * @return A tentativa do passo.
 */
Roteiro::Tentativa confirmarEntrada(const std::string& valor = "") {
    return [valor]() {
        QInputDialog* dialogo = qobject_cast<QInputDialog*>(QApplication::activeModalWidget());
        if (dialogo == nullptr) return false;
        digitarTexto(dialogo->findChild<QLineEdit*>(), valor, "do QInputDialog");
        clicar(botaoOk(dialogo), "OK do QInputDialog");
        return true;
    };
}

/**
 * @brief Passo: escolhe pelo teclado, na lista de um QInputDialog, o item que contém o trecho
 *        e clica em OK.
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
        QComboBox* lista = dialogo->findChild<QComboBox*>();
        exigir(lista != nullptr, "o QInputDialog nao trouxe uma lista");
        const int indice = lista->findText(texto(trecho), Qt::MatchContains);
        exigir(indice >= 0, "a lista nao tem um item com \"" + trecho + "\"");
        escolherNaLista(lista, indice, "do QInputDialog");
        clicar(botaoOk(dialogo), "OK do QInputDialog");
        return true;
    };
}

/**
 * @brief Passo: preenche um formulário pelos nomes dos campos (texto e número) e clica em OK.
 * @param objeto  Nome de objeto do diálogo.
 * @param textos  Pares (nome do campo QLineEdit, texto).
 * @param numeros Pares (nome do campo QSpinBox, valor).
 * @return A tentativa do passo.
 */
Roteiro::Tentativa preencherFormulario(const char* objeto,
                                       const std::vector<std::pair<const char*, std::string>>& textos,
                                       const std::vector<std::pair<const char*, int>>& numeros) {
    return [=]() {
        QDialog* dialogo = modalChamado(objeto);
        if (dialogo == nullptr) return false;
        for (const auto& campo : textos) {
            digitarTexto(dialogo->findChild<QLineEdit*>(QString::fromLatin1(campo.first)), campo.second,
                         std::string(campo.first) + " de " + objeto);
        }
        for (const auto& campo : numeros) {
            digitarNumero(dialogo->findChild<QSpinBox*>(QString::fromLatin1(campo.first)), campo.second,
                          std::string(campo.first) + " de " + objeto);
        }
        clicar(botaoOk(dialogo), std::string("OK de ") + objeto);
        return true;
    };
}

/**
 * @brief Passo: no formulário de salvamento, escolhe o pasto pelo nome, digita o total
 *        confirmado e clica em OK.
 * @param pasto      Parte do texto do pasto na lista ("[id] nome | localização").
 * @param confirmado Total confirmado a informar.
 * @return A tentativa do passo.
 */
Roteiro::Tentativa preencherSalvamento(const std::string& pasto, int confirmado) {
    return [=]() {
        QDialog* dialogo = modalChamado("dialogoSalvar");
        if (dialogo == nullptr) return false;
        QComboBox* lista = dialogo->findChild<QComboBox*>(QStringLiteral("pasto"));
        exigir(lista != nullptr, "o formulario de salvamento nao trouxe a lista de pastos");
        const int indice = lista->findText(texto(pasto), Qt::MatchContains);
        exigir(indice >= 0, "a lista de salvamento nao tem o pasto " + pasto);
        escolherNaLista(lista, indice, "pasto");
        digitarNumero(dialogo->findChild<QSpinBox*>(QStringLiteral("totalConfirmado")), confirmado, "totalConfirmado");
        clicar(botaoOk(dialogo), "OK do salvamento");
        return true;
    };
}

/**
 * @brief Passo: clica em "Sim" na pergunta de confirmação do salvamento.
 * @return A tentativa do passo.
 */
Roteiro::Tentativa confirmarSalvamento() {
    return []() {
        QMessageBox* caixa = qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
        if (caixa == nullptr) return false;
        exigir(caixa->text() == QStringLiteral("Confirma o salvamento?"),
               "esperava a pergunta do salvamento, veio \"" + caixa->text().toStdString() + "\"");
        clicar(caixa->button(QMessageBox::Yes), "Sim da confirmacao");
        return true;
    };
}

/**
 * @brief Passo: guarda o texto da caixa de mensagem aberta e a fecha clicando em OK.
 * @param destino Recebe o texto; deve viver até o roteiro terminar.
 * @return A tentativa do passo.
 */
Roteiro::Tentativa lerMensagem(std::string& destino) {
    return [&destino]() {
        QMessageBox* caixa = qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
        if (caixa == nullptr) return false;
        destino = caixa->text().toStdString();
        clicar(caixa->button(QMessageBox::Ok), "OK da mensagem");
        return true;
    };
}

/**
 * @brief Passo: fecha a caixa de mensagem aberta clicando em OK, conferindo o começo do texto.
 *
 * Se abrir uma mensagem com outro texto (uma recusa no lugar de um sucesso, por
 * exemplo), o teste é abortado na hora, mostrando o texto encontrado.
 *
 * @param prefixo Começo esperado do texto (UTF-8).
 * @return A tentativa do passo.
 */
Roteiro::Tentativa responderMensagem(const std::string& prefixo) {
    return [prefixo]() {
        QMessageBox* caixa = qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
        if (caixa == nullptr) return false;
        exigir(caixa->text().startsWith(texto(prefixo)),
               "esperava a mensagem \"" + prefixo + "\", veio \"" + caixa->text().toStdString() + "\"");
        clicar(caixa->button(QMessageBox::Ok), "OK da mensagem");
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
        exigir(conteudo != nullptr, std::string("a janela ") + janela + " nao tem a tabela " + tabela);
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

// ---------- Evidências ----------

/**
 * @brief Pasta nova para as evidências do cenário, apagando a de uma execução anterior.
 *
 * As evidências ficam versionadas em @c doc/evidencias/sprint8/ e são regravadas a cada
 * execução; no CI elas são geradas e descartadas.
 *
 * @param cenario Nome da pasta do cenário (ex.: "cenario1_cadastrar_pasto").
 * @return Caminho `doc/evidencias/sprint8/<cenario>`, já criado e vazio.
 */
std::string pastaDeEvidencias(const std::string& cenario) {
    const std::filesystem::path pasta = std::filesystem::path("doc") / "evidencias" / "sprint8" / cenario;
    std::filesystem::remove_all(pasta);
    std::filesystem::create_directories(pasta);
    return pasta.generic_string();
}

/**
 * @brief Passo: salva a imagem de uma janela visível (QWidget::grab()) num arquivo PNG.
 * @param janela  Nome de objeto da janela.
 * @param arquivo Caminho do PNG a gravar.
 * @return A tentativa do passo.
 */
Roteiro::Tentativa capturar(const char* janela, const std::string& arquivo) {
    return [janela, arquivo]() {
        QWidget* aberta = janelaVisivel(janela);
        if (QApplication::activeModalWidget() != nullptr || aberta == nullptr) return false;
        exigir(aberta->grab().save(texto(arquivo), "PNG"), "nao gravou a evidencia " + arquivo);
        return true;
    };
}

/**
 * @brief Grava em @c banco.txt o caminho do banco e o conteúdo das tabelas @c pasto e @c registro.
 *
 * É lido direto do arquivo pelo sqlite3, depois de o app ser fechado e reaberto. O
 * caminho é o relativo à raiz do projeto, para o arquivo não mudar de uma máquina para outra.
 *
 * @param banco     Caminho do arquivo SQLite.
 * @param pasta     Pasta de evidências do cenário.
 * @param descricao Descrição do cenário, na primeira linha.
 */
void gravarBanco(const std::string& banco, const std::string& pasta, const std::string& descricao) {
    std::ofstream saida(std::filesystem::path(pasta) / "banco.txt", std::ios::binary);
    QVERIFY2(static_cast<bool>(saida), qPrintable(texto("nao criou " + pasta + "/banco.txt")));
    saida << "Evidencia de persistencia: " << descricao << "\n"
          << "Gravada por test_aceitacao_gui depois de fechar e reabrir o app, lendo o arquivo pelo sqlite3.\n"
          << "Banco SQLite: " << banco << " (relativo a raiz do projeto)\n";
    for (const char* tabela : {"pasto", "registro"}) {
        const Linhas linhas = consultarBanco(banco, std::string("SELECT * FROM ") + tabela + " ORDER BY id", true);
        saida << "\nTabela " << tabela << " (" << linhas.size() - 1 << " linha(s)):\n";
        for (const std::vector<std::string>& linha : linhas) {
            for (std::size_t coluna = 0; coluna < linha.size(); ++coluna) {
                saida << (coluna == 0 ? "" : " | ") << linha[coluna];
            }
            saida << "\n";
        }
    }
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
        exigir(repositorios != nullptr, "nao abriu o banco " + banco);
        repoPastos = repositorios->criarRepositorioPastos();
        repoHistorico = repositorios->criarRepositorioHistorico();
        servicos = bovicount_logicanegocio_criar_fabrica(repoPastos.get(), repoHistorico.get(), &motor);
        exigir(servicos != nullptr, "nao criou a fabrica de servicos");
        gui = bovicount_gui_criar_fabrica("qt");
        exigir(gui != nullptr, "nao criou a fabrica de GUI qt");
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
     * @param roteiro Passos a executar; o teste é abortado se algum não acontecer.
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
    QVERIFY2(QCoreApplication::instance() == nullptr, "o QApplication sobreviveu ao fechamento do app");
}

/**
 * @brief Abre o app, executa o roteiro até a saída pelo menu e fecha o app.
 * @param banco   Caminho do arquivo SQLite.
 * @param roteiro Passos a executar.
 * @return @c true se o roteiro chegou ao fim antes de o app sair (e o app fechou sem falha).
 */
bool rodar(const std::string& banco, Roteiro& roteiro) {
    std::unique_ptr<AppMontado> app = abrir(banco);
    app->executar(roteiro);
    fechar(app);
    return roteiro.concluido() && !QTest::currentTestFailed();
}

// ---------- Roteiros dos cenários ----------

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
 * @param imagem  Se não for vazio, PNG onde gravar a janela da consulta (evidência).
 */
void consultarPastos(Roteiro& roteiro, Linhas& tabela, const std::string& imagem = "") {
    roteiro.passo("escolher consultar pastos (3)", escolher(3))
           .passo("confirmar a busca vazia", confirmarEntrada())
           .passo("ler a tabela de pastos", lerTabela("janelaPastos", "tabelaPastos", tabela));
    if (!imagem.empty()) roteiro.passo("capturar a janela de pastos", capturar("janelaPastos", imagem));
}

/**
 * @brief Reabre o app, consulta todos os pastos como o Gestor, grava @c depois.png e fecha de novo.
 * @param banco     Caminho do arquivo SQLite.
 * @param evidencia Pasta de evidências do cenário.
 * @param tela      Recebe as linhas da tabela de pastos mostrada pela GUI reaberta.
 * @return @c true se a consulta chegou ao fim.
 */
bool pastosNaGuiReaberta(const std::string& banco, const std::string& evidencia, Linhas& tela) {
    Roteiro consulta;
    consulta.passo("entrar como Gestor", entrarComoGestor());
    consultarPastos(consulta, tela, evidencia + "/depois.png");
    sair(consulta);
    return rodar(banco, consulta);
}

/** @brief Colunas da tabela @c registro na ordem e no formato da tela do histórico.
 *
 * A data é gravada como "AAAA-MM-DD hh:mm:ss" e a tela a mostra como "DD/MM/AAAA hh:mm:ss".
 */
const char* const SELECT_REGISTROS =
    "SELECT id, strftime('%d/%m/%Y %H:%M:%S', data_hora), id_operador, id_pasto,"
    " total_automatico, total_confirmado, caminho_imagem FROM registro ORDER BY id";

/**
 * @brief Pasta nova para as fotos do cenário, apagando a de uma execução anterior.
 * @param cenario Nome do cenário.
 * @return Caminho `bin/test_aceitacao_gui_fotos/<cenario>`, já criado e vazio.
 */
std::string pastaDeFotos(const std::string& cenario) {
    const std::filesystem::path pasta = std::filesystem::path("bin") / "test_aceitacao_gui_fotos" / cenario;
    std::filesystem::remove_all(pasta);
    std::filesystem::create_directories(pasta);
    return pasta.generic_string();
}

/**
 * @brief Acrescenta ao roteiro a criação da foto de teste pela tela de contagem (opção 6).
 * @param roteiro Roteiro a completar.
 * @param caminho Arquivo PNG a criar.
 */
void criarFoto(Roteiro& roteiro, const std::string& caminho) {
    roteiro.passo("escolher criar imagem de teste (6)", escolher(6))
           .passo("preencher a imagem de teste",
                  preencherFormulario("dialogoImagem", {{"nomeArquivo", caminho}}, {{"largura", 800}, {"altura", 600}}))
           .passo("ver a imagem criada", responderMensagem("Arquivo '" + caminho + "' criado"));
}

/**
 * @brief Acrescenta ao roteiro a contagem de uma foto (opção 7), aceita pelo serviço.
 * @param roteiro Roteiro a completar.
 * @param caminho Foto a contar.
 * @param animais Animais que o motor simulado deve detectar.
 */
void contarFoto(Roteiro& roteiro, const std::string& caminho, int animais) {
    roteiro.passo("escolher contar (7)", escolher(7))
           .passo("preencher a contagem",
                  preencherFormulario("dialogoContagem", {{"caminho", caminho}}, {{"quantidade", animais}}))
           .passo("ver o resultado da analise", responderMensagem("Análise realizada."));
}

/**
 * @brief Acrescenta ao roteiro o salvamento da última contagem (opção 8), com a confirmação.
 * @param roteiro    Roteiro a completar.
 * @param pasto      Nome do pasto a escolher.
 * @param confirmado Total confirmado.
 * @param resposta   Começo da mensagem esperada ao fim ("Registro" ou "Recusado").
 */
void salvarContagem(Roteiro& roteiro, const std::string& pasto, int confirmado, const std::string& resposta) {
    roteiro.passo("escolher salvar (8)", escolher(8))
           .passo("preencher o salvamento", preencherSalvamento(pasto, confirmado))
           .passo("confirmar o salvamento", confirmarSalvamento())
           .passo("ver a resposta do salvamento", responderMensagem(resposta));
}

/**
 * @brief Acrescenta ao roteiro a consulta do histórico (opção 9) com o filtro padrão.
 *
 * O filtro padrão vai de 30 dias atrás até hoje, com todos os pastos e funcionários,
 * e inclui as contagens que o cenário acabou de salvar.
 *
 * @param roteiro Roteiro a completar.
 * @param tabela  Recebe as linhas da tabela de registros.
 * @param imagem  Se não for vazio, PNG onde gravar a janela do histórico (evidência).
 */
void consultarHistorico(Roteiro& roteiro, Linhas& tabela, const std::string& imagem = "") {
    roteiro.passo("escolher consultar historico (9)", escolher(9))
           .passo("confirmar o filtro padrao", preencherFormulario("dialogoFiltro", {}, {}))
           .passo("ler a tabela de registros", lerTabela("janelaHistorico", "tabelaRegistros", tabela));
    if (!imagem.empty()) roteiro.passo("capturar a janela do historico", capturar("janelaHistorico", imagem));
}

/**
 * @brief Reabre o app, consulta o histórico como o Gestor, grava @c depois.png e fecha de novo.
 * @param banco     Caminho do arquivo SQLite.
 * @param evidencia Pasta de evidências do cenário.
 * @param tela      Recebe as linhas da tabela de registros mostrada pela GUI reaberta.
 * @return @c true se a consulta chegou ao fim.
 */
bool historicoNaGuiReaberta(const std::string& banco, const std::string& evidencia, Linhas& tela) {
    Roteiro consulta;
    consulta.passo("entrar como Gestor", entrarComoGestor());
    consultarHistorico(consulta, tela, evidencia + "/depois.png");
    sair(consulta);
    return rodar(banco, consulta);
}

/**
 * @brief Informa se um caminho termina com o sufixo dado.
 * @param texto  Caminho completo.
 * @param sufixo Fim esperado.
 * @return @c true se @p texto termina com @p sufixo.
 */
bool terminaCom(const std::string& texto, const std::string& sufixo) {
    return texto.size() >= sufixo.size() && texto.compare(texto.size() - sufixo.size(), sufixo.size(), sufixo) == 0;
}

/**
 * @brief Taxa de erro calculada direto das linhas da tabela @c registro.
 *
 * É a média, entre os registros com confirmado diferente de zero, de
 * |calculado - confirmado| / confirmado * 100, como definido nos requisitos.
 *
 * @param banco Caminho do arquivo SQLite.
 * @return A taxa em porcentagem; -1 se não houver registro com confirmado diferente de zero.
 */
double taxaDeErroNoBanco(const std::string& banco) {
    const Linhas totais = consultarBanco(banco, "SELECT total_automatico, total_confirmado FROM registro");
    double soma = 0.0;
    int usados = 0;
    for (const std::vector<std::string>& linha : totais) {
        const int calculado = std::stoi(linha[0]);
        const int confirmado = std::stoi(linha[1]);
        if (confirmado == 0) continue;
        const int diferenca = calculado > confirmado ? calculado - confirmado : confirmado - calculado;
        soma += static_cast<double>(diferenca) / confirmado * 100.0;
        ++usados;
    }
    return usados > 0 ? soma / usados : -1.0;
}

// ---------- Cenários (Qt Test) ----------

/** @brief Tratador de mensagens do Qt Test, guardado por filtrarAvisosDoOffscreen(). */
QtMessageHandler tratadorDoQtTest = nullptr;

/**
 * @brief Descarta os avisos do plugin @c offscreen sobre @c raise() e @c propagateSizeHints()
 *        (repetidos a cada janela aberta e sem relação com o teste) e repassa as outras
 *        mensagens ao Qt Test, que as põe no relatório.
 * @param tipo     Tipo da mensagem.
 * @param contexto Onde a mensagem foi gerada.
 * @param mensagem Texto da mensagem.
 */
void filtrarAvisosDoOffscreen(QtMsgType tipo, const QMessageLogContext& contexto, const QString& mensagem) {
    if (mensagem.startsWith(QStringLiteral("This plugin does not support"))) return;
    if (tratadorDoQtTest != nullptr) tratadorDoQtTest(tipo, contexto, mensagem);
}

/**
 * @brief Os sete cenários de aceitação sobre a GUI, como slots executados por @c QTest::qExec.
 *
 * Cada slot é um cenário DADO/QUANDO/ENTÃO: monta um roteiro, roda o app sobre um banco
 * novo, fecha, reabre e confere pela GUI reaberta e pelo arquivo SQLite, com
 * @c QVERIFY / @c QCOMPARE. As tabelas são comparadas inteiras pelo texto (emTexto()), para
 * o relatório mostrar as duas quando diferirem. Os slots rodam na ordem em que são
 * declarados, e cada um cria e destrói o seu QApplication.
 */
class TesteAceitacaoGui : public QObject {
    Q_OBJECT

private slots:
    /** @brief Antes dos cenários: instala o filtro dos avisos do plugin @c offscreen (filtrarAvisosDoOffscreen()). */
    void initTestCase() { tratadorDoQtTest = qInstallMessageHandler(filtrarAvisosDoOffscreen); }

    /** @brief Depois dos cenários: devolve o tratador de mensagens do Qt Test. */
    void cleanupTestCase() { qInstallMessageHandler(tratadorDoQtTest); }

    /**
     * @brief Cenário 1: cadastrar pasto.
     *
     * - DADO um banco novo e o Gestor da fazenda 1;
     * - QUANDO ele cadastra "Pasto Fundo" pela tela e o app é fechado e reaberto;
     * - ENTÃO o pasto aparece na consulta da tela e na tabela @c pasto do arquivo, na fazenda 1.
     *
     * Evidências em @c doc/evidencias/sprint8/cenario1_cadastrar_pasto/.
     */
    void cenarioCadastrarPasto();

    /**
     * @brief Cenário 2: editar pasto.
     *
     * - DADO o pasto "Varzea" (Sul, 80) cadastrado pela tela;
     * - QUANDO o Gestor o edita para "Varzea Grande" (Sul Leste, 90) e o app é fechado e reaberto;
     * - ENTÃO a tela e a tabela @c pasto mostram só os dados novos, com o mesmo id.
     *
     * Evidências em @c doc/evidencias/sprint8/cenario2_editar_pasto/.
     */
    void cenarioEditarPasto();

    /**
     * @brief Cenário 3: remover pasto.
     *
     * - DADO os pastos "Pasto Fundo" e "Varzea" cadastrados pela tela;
     * - QUANDO o Gestor remove "Pasto Fundo" e o app é fechado e reaberto;
     * - ENTÃO ele não aparece nem na tela nem na tabela @c pasto, e "Varzea" continua nas duas.
     *
     * Evidências em @c doc/evidencias/sprint8/cenario3_remover_pasto/.
     */
    void cenarioRemoverPasto();

    /**
     * @brief Cenário 4: cadastro recusado.
     *
     * - DADO um banco novo e o Gestor da fazenda 1;
     * - QUANDO ele tenta cadastrar um pasto com capacidade 0 e outro sem nome, e a tela
     *   mostra a recusa nos dois, e o app é fechado e reaberto;
     * - ENTÃO a consulta da tela vem vazia e a tabela @c pasto não tem nenhuma linha.
     *
     * Evidências em @c doc/evidencias/sprint8/cenario4_cadastro_recusado/.
     */
    void cenarioCadastroRecusado();

    /**
     * @brief Cenário 5: contar e salvar.
     *
     * - DADO o pasto "Pasto Fundo" (200) cadastrado pela tela;
     * - QUANDO o Gestor cria a foto de teste pela tela de contagem, conta 12 animais, salva
     *   com 11 confirmados e o app é fechado e reaberto;
     * - ENTÃO o registro aparece na consulta do histórico e na tabela @c registro, com os
     *   mesmos valores; o caminho gravado é o da imagem marcada (nome da foto + @c _marcada.png),
     *   e esse arquivo existe em disco.
     *
     * Evidências em @c doc/evidencias/sprint8/cenario5_contar_e_salvar/, com uma cópia da
     * imagem marcada.
     */
    void cenarioContarESalvar();

    /**
     * @brief Cenário 6: salvamento recusado pela RegraTotalAteCapacidade.
     *
     * - DADO o pasto "Piquete" com capacidade 10 e uma contagem de 12 animais;
     * - QUANDO o Gestor tenta salvar com 12 confirmados (acima da capacidade), a tela
     *   mostra a recusa e o app é fechado e reaberto;
     * - ENTÃO o histórico da tela vem vazio e a tabela @c registro não tem nenhuma linha.
     *
     * A imagem marcada é gerada antes do salvamento, então o arquivo fica no disco mesmo
     * com a recusa; o cenário não confere esse arquivo.
     *
     * Evidências em @c doc/evidencias/sprint8/cenario6_salvamento_recusado/.
     */
    void cenarioSalvamentoRecusado();

    /**
     * @brief Cenário 7: consulta e taxa de erro depois de reabrir.
     *
     * - DADO duas contagens salvas pela tela no pasto "Pasto Fundo": 12 calculados com 10
     *   confirmados e 8 calculados com 8 confirmados;
     * - QUANDO o app é fechado e reaberto e o Gestor consulta o histórico e a taxa de erro;
     * - ENTÃO a tabela da tela é igual à tabela @c registro, e a taxa mostrada (10%) é a
     *   calculada direto das linhas do arquivo.
     *
     * Evidências em @c doc/evidencias/sprint8/cenario7_consulta_e_erro/; o @c banco.txt
     * traz também a taxa mostrada pela tela.
     */
    void cenarioConsultaETaxaDeErro();
};

void TesteAceitacaoGui::cenarioCadastrarPasto() {
    const std::string banco = bancoNovo("cadastrar_pasto");
    const std::string evidencia = pastaDeEvidencias("cenario1_cadastrar_pasto");

    Linhas antes;
    Roteiro cadastro;
    cadastro.passo("entrar como Gestor", entrarComoGestor());
    cadastrarPasto(cadastro, "Pasto Fundo", "Divisa Norte", 200);
    consultarPastos(cadastro, antes, evidencia + "/antes.png");
    sair(cadastro);
    QVERIFY2(rodar(banco, cadastro), "o app saiu antes do fim do roteiro do cadastro");

    Linhas tela;
    QVERIFY2(pastosNaGuiReaberta(banco, evidencia, tela), "o app reaberto saiu antes do fim da consulta");
    QCOMPARE(emTexto(tela), emTexto(antes));  // a tela depois de reabrir é a de antes de fechar
    QCOMPARE(int(tela.size()), 1);
    QCOMPARE(texto(tela[0][1]), QStringLiteral("Pasto Fundo"));
    QCOMPARE(texto(tela[0][2]), QStringLiteral("Divisa Norte"));
    QCOMPARE(texto(tela[0][3]), QStringLiteral("200"));

    QCOMPARE(emTexto(tela), emTexto(consultarBanco(banco, SELECT_PASTOS)));  // tela igual ao arquivo
    QCOMPARE(emTexto(consultarBanco(banco, "SELECT id_propriedade FROM pasto")), QStringLiteral("1"));
    gravarBanco(banco, evidencia, "cenario 1 (cadastrar pasto)");
}

void TesteAceitacaoGui::cenarioEditarPasto() {
    const std::string banco = bancoNovo("editar_pasto");
    const std::string evidencia = pastaDeEvidencias("cenario2_editar_pasto");

    Linhas antes;
    Roteiro edicao;
    edicao.passo("entrar como Gestor", entrarComoGestor());
    cadastrarPasto(edicao, "Varzea", "Sul", 80);
    edicao.passo("escolher editar pasto (4)", escolher(4))
          .passo("escolher o pasto Varzea", escolherItem("Varzea"))
          .passo("preencher os dados novos", preencherPasto("Varzea Grande", "Sul Leste", 90))
          .passo("confirmar a edicao", responderMensagem("Operação realizada."));
    consultarPastos(edicao, antes, evidencia + "/antes.png");
    sair(edicao);
    QVERIFY2(rodar(banco, edicao), "o app saiu antes do fim do roteiro da edicao");

    Linhas tela;
    QVERIFY2(pastosNaGuiReaberta(banco, evidencia, tela), "o app reaberto saiu antes do fim da consulta");
    QCOMPARE(emTexto(tela), emTexto(antes));
    QCOMPARE(int(tela.size()), 1);
    QCOMPARE(texto(tela[0][1]), QStringLiteral("Varzea Grande"));
    QCOMPARE(texto(tela[0][2]), QStringLiteral("Sul Leste"));
    QCOMPARE(texto(tela[0][3]), QStringLiteral("90"));

    const Linhas pastos = consultarBanco(banco, SELECT_PASTOS);
    QCOMPARE(emTexto(tela), emTexto(pastos));
    QCOMPARE(texto(pastos[0][0]), QStringLiteral("1"));  // a edição mantém o id, sem criar outra linha
    gravarBanco(banco, evidencia, "cenario 2 (editar pasto)");
}

void TesteAceitacaoGui::cenarioRemoverPasto() {
    const std::string banco = bancoNovo("remover_pasto");
    const std::string evidencia = pastaDeEvidencias("cenario3_remover_pasto");

    Linhas antes;
    Roteiro remocao;
    remocao.passo("entrar como Gestor", entrarComoGestor());
    cadastrarPasto(remocao, "Pasto Fundo", "Divisa Norte", 200);
    cadastrarPasto(remocao, "Varzea", "Sul", 80);
    remocao.passo("escolher remover pasto (5)", escolher(5))
           .passo("escolher o Pasto Fundo", escolherItem("Pasto Fundo"))
           .passo("confirmar a remocao", responderMensagem("Operação realizada."));
    consultarPastos(remocao, antes, evidencia + "/antes.png");
    sair(remocao);
    QVERIFY2(rodar(banco, remocao), "o app saiu antes do fim do roteiro da remocao");

    Linhas tela;
    QVERIFY2(pastosNaGuiReaberta(banco, evidencia, tela), "o app reaberto saiu antes do fim da consulta");
    QCOMPARE(emTexto(tela), emTexto(antes));
    QCOMPARE(int(tela.size()), 1);
    QCOMPARE(texto(tela[0][1]), QStringLiteral("Varzea"));

    QCOMPARE(emTexto(tela), emTexto(consultarBanco(banco, SELECT_PASTOS)));
    QVERIFY2(consultarBanco(banco, "SELECT 1 FROM pasto WHERE nome = 'Pasto Fundo'").empty(),
             "o pasto removido continua na tabela pasto");
    gravarBanco(banco, evidencia, "cenario 3 (remover pasto)");
}

void TesteAceitacaoGui::cenarioCadastroRecusado() {
    const std::string banco = bancoNovo("cadastro_recusado");
    const std::string evidencia = pastaDeEvidencias("cenario4_cadastro_recusado");

    Linhas antes;
    Roteiro recusas;
    recusas.passo("entrar como Gestor", entrarComoGestor())
           .passo("escolher cadastrar pasto (2)", escolher(2))
           .passo("preencher capacidade 0", preencherPasto("Pasto Zero", "Norte", 0))
           .passo("ver a recusa da capacidade", responderMensagem("Recusado"))
           .passo("escolher cadastrar pasto (2)", escolher(2))
           .passo("preencher sem nome", preencherPasto("", "Norte", 50))
           .passo("ver a recusa do nome", responderMensagem("Recusado"));
    consultarPastos(recusas, antes, evidencia + "/antes.png");
    sair(recusas);
    QVERIFY2(rodar(banco, recusas), "o app saiu antes do fim do roteiro das recusas");

    Linhas tela;
    QVERIFY2(pastosNaGuiReaberta(banco, evidencia, tela), "o app reaberto saiu antes do fim da consulta");
    QCOMPARE(emTexto(tela), emTexto(antes));
    QVERIFY2(tela.empty(), "a consulta reaberta deveria vir vazia");
    QVERIFY2(consultarBanco(banco, "SELECT * FROM pasto").empty(), "a tabela pasto deveria estar vazia");
    gravarBanco(banco, evidencia, "cenario 4 (cadastro recusado)");
}

void TesteAceitacaoGui::cenarioContarESalvar() {
    const std::string banco = bancoNovo("contar_e_salvar");
    const std::string evidencia = pastaDeEvidencias("cenario5_contar_e_salvar");
    const std::string foto = pastaDeFotos("contar_e_salvar") + "/pasto_fundo.png";

    Linhas antes;
    Roteiro contagem;
    contagem.passo("entrar como Gestor", entrarComoGestor());
    cadastrarPasto(contagem, "Pasto Fundo", "Divisa Norte", 200);
    criarFoto(contagem, foto);
    contarFoto(contagem, foto, 12);
    salvarContagem(contagem, "Pasto Fundo", 11, "Registro 1 salvo: calculado 12, confirmado 11.");
    consultarHistorico(contagem, antes, evidencia + "/antes.png");
    sair(contagem);
    QVERIFY2(rodar(banco, contagem), "o app saiu antes do fim do roteiro da contagem");

    Linhas tela;
    QVERIFY2(historicoNaGuiReaberta(banco, evidencia, tela), "o app reaberto saiu antes do fim da consulta");
    QCOMPARE(emTexto(tela), emTexto(antes));
    QCOMPARE(int(tela.size()), 1);
    const Linhas registros = consultarBanco(banco, SELECT_REGISTROS);
    QCOMPARE(emTexto(tela), emTexto(registros));

    const std::vector<std::string>& registro = registros[0];
    QCOMPARE(texto(registro[2]), QStringLiteral("1"));   // operador
    QCOMPARE(texto(registro[3]), QStringLiteral("1"));   // pasto
    QCOMPARE(texto(registro[4]), QStringLiteral("12"));  // calculado
    QCOMPARE(texto(registro[5]), QStringLiteral("11"));  // confirmado
    QVERIFY2(terminaCom(registro[6], "pasto_fundo_marcada.png"),
             qPrintable(texto("o caminho gravado deveria ser o da imagem marcada, veio " + registro[6])));
    const std::filesystem::path marcada = std::filesystem::u8path(registro[6]);
    QVERIFY2(std::filesystem::is_regular_file(marcada),
             qPrintable(texto("a imagem marcada nao existe em disco: " + registro[6])));

    std::filesystem::copy_file(marcada, std::filesystem::path(evidencia) / marcada.filename(),
                               std::filesystem::copy_options::overwrite_existing);
    gravarBanco(banco, evidencia, "cenario 5 (contar e salvar)");
}

void TesteAceitacaoGui::cenarioSalvamentoRecusado() {
    const std::string banco = bancoNovo("salvamento_recusado");
    const std::string evidencia = pastaDeEvidencias("cenario6_salvamento_recusado");
    const std::string foto = pastaDeFotos("salvamento_recusado") + "/piquete.png";

    Linhas antes;
    Roteiro recusa;
    recusa.passo("entrar como Gestor", entrarComoGestor());
    cadastrarPasto(recusa, "Piquete", "Sede", 10);
    criarFoto(recusa, foto);
    contarFoto(recusa, foto, 12);
    salvarContagem(recusa, "Piquete", 12, "Recusado");
    consultarHistorico(recusa, antes, evidencia + "/antes.png");
    sair(recusa);
    QVERIFY2(rodar(banco, recusa), "o app saiu antes do fim do roteiro da recusa");

    Linhas tela;
    QVERIFY2(historicoNaGuiReaberta(banco, evidencia, tela), "o app reaberto saiu antes do fim da consulta");
    QCOMPARE(emTexto(tela), emTexto(antes));
    QVERIFY2(tela.empty(), "o historico reaberto deveria vir vazio");
    QVERIFY2(consultarBanco(banco, "SELECT * FROM registro").empty(), "a tabela registro deveria estar vazia");
    gravarBanco(banco, evidencia, "cenario 6 (salvamento recusado pela capacidade)");
}

void TesteAceitacaoGui::cenarioConsultaETaxaDeErro() {
    const std::string banco = bancoNovo("consulta_e_erro");
    const std::string evidencia = pastaDeEvidencias("cenario7_consulta_e_erro");
    const std::string foto = pastaDeFotos("consulta_e_erro") + "/pasto_fundo.png";

    Linhas antes;
    Roteiro contagens;
    contagens.passo("entrar como Gestor", entrarComoGestor());
    cadastrarPasto(contagens, "Pasto Fundo", "Divisa Norte", 200);
    criarFoto(contagens, foto);
    contarFoto(contagens, foto, 12);
    salvarContagem(contagens, "Pasto Fundo", 10, "Registro 1 salvo");
    contarFoto(contagens, foto, 8);
    salvarContagem(contagens, "Pasto Fundo", 8, "Registro 2 salvo");
    consultarHistorico(contagens, antes, evidencia + "/antes.png");
    sair(contagens);
    QVERIFY2(rodar(banco, contagens), "o app saiu antes do fim do roteiro das contagens");

    Linhas tela;
    std::string mensagemErro;
    Roteiro consulta;
    consulta.passo("entrar como Gestor", entrarComoGestor());
    consultarHistorico(consulta, tela, evidencia + "/depois.png");
    consulta.passo("escolher taxa de erro (10)", escolher(10))
            .passo("confirmar o filtro padrao", preencherFormulario("dialogoFiltro", {}, {}))
            .passo("ler a taxa de erro", lerMensagem(mensagemErro));
    sair(consulta);
    QVERIFY2(rodar(banco, consulta), "o app reaberto saiu antes do fim da consulta");

    QCOMPARE(emTexto(tela), emTexto(antes));
    QCOMPARE(int(tela.size()), 2);
    QCOMPARE(emTexto(tela), emTexto(consultarBanco(banco, SELECT_REGISTROS)));

    const double taxa = taxaDeErroNoBanco(banco);
    QCOMPARE(taxa, 10.0);
    QCOMPARE(texto(mensagemErro), QStringLiteral("Erro médio da contagem: %1%").arg(taxa));
    gravarBanco(banco, evidencia, "cenario 7 (consulta e taxa de erro depois de reabrir)");
    std::ofstream(std::filesystem::path(evidencia) / "banco.txt", std::ios::binary | std::ios::app)
        << "\nTaxa de erro mostrada pela GUI reaberta: " << mensagemErro << "\n"
        << "Taxa calculada das linhas da tabela registro: " << taxa << "%\n";
}

} // namespace aceitacao_gui

/**
 * @brief Executa os cenários de aceitação sobre a GUI pelo Qt Test.
 *
 * Sem argumentos, o relatório do Qt Test vai para @c bin/test_aceitacao_gui.txt e é
 * repetido na saída padrão: no Windows, o relatório em texto mandado direto para a saída
 * padrão vai para o depurador quando o processo não tem console (no CI, por exemplo).
 * Com argumentos, eles são repassados ao @c QTest::qExec (ex.: @c -o @c -,txt ou o nome
 * de um cenário).
 *
 * @param argc Número de argumentos.
 * @param argv Argumentos do Qt Test (opcionais).
 * @return 0 se todos os cenários passarem; 1 se algum falhar.
 */
int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");  // as telas abrem sem monitor

    aceitacao_gui::TesteAceitacaoGui teste;
    if (argc > 1) {
        return QTest::qExec(&teste, argc, argv) == 0 ? 0 : 1;
    }

    const char* const relatorio = "bin/test_aceitacao_gui.txt";
    std::remove(relatorio);
    const int falhas = QTest::qExec(&teste, QStringList{QString::fromLocal8Bit(argv[0]), QStringLiteral("-o"),
                                                       QString::fromLatin1(relatorio) + QStringLiteral(",txt")});
    std::cout << std::ifstream(relatorio, std::ios::binary).rdbuf() << std::flush;
    return falhas == 0 ? 0 : 1;
}

#include "test_aceitacao_gui.moc"
