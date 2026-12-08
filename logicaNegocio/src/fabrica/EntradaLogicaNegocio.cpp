/**
 * @file EntradaLogicaNegocio.cpp
 * @brief Implementação das funções de entrada do componente logicaNegocio.
 */
#include "fabrica/EntradaLogicaNegocio.hpp"

#include <exception>
#include "fabrica/FabricaServicos.hpp"

IFabricaServicos* bovicount_logicanegocio_criar_fabrica(
    IRepositorioPastos* pastos, IRepositorioHistorico* historico, contagem_gado::MotorVisao* motor) {
    if (pastos == nullptr || historico == nullptr || motor == nullptr) {
        return nullptr;
    }
    try {
        return new FabricaServicos(*pastos, *historico, *motor);
    } catch (const std::exception&) {
        return nullptr;
    }
}

void bovicount_logicanegocio_destruir_fabrica(IFabricaServicos* fabrica) {
    delete fabrica;
}
