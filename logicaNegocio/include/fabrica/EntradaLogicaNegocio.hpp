/**
 * @file EntradaLogicaNegocio.hpp
 * @brief Funções de entrada (@c extern "C") do componente logicaNegocio.
 *
 * Seguem o formato descrito em EntradaDataAccess.hpp. A lógica de negócio recebe os
 * repositórios (e o motor) por ponteiros às interfaces, sem conhecer a fábrica nem os
 * mapeadores do dataAccess.
 */
#ifndef ENTRADA_LOGICA_NEGOCIO_HPP
#define ENTRADA_LOGICA_NEGOCIO_HPP

#include "core/Exportacao.hpp"
#include "contagem_gado/contagem_gado.h"
#include "fabrica/IFabricaServicos.hpp"
#include "historico/IRepositorioHistorico.hpp"
#include "pasto/IRepositorioPastos.hpp"

extern "C" {

/**
 * @brief Cria a fábrica de serviços.
 * @param pastos    Repositório de pastos; deve viver mais que a fábrica.
 * @param historico Repositório do histórico; deve viver mais que a fábrica.
 * @param motor     Motor de visão; deve viver mais que a fábrica.
 * @return A fábrica criada, ou @c nullptr se algum ponteiro for nulo ou a criação falhar.
 */
BOVICOUNT_LOGICA_API IFabricaServicos* bovicount_logicanegocio_criar_fabrica(
    IRepositorioPastos* pastos, IRepositorioHistorico* historico, contagem_gado::MotorVisao* motor);

/**
 * @brief Destrói uma fábrica criada por bovicount_logicanegocio_criar_fabrica.
 * @param fabrica Fábrica a destruir; @c nullptr é aceito e não faz nada.
 */
BOVICOUNT_LOGICA_API void bovicount_logicanegocio_destruir_fabrica(IFabricaServicos* fabrica);

}

#endif // ENTRADA_LOGICA_NEGOCIO_HPP
