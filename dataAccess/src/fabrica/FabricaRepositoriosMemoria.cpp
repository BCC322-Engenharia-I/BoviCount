/**
 * @file FabricaRepositoriosMemoria.cpp
 * @brief Implementação da classe FabricaRepositoriosMemoria.
 */
#include "fabrica/FabricaRepositoriosMemoria.hpp"

#include "historico/RepositorioHistorico.hpp"
#include "pasto/RepositorioPastos.hpp"

FabricaRepositoriosMemoria::FabricaRepositoriosMemoria() {}

std::unique_ptr<IRepositorioPastos> FabricaRepositoriosMemoria::criarRepositorioPastos() {
    return std::unique_ptr<IRepositorioPastos>(new RepositorioPastos());
}

std::unique_ptr<IRepositorioHistorico> FabricaRepositoriosMemoria::criarRepositorioHistorico() {
    return std::unique_ptr<IRepositorioHistorico>(new RepositorioHistorico());
}
