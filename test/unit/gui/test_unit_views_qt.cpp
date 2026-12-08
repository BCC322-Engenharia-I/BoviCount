/**
 * @file test_unit_views_qt.cpp
 * @brief Teste unitário das views Qt, dirigidas por temporizadores e sem tela.
 *
 * As views Qt são bloqueantes (diálogos modais e a espera do menu). Antes de cada
 * chamada, o teste agenda uma ação que roda dentro do laço de eventos do diálogo:
 * preenche os campos pelos nomes de objeto e confirma ou cancela. Roda com
 * @c QT_QPA_PLATFORM=offscreen (definido no início do main), então não precisa de tela.
 *
 * Compile com `make compile-test-unit-views-qt` e execute com
 * `make run-test-unit-views-qt`.
 */
#include <cassert>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTimer>
#include "gui/ViewContagemQt.hpp"
#include "gui/ViewMenuQt.hpp"
#include "gui/ViewPastosQt.hpp"

/** @brief Ação executada sobre o diálogo modal que estiver aberto. */
typedef std::function<void(QWidget*)> AcaoModal;

/**
 * @brief Agenda uma ação para quando um diálogo modal estiver aberto.
 *
 * Tenta de novo a cada volta do laço de eventos até o diálogo aparecer.
 *
 * @param acao       O que fazer com o diálogo.
 * @param tentativas Quantas voltas ainda esperar antes de falhar.
 */
static void quandoAbrirModal(const AcaoModal& acao, int tentativas = 100) {
    QTimer::singleShot(0, [acao, tentativas]() {
        QWidget* modal = QApplication::activeModalWidget();
        if (modal == nullptr) {
            assert(tentativas > 0);  // o diálogo esperado não abriu
            quandoAbrirModal(acao, tentativas - 1);
            return;
        }
        acao(modal);
    });
}

/**
 * @brief Agenda o clique num botão da janela, na próxima volta do laço de eventos.
 * @param janela Janela que contém o botão.
 * @param nome   Nome de objeto do botão.
 */
static void clicarDepois(QWidget* janela, const char* nome) {
    QTimer::singleShot(0, [janela, nome]() {
        assert(janela->isVisible());  // o menu fica à vista enquanto espera a opção
        QPushButton* botao = janela->findChild<QPushButton*>(QString::fromLatin1(nome));
        assert(botao != nullptr);
        botao->click();
    });
}

/**
 * @brief Texto de uma caixa de mensagem, para conferir o que foi mostrado.
 * @param modal Diálogo aberto; deve ser uma QMessageBox.
 * @return O texto da mensagem.
 */
static std::string textoDaMensagem(QWidget* modal) {
    QMessageBox* caixa = qobject_cast<QMessageBox*>(modal);
    assert(caixa != nullptr);
    return caixa->text().toStdString();
}

/**
 * @brief Agenda a resposta a um QInputDialog: aplica o valor e confirma (ou cancela).
 * @param responder Preenche o diálogo.
 * @param confirmar @c true para OK, @c false para Cancelar.
 */
static void responderEntrada(const std::function<void(QInputDialog*)>& responder, bool confirmar = true) {
    quandoAbrirModal([responder, confirmar](QWidget* modal) {
        QInputDialog* dialogo = qobject_cast<QInputDialog*>(modal);
        assert(dialogo != nullptr);
        responder(dialogo);
        if (confirmar) dialogo->accept(); else dialogo->reject();
    });
}

/**
 * @brief Agenda o preenchimento do formulário de pasto.
 * @param nome        Nome a digitar.
 * @param localizacao Localização a digitar.
 * @param capacidade  Capacidade a escolher.
 * @param confirmar   @c true para OK, @c false para Cancelar.
 * @param vistos      Se não for nulo, recebe os valores que o formulário já trazia.
 */
static void preencherPasto(const QString& nome, const QString& localizacao, int capacidade,
                           bool confirmar, DadosPasto* vistos = nullptr) {
    quandoAbrirModal([=](QWidget* dialogo) {
        assert(dialogo->objectName() == QStringLiteral("dialogoPasto"));
        QLineEdit* campoNome = dialogo->findChild<QLineEdit*>(QStringLiteral("nome"));
        QLineEdit* campoLocal = dialogo->findChild<QLineEdit*>(QStringLiteral("localizacao"));
        QSpinBox* campoCapacidade = dialogo->findChild<QSpinBox*>(QStringLiteral("capacidade"));
        if (vistos != nullptr) {
            *vistos = DadosPasto(campoNome->text().toStdString(), campoLocal->text().toStdString(),
                                 campoCapacidade->value());
        }
        campoNome->setText(nome);
        campoLocal->setText(localizacao);
        campoCapacidade->setValue(capacidade);
        if (confirmar) static_cast<QDialog*>(dialogo)->accept(); else static_cast<QDialog*>(dialogo)->reject();
    });
}

/**
 * @brief Dois pastos de apoio para as listas.
 * @return Coleção com os pastos 2 (Norte) e 5 (Sul).
 */
static Colecao<Pasto> doisPastos() {
    Colecao<Pasto> pastos;
    pastos.add(Pasto(2, DadosPasto("Pasto Fundo", "Norte", 200), 1));
    pastos.add(Pasto(5, DadosPasto("Varzea", "Sul", 80), 1));
    return pastos;
}

/**
 * @brief Agenda a leitura e o fechamento da próxima caixa de mensagem.
 * @param texto Recebe o texto da mensagem.
 */
static void lerMensagem(std::string& texto) {
    quandoAbrirModal([&texto](QWidget* modal) {
        texto = textoDaMensagem(modal);
        static_cast<QDialog*>(modal)->accept();
    });
}

/**
 * @brief Agenda o preenchimento de um formulário: campos de texto e numéricos pelo nome.
 * @param objeto    Nome de objeto esperado do diálogo.
 * @param textos    Pares (nome do campo, texto).
 * @param numeros   Pares (nome do campo, valor).
 * @param confirmar @c true para OK, @c false para Cancelar.
 */
static void preencherFormulario(const QString& objeto,
                                const std::vector<std::pair<QString, QString>>& textos,
                                const std::vector<std::pair<QString, int>>& numeros, bool confirmar) {
    quandoAbrirModal([=](QWidget* dialogo) {
        assert(dialogo->objectName() == objeto);
        for (const auto& campo : textos) dialogo->findChild<QLineEdit*>(campo.first)->setText(campo.second);
        for (const auto& campo : numeros) dialogo->findChild<QSpinBox*>(campo.first)->setValue(campo.second);
        if (confirmar) static_cast<QDialog*>(dialogo)->accept(); else static_cast<QDialog*>(dialogo)->reject();
    });
}

/** @brief Testes das views Qt. */
class TesteViewsQt {
public:
    /** @brief A contagem pede foto e quantidade num formulário só; a quantidade não abre outro diálogo. */
    static void contagemFormulario() {
        QWidget pai;
        ViewContagemQt view(&pai);
        preencherFormulario(QStringLiteral("dialogoContagem"), {{QStringLiteral("caminho"), QStringLiteral("foto.png")}},
                            {{QStringLiteral("quantidade"), 12}}, true);
        assert(view.lerCaminhoImagem() == "foto.png");
        assert(view.quantidade.has_value());     // guardada pelo formulário
        assert(view.lerQuantidadeAnimais() == 12);
        assert(!view.quantidade.has_value());    // consumida

        preencherFormulario(QStringLiteral("dialogoContagem"), {{QStringLiteral("caminho"), QStringLiteral("x.png")}},
                            {{QStringLiteral("quantidade"), 5}}, false);
        assert(view.lerCaminhoImagem().empty());  // cancelado: o serviço recusa
        assert(view.lerQuantidadeAnimais() == 0);

        // sem o formulário antes, a quantidade é perguntada num diálogo
        responderEntrada([](QInputDialog* d) { d->setIntValue(4); });
        assert(view.lerQuantidadeAnimais() == 4);
    }

    /** @brief A imagem de teste pede nome, largura e altura num formulário só. */
    static void contagemImagem() {
        QWidget pai;
        ViewContagemQt view(&pai);
        preencherFormulario(QStringLiteral("dialogoImagem"), {{QStringLiteral("nomeArquivo"), QStringLiteral("grande.png")}},
                            {{QStringLiteral("largura"), 3840}, {QStringLiteral("altura"), 2161}}, true);
        assert(view.lerNomeArquivo() == "grande.png");
        assert(view.lerLargura() == 3840);
        assert(view.lerAltura() == 2161);

        preencherFormulario(QStringLiteral("dialogoImagem"), {}, {}, false);
        assert(view.lerNomeArquivo().empty());  // cancelado: o gerador não cria arquivo sem nome
        assert(view.lerLargura() == 0 && view.lerAltura() == 0);
    }

    /** @brief Recusa, contagem, imagem criada e falha aparecem em caixas de mensagem; aceite não abre caixa. */
    static void contagemMensagens() {
        QWidget pai;
        ViewContagemQt view(&pai);
        std::string texto;

        lerMensagem(texto);
        view.mostrarResultado(false);
        assert(texto.rfind("Recusado", 0) == 0);

        // aceite: se abrisse uma caixa, o temporizador a fecharia e marcaria "abriu"
        bool abriu = false;
        QTimer::singleShot(0, [&abriu]() {
            if (QWidget* modal = QApplication::activeModalWidget()) {
                abriu = true;
                static_cast<QDialog*>(modal)->accept();
            }
        });
        view.mostrarResultado(true);
        QApplication::processEvents();
        assert(!abriu);

        Colecao<Retangulo> caixas;
        caixas.add(Retangulo(0, 0, 5, 5));
        caixas.add(Retangulo(9, 9, 5, 5));
        caixas.add(Retangulo(20, 20, 5, 5));
        lerMensagem(texto);
        view.mostrarContagem(Contagem(Imagem("foto.png"), caixas, 0.25));
        assert(texto.find("Análise realizada.") != std::string::npos);
        assert(texto.find("Animais marcados: 3") != std::string::npos);
        assert(texto.find("Tempo de análise: 0.25 s") != std::string::npos);

        lerMensagem(texto);
        view.mostrarImagemCriada("teste.png", 800, 600);
        assert(texto == "Arquivo 'teste.png' criado (800x600).");

        lerMensagem(texto);
        view.mostrarFalhaCriacao();
        assert(texto == "Não foi possível criar o arquivo.");
    }

    /** @brief A lista aparece numa janela não modal; lista vazia mostra o aviso. */
    static void pastosLista() {
        QWidget pai;
        ViewPastosQt view(&pai);
        view.mostrarPastos(doisPastos());

        QDialog* janela = pai.findChild<QDialog*>(QStringLiteral("janelaPastos"));
        QTableWidget* tabela = janela->findChild<QTableWidget*>(QStringLiteral("tabelaPastos"));
        assert(janela->isVisible() && !janela->isModal());
        assert(tabela->rowCount() == 2);
        assert(tabela->item(0, 0)->text() == QStringLiteral("2"));
        assert(tabela->item(0, 1)->text() == QStringLiteral("Pasto Fundo"));
        assert(tabela->item(1, 2)->text() == QStringLiteral("Sul"));
        assert(tabela->item(1, 3)->text() == QStringLiteral("80"));

        view.mostrarPastos(Colecao<Pasto>());
        assert(tabela->rowCount() == 0);
        assert(janela->findChild<QLabel*>(QStringLiteral("semPastos"))->isVisibleTo(janela));

        view.mostrarPasto(Pasto(9, DadosPasto("Novo", "Leste", 10), 1));
        assert(tabela->rowCount() == 1);
        assert(tabela->item(0, 1)->text() == QStringLiteral("Novo"));
    }

    /** @brief A busca devolve o texto digitado; cancelar devolve vazio (todos). */
    static void pastosBusca() {
        QWidget pai;
        ViewPastosQt view(&pai);
        responderEntrada([](QInputDialog* d) { d->setTextValue(QStringLiteral("Nor")); });
        assert(view.lerBusca() == "Nor");
        responderEntrada([](QInputDialog* d) { d->setTextValue(QStringLiteral("ignorado")); }, false);
        assert(view.lerBusca().empty());
    }

    /** @brief O formulário de cadastro devolve os dados; cancelar devolve dados vazios. */
    static void pastosCadastro() {
        QWidget pai;
        ViewPastosQt view(&pai);
        DadosPasto vistos("x", "x", -1);
        preencherPasto(QStringLiteral("Água Boa"), QStringLiteral("Serra"), 50, true, &vistos);
        const DadosPasto dados = view.lerNovoPasto();
        assert(vistos.name().empty() && vistos.capacity() == 0);  // o cadastro começa vazio
        assert(dados.name() == "Água Boa");
        assert(dados.location() == "Serra");
        assert(dados.capacity() == 50);

        preencherPasto(QStringLiteral("Outro"), QStringLiteral("Lugar"), 9, false);
        const DadosPasto cancelado = view.lerNovoPasto();
        assert(cancelado.name().empty() && cancelado.location().empty() && cancelado.capacity() == 0);
    }

    /** @brief Editar: escolhe entre os pastos listados e o formulário vem com os dados atuais. */
    static void pastosEdicao() {
        QWidget pai;
        ViewPastosQt view(&pai);
        view.mostrarPastos(doisPastos());

        responderEntrada([](QInputDialog* d) {
            assert(d->comboBoxItems().size() == 2);
            d->setTextValue(d->comboBoxItems().at(1));  // [5] Varzea | Sul
        });
        assert(view.lerIdParaEdicao() == 5);

        DadosPasto vistos("", "", 0);
        preencherPasto(QStringLiteral("Varzea Grande"), QStringLiteral("Sul"), 90, true, &vistos);
        const DadosPasto dados = view.lerDadosEdicao();
        assert(vistos.name() == "Varzea" && vistos.location() == "Sul" && vistos.capacity() == 80);
        assert(dados.name() == "Varzea Grande" && dados.capacity() == 90);

        responderEntrada([](QInputDialog*) {}, false);
        assert(view.lerIdParaEdicao() == 0);  // cancelado: o serviço recusa o id 0
    }

    /** @brief Remover sem lista pede o número; com lista, escolhe entre os pastos. */
    static void pastosRemocao() {
        QWidget pai;
        ViewPastosQt view(&pai);
        responderEntrada([](QInputDialog* d) { d->setIntValue(7); });
        assert(view.lerIdParaRemocao() == 7);

        view.mostrarPastos(doisPastos());
        responderEntrada([](QInputDialog* d) { d->setTextValue(d->comboBoxItems().at(0)); });
        assert(view.lerIdParaRemocao() == 2);
    }

    /** @brief O resultado aparece numa caixa de mensagem. */
    static void pastosResultado() {
        QWidget pai;
        ViewPastosQt view(&pai);
        std::string texto;
        quandoAbrirModal([&texto](QWidget* modal) {
            texto = textoDaMensagem(modal);
            static_cast<QDialog*>(modal)->accept();
        });
        view.mostrarResultado(true);
        assert(texto == "Operação realizada.");

        quandoAbrirModal([&texto](QWidget* modal) {
            texto = textoDaMensagem(modal);
            static_cast<QDialog*>(modal)->accept();
        });
        view.mostrarResultado(false);
        assert(texto.rfind("Recusado", 0) == 0);
    }

    /** @brief O login devolve o papel, o id e a fazenda escolhidos, com a boas-vindas no topo. */
    static void menuLogin() {
        ViewMenuQt view;
        view.mostrarBoasVindas();

        bool viuBoasVindas = false;
        quandoAbrirModal([&viuBoasVindas](QWidget* dialogo) {
            assert(dialogo->objectName() == QStringLiteral("dialogoLogin"));
            for (QLabel* rotulo : dialogo->findChildren<QLabel*>()) {
                if (rotulo->text().contains(QStringLiteral("Bem-vindo ao BoviCount"))) viuBoasVindas = true;
            }
            dialogo->findChild<QComboBox*>(QStringLiteral("papel"))->setCurrentIndex(1);
            dialogo->findChild<QSpinBox*>(QStringLiteral("idUsuario"))->setValue(8);
            dialogo->findChild<QSpinBox*>(QStringLiteral("idFazenda"))->setValue(3);
            dialogo->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
        });
        const Usuario usuario = view.lerLogin();

        assert(viuBoasVindas);
        assert(usuario.id() == 8);
        assert(usuario.role() == "Funcionário");  // o mesmo texto do console
        assert(usuario.propertyId() == 3);
    }

    /** @brief O menu mostra o usuário e devolve a opção clicada; fechar a janela é sair. */
    static void menuOpcoes() {
        ViewMenuQt view;
        view.mostrarMenu(Usuario(7, "Gestor", 1));
        QLabel* usuario = view.janela()->findChild<QLabel*>(QStringLiteral("usuario"));
        assert(usuario->text() == QStringLiteral("Usuário: Gestor (id 7, fazenda 1)"));

        clicarDepois(view.janela(), "opcao3");
        assert(view.lerOpcao() == 3);
        clicarDepois(view.janela(), "opcao10");
        assert(view.lerOpcao() == 10);
        clicarDepois(view.janela(), "opcao1");
        assert(view.lerOpcao() == 1);

        QTimer::singleShot(0, [&view]() { view.janela()->close(); });
        assert(view.lerOpcao() == 0);
    }

    /** @brief O login esconde o menu da sessão anterior. */
    static void menuLoginEscondeMenu() {
        ViewMenuQt view;
        clicarDepois(view.janela(), "opcao1");
        assert(view.lerOpcao() == 1);
        assert(view.janela()->isVisible());

        quandoAbrirModal([&view](QWidget* dialogo) {
            assert(!view.janela()->isVisible());
            static_cast<QDialog*>(dialogo)->accept();
        });
        view.lerLogin();
    }

    /** @brief Opção inválida e despedida aparecem em caixas de mensagem; a despedida esconde o menu. */
    static void menuMensagens() {
        ViewMenuQt view;
        std::string texto;

        quandoAbrirModal([&texto](QWidget* modal) {
            texto = textoDaMensagem(modal);
            static_cast<QDialog*>(modal)->accept();
        });
        view.mostrarOpcaoInvalida();
        assert(texto == "Opção inválida.");

        clicarDepois(view.janela(), "opcao0");
        view.lerOpcao();
        quandoAbrirModal([&texto](QWidget* modal) {
            texto = textoDaMensagem(modal);
            static_cast<QDialog*>(modal)->accept();
        });
        view.mostrarDespedida();
        assert(texto == "Até logo!");
        assert(!view.janela()->isVisible());
    }
};

/**
 * @brief Executa o teste unitário das views Qt.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    qputenv("QT_QPA_PLATFORM", "offscreen");  // as telas abrem sem monitor
    int argc = 1;
    char nome[] = "test_unit_views_qt";
    char* argv[] = {nome, nullptr};
    QApplication aplicacao(argc, argv);

    std::cout << "===== TESTE UNITARIO: VIEWS QT =====" << std::endl;
    TesteViewsQt::menuLogin();
    TesteViewsQt::menuOpcoes();
    TesteViewsQt::menuLoginEscondeMenu();
    TesteViewsQt::menuMensagens();
    TesteViewsQt::pastosLista();
    TesteViewsQt::pastosBusca();
    TesteViewsQt::pastosCadastro();
    TesteViewsQt::pastosEdicao();
    TesteViewsQt::pastosRemocao();
    TesteViewsQt::pastosResultado();
    TesteViewsQt::contagemFormulario();
    TesteViewsQt::contagemImagem();
    TesteViewsQt::contagemMensagens();
    std::cout << "  test_unit_views_qt: OK" << std::endl;
    std::cout << "====================================" << std::endl;
    return 0;
}
