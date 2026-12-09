/**
 * @file RegraPeriodoMaximoConsulta.hpp
 * @brief Declaração da classe RegraPeriodoMaximoConsulta, regra de consulta do histórico
 *        da Fazenda X.
 */
#ifndef FAZENDAX_REGRA_PERIODO_MAXIMO_CONSULTA_HPP
#define FAZENDAX_REGRA_PERIODO_MAXIMO_CONSULTA_HPP

#include "core/Regra.hpp"
#include "historico/FiltroHistorico.hpp"

/**
 * @class RegraPeriodoMaximoConsulta
 * @brief Regra de consulta do histórico da Fazenda X: o período tem no máximo 90 dias.
 *
 * Implementa Regra<FiltroHistorico> e é registrada no IServicoHistorico de cada login
 * pela composição da Fazenda X. É consultada pela consulta do histórico e pelo erro da
 * contagem. Os dias são contados incluindo o primeiro e o último (de 01/01 a 31/03/2026
 * são 90 dias). Um período invertido (fim antes do início) não é recusado por esta
 * regra: ele continua a cargo do serviço. Não guarda estado.
 *
 * @see Regra
 * @see IServicoHistorico::add
 */
class RegraPeriodoMaximoConsulta : public Regra<FiltroHistorico> {
public:
    /** @brief Maior período de consulta aceito, em dias (incluindo o primeiro e o último). */
    static const int DIAS_MAXIMOS = 90;

    /** @brief Cria a regra. */
    RegraPeriodoMaximoConsulta() = default;

    /** @brief Construtor de cópia: a regra não guarda estado. */
    RegraPeriodoMaximoConsulta(const RegraPeriodoMaximoConsulta&) = default;

    /** @brief Atribuição por cópia: a regra não guarda estado. */
    RegraPeriodoMaximoConsulta& operator=(const RegraPeriodoMaximoConsulta&) = default;

    /** @brief Destrutor. */
    ~RegraPeriodoMaximoConsulta() override = default;

    /**
     * @brief Confere o tamanho do período do filtro.
     * @param filtro Filtro da consulta (período, pasto e funcionário).
     * @return @c true se o período tem no máximo DIAS_MAXIMOS dias; @c false se passa disso.
     */
    bool allows(const FiltroHistorico& filtro) const override;

    /**
     * @brief Quantos dias o período tem, incluindo o primeiro e o último.
     * @param inicio Primeiro dia do período.
     * @param fim    Último dia do período.
     * @return Número de dias (1 quando as datas são iguais; 0 ou negativo se @p fim vem
     *         antes de @p inicio).
     */
    static long diasNoPeriodo(const Data& inicio, const Data& fim);
};

#endif // FAZENDAX_REGRA_PERIODO_MAXIMO_CONSULTA_HPP
