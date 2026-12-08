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
#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTimer>
#include "gui/ViewMenuQt.hpp"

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

/** @brief Testes das views Qt. */
class TesteViewsQt {
public:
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
    std::cout << "  test_unit_views_qt: OK" << std::endl;
    std::cout << "====================================" << std::endl;
    return 0;
}
