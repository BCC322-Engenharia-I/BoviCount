/**
 * @file RegraCapacidadeMaximaPasto.hpp
 * @brief Declaração da classe RegraCapacidadeMaximaPasto, regra de pastos da Fazenda X.
 */
#ifndef FAZENDAX_REGRA_CAPACIDADE_MAXIMA_PASTO_HPP
#define FAZENDAX_REGRA_CAPACIDADE_MAXIMA_PASTO_HPP

#include "core/Regra.hpp"
#include "pasto/DadosPasto.hpp"

/**
 * @class RegraCapacidadeMaximaPasto
 * @brief Regra de pastos da Fazenda X: nenhum pasto pode ter capacidade acima de 500 animais.
 *
 * Implementa Regra<DadosPasto> e é registrada no IServicoPastos de cada login pela
 * composição da Fazenda X. É consultada no cadastro e na edição: uma capacidade igual
 * ao limite é aceita; só a maior que ele é recusada. Não guarda estado.
 *
 * @see Regra
 * @see IServicoPastos::add
 */
class RegraCapacidadeMaximaPasto : public Regra<DadosPasto> {
public:
    /** @brief Maior capacidade aceita para um pasto da Fazenda X. */
    static const int CAPACIDADE_MAXIMA = 500;

    /** @brief Cria a regra. */
    RegraCapacidadeMaximaPasto() = default;

    /** @brief Construtor de cópia: a regra não guarda estado. */
    RegraCapacidadeMaximaPasto(const RegraCapacidadeMaximaPasto&) = default;

    /** @brief Atribuição por cópia: a regra não guarda estado. */
    RegraCapacidadeMaximaPasto& operator=(const RegraCapacidadeMaximaPasto&) = default;

    /** @brief Destrutor. */
    ~RegraCapacidadeMaximaPasto() override = default;

    /**
     * @brief Confere a capacidade do pasto.
     * @param dados Dados do pasto a cadastrar ou editar.
     * @return @c true se a capacidade é no máximo CAPACIDADE_MAXIMA; @c false se passa dela.
     */
    bool allows(const DadosPasto& dados) const override;
};

#endif // FAZENDAX_REGRA_CAPACIDADE_MAXIMA_PASTO_HPP
