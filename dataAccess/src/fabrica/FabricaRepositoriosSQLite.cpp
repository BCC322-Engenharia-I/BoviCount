/**
 * @file FabricaRepositoriosSQLite.cpp
 * @brief Implementação da classe FabricaRepositoriosSQLite.
 */
#include "fabrica/FabricaRepositoriosSQLite.hpp"

#include "historico/MapeadorRegistro.hpp"
#include "pasto/MapeadorPasto.hpp"

FabricaRepositoriosSQLite::FabricaRepositoriosSQLite(const std::string& caminhoDoBanco)
    : conexao(caminhoDoBanco) {}

std::unique_ptr<IRepositorioPastos> FabricaRepositoriosSQLite::criarRepositorioPastos() {
    return std::unique_ptr<IRepositorioPastos>(new MapeadorPasto(conexao));
}

std::unique_ptr<IRepositorioHistorico> FabricaRepositoriosSQLite::criarRepositorioHistorico() {
    return std::unique_ptr<IRepositorioHistorico>(new MapeadorRegistro(conexao));
}
