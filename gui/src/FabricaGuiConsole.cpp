/**
 * @file FabricaGuiConsole.cpp
 * @brief Implementação da classe FabricaGuiConsole.
 */
#include "gui/FabricaGuiConsole.hpp"

FabricaGuiConsole::FabricaGuiConsole(std::istream& entrada, std::ostream& saida)
    : console(entrada, saida),
      menu(console),
      pastos(console),
      contagem(console),
      historico(console, pastos) {}

IViewMenu& FabricaGuiConsole::viewMenu() { return menu; }

IViewPastos& FabricaGuiConsole::viewPastos() { return pastos; }

IViewContagem& FabricaGuiConsole::viewContagem() { return contagem; }

IViewHistorico& FabricaGuiConsole::viewHistorico() { return historico; }
