/**
 * @file FabricaGuiQt.cpp
 * @brief Implementação da classe FabricaGuiQt.
 */
#include "gui/FabricaGuiQt.hpp"

#include <stdexcept>
#include <QApplication>
#include "gui/ConsoleIO.hpp"
#include "gui/ViewContagemConsole.hpp"
#include "gui/ViewHistoricoConsole.hpp"
#include "gui/ViewMenuQt.hpp"
#include "gui/ViewPastosConsole.hpp"
#include "gui/ViewPastosQt.hpp"

namespace {

// O QApplication guarda referências a argc e argv: precisam durar o programa todo.
int argcQt = 1;
char nomePrograma[] = "BoviCount";
char* argvQt[] = {nomePrograma, nullptr};

// Cria um QApplication se ainda não houver aplicação Qt; devolve vazio se já existia um.
// Uma aplicação existente sem widgets (QCoreApplication) não serve para abrir janelas.
std::unique_ptr<QApplication> garantirAplicacao() {
    QCoreApplication* existente = QCoreApplication::instance();
    if (existente == nullptr) {
        return std::unique_ptr<QApplication>(new QApplication(argcQt, argvQt));
    }
    if (qobject_cast<QApplication*>(existente) == nullptr) {
        throw std::runtime_error("ja existe uma aplicacao Qt sem widgets (QCoreApplication)");
    }
    return nullptr;
}

} // namespace

// Contagem e histórico ainda usam as views de console até as telas Qt ficarem prontas
// (o histórico de console lista os pastos por uma view de pastos de console).
// O menu vem primeiro: a janela dele é a principal, sobre a qual as outras telas abrem diálogos,
// e é destruída por último.
struct FabricaGuiQt::Views {
    ViewMenuQt menu;
    ViewPastosQt pastos;
    ConsoleIO console;
    ViewPastosConsole pastosConsole;
    ViewContagemConsole contagem;
    ViewHistoricoConsole historico;

    Views()
        : menu(), pastos(menu.janela()), console(), pastosConsole(console), contagem(console),
          historico(console, pastosConsole) {}
};

FabricaGuiQt::FabricaGuiQt() : aplicacao(garantirAplicacao()), views(new Views()) {}

FabricaGuiQt::~FabricaGuiQt() {
    views.reset();      // as views (e as janelas delas) antes do QApplication
    aplicacao.reset();
}

IViewMenu& FabricaGuiQt::viewMenu() { return views->menu; }

IViewPastos& FabricaGuiQt::viewPastos() { return views->pastos; }

IViewContagem& FabricaGuiQt::viewContagem() { return views->contagem; }

IViewHistorico& FabricaGuiQt::viewHistorico() { return views->historico; }
