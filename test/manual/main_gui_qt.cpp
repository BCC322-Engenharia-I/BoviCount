/**
 * @file main_gui_qt.cpp
 * @brief Programa de teste manual que abre as telas Qt do BoviCount.
 *
 * Monta tudo pelas funções de entrada dos três componentes, com repositórios em
 * memória (os dados somem ao fechar), o MotorSimulado e a regra de salvamento do
 * app. Semeia dois pastos de exemplo na fazenda 1: entre com "Id da fazenda" = 1
 * para vê-los. O app de verdade (app/src/main.cpp) é montado na etapa 4.
 *
 * Uso:
 *  - `make compile-gui-qt-demo` e `make run-gui-qt-demo` abrem as telas;
 *  - `bin/gui_qt_demo --fumaca` percorre sozinho login, consulta de pastos e saída e
 *    termina com 0 se tudo abriu. Com @c QT_QPA_PLATFORM=offscreen roda sem tela (CI).
 */
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <memory>
#include <QApplication>
#include <QDialog>
#include <QInputDialog>
#include <QMessageBox>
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

namespace {

int etapa = 0;  ///< Etapa do roteiro do modo --fumaca (5 = concluído).

/**
 * @brief Procura uma janela de nível superior visível pelo nome de objeto.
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
 * @brief Roteiro do modo --fumaca: reage ao que estiver aberto a cada 50 ms.
 *
 * Login (Gestor, fazenda 1) -> consultar pastos (todos) -> confere os 2 pastos de
 * exemplo -> sair -> fecha a despedida. Desiste após 15 s.
 */
void iniciarFumaca() {
    static int voltas = 0;
    QTimer* relogio = new QTimer(QApplication::instance());
    QObject::connect(relogio, &QTimer::timeout, []() {
        if (++voltas > 300) {
            std::cerr << "fumaca: FALHOU na etapa " << etapa << std::endl;
            std::exit(1);
        }
        QWidget* modal = QApplication::activeModalWidget();
        if (etapa == 0 && modal != nullptr && modal->objectName() == QLatin1String("dialogoLogin")) {
            modal->findChild<QSpinBox*>(QStringLiteral("idUsuario"))->setValue(1);
            modal->findChild<QSpinBox*>(QStringLiteral("idFazenda"))->setValue(1);
            static_cast<QDialog*>(modal)->accept();
            etapa = 1;
        } else if (etapa == 1 && modal == nullptr && janelaVisivel("janelaMenu") != nullptr) {
            janelaVisivel("janelaMenu")->findChild<QPushButton*>(QStringLiteral("opcao3"))->click();
            etapa = 2;
        } else if (etapa == 2 && qobject_cast<QInputDialog*>(modal) != nullptr) {
            static_cast<QDialog*>(modal)->accept();  // busca vazia: todos os pastos
            etapa = 3;
        } else if (etapa == 3 && modal == nullptr && janelaVisivel("janelaPastos") != nullptr) {
            const int linhas = janelaVisivel("janelaPastos")
                                   ->findChild<QTableWidget*>(QStringLiteral("tabelaPastos"))->rowCount();
            if (linhas != 2) {
                std::cerr << "fumaca: esperava 2 pastos, achou " << linhas << std::endl;
                std::exit(1);
            }
            janelaVisivel("janelaMenu")->findChild<QPushButton*>(QStringLiteral("opcao0"))->click();
            etapa = 4;
        } else if (etapa == 4 && qobject_cast<QMessageBox*>(modal) != nullptr) {
            static_cast<QDialog*>(modal)->accept();  // "Até logo!"
            etapa = 5;
        }
    });
    relogio->start(50);
}

} // namespace

/**
 * @brief Monta o BoviCount com as telas Qt e atende um usuário por vez até ele sair.
 * @param argc Número de argumentos.
 * @param argv Argumentos; @c --fumaca percorre as telas sozinho.
 * @return 0 ao sair pelo menu; 1 se a montagem ou o modo --fumaca falharem.
 */
int main(int argc, char* argv[]) {
    const bool fumaca = argc > 1 && std::strcmp(argv[1], "--fumaca") == 0;

    MotorSimulado motor;
    RegraTotalAteCapacidade regraTotal;

    IFabricaRepositorios* repositorios = bovicount_dataaccess_criar_fabrica(nullptr);  // em memória
    if (repositorios == nullptr) return 1;
    std::unique_ptr<IRepositorioPastos> repoPastos = repositorios->criarRepositorioPastos();
    std::unique_ptr<IRepositorioHistorico> repoHistorico = repositorios->criarRepositorioHistorico();

    IFabricaServicos* servicos =
        bovicount_logicanegocio_criar_fabrica(repoPastos.get(), repoHistorico.get(), &motor);
    IFabricaGui* gui = bovicount_gui_criar_fabrica("qt");
    if (servicos == nullptr || gui == nullptr) return 1;

    // pastos de exemplo na fazenda 1
    {
        const Sessao gestor(Usuario(1, "Gestor", 1));
        std::unique_ptr<IServicoPastos> pastos = servicos->criarServicoPastos(gestor);
        Pasto criado;
        pastos->create(DadosPasto("Pasto do Corrego", "Norte", 120), criado);
        pastos->create(DadosPasto("Varzea", "Sul", 80), criado);
    }

    if (fumaca) iniciarFumaca();

    gui->viewMenu().mostrarBoasVindas();
    IControladorPrincipal::Saida saida = IControladorPrincipal::Saida::TrocarUsuario;
    while (saida == IControladorPrincipal::Saida::TrocarUsuario) {
        const Usuario usuario = gui->viewMenu().lerLogin();
        const Sessao sessao(usuario);

        // serviços e controladores são refeitos a cada login
        std::unique_ptr<IServicoPastos> servicoPastos = servicos->criarServicoPastos(sessao);
        std::unique_ptr<IServicoHistorico> servicoHistorico = servicos->criarServicoHistorico(sessao);
        servicoHistorico->add(regraTotal);
        std::unique_ptr<contagem_gado::IServicoContagem> servicoContagem = servicos->criarServicoContagem(sessao);

        saida = gui->criarControladorPrincipal(usuario, *servicoPastos, *servicoHistorico,
                                               *servicoContagem, motor)->executar();
    }

    bovicount_gui_destruir_fabrica(gui);
    bovicount_logicanegocio_destruir_fabrica(servicos);
    bovicount_dataaccess_destruir_fabrica(repositorios);
    if (fumaca) {
        if (etapa != 5) {
            std::cerr << "fumaca: FALHOU, parou na etapa " << etapa << std::endl;
            return 1;
        }
        std::cout << "fumaca: OK (login, consulta de pastos e saida)" << std::endl;
    }
    return 0;
}
