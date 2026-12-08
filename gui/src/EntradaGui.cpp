/**
 * @file EntradaGui.cpp
 * @brief Implementação das funções de entrada do componente gui.
 */
#include "gui/EntradaGui.hpp"

#include <cstring>
#include "gui/FabricaGuiConsole.hpp"

IFabricaGui* bovicount_gui_criar_fabrica(const char* familia) {
    try {
        if (familia == nullptr) {
            return nullptr;
        }
        if (std::strcmp(familia, "console") == 0) {
            return new FabricaGuiConsole();
        }
        return nullptr;
    } catch (...) {
        return nullptr;  // nenhuma exceção atravessa a fronteira extern "C"
    }
}

void bovicount_gui_destruir_fabrica(IFabricaGui* fabrica) {
    delete fabrica;
}
