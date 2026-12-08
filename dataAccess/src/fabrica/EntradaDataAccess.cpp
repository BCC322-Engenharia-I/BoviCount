/**
 * @file EntradaDataAccess.cpp
 * @brief Implementação das funções de entrada do componente dataAccess.
 */
#include "fabrica/EntradaDataAccess.hpp"

#include <exception>
#include "fabrica/FabricaRepositoriosMemoria.hpp"
#include "fabrica/FabricaRepositoriosSQLite.hpp"

IFabricaRepositorios* bovicount_dataaccess_criar_fabrica(const char* caminhoDoBanco) {
    try {
        if (caminhoDoBanco == nullptr || caminhoDoBanco[0] == '\0') {
            return new FabricaRepositoriosMemoria();
        }
        return new FabricaRepositoriosSQLite(caminhoDoBanco);
    } catch (const std::exception&) {
        return nullptr;
    }
}

void bovicount_dataaccess_destruir_fabrica(IFabricaRepositorios* fabrica) {
    delete fabrica;
}
