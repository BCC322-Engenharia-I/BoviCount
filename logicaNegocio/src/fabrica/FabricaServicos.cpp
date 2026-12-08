/**
 * @file FabricaServicos.cpp
 * @brief Implementação da classe FabricaServicos.
 */
#include "fabrica/FabricaServicos.hpp"

#include "contagem_gado/servico_contagem_gado.h"
#include "historico/ServicoHistorico.hpp"
#include "pasto/ServicoPastos.hpp"

FabricaServicos::FabricaServicos(IRepositorioPastos& repositorioPastos,
                                 IRepositorioHistorico& repositorioHistorico,
                                 contagem_gado::MotorVisao& motor)
    : repositorioPastos(repositorioPastos),
      repositorioHistorico(repositorioHistorico),
      motor(motor) {}

std::unique_ptr<IServicoPastos> FabricaServicos::criarServicoPastos(const Sessao& sessao) {
    return std::unique_ptr<IServicoPastos>(new ServicoPastos(sessao, repositorioPastos));
}

std::unique_ptr<IServicoHistorico> FabricaServicos::criarServicoHistorico(const Sessao& sessao) {
    return std::unique_ptr<IServicoHistorico>(
        new ServicoHistorico(sessao, repositorioHistorico, repositorioPastos));
}

std::unique_ptr<contagem_gado::IServicoContagem>
FabricaServicos::criarServicoContagem(const Sessao& sessao) {
    return std::unique_ptr<contagem_gado::IServicoContagem>(
        new contagem_gado::ServicoContagem(sessao, motor));
}
