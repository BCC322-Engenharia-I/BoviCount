/**
 * @file RegraContagemComAnimais.hpp
 * @brief Declaração da classe RegraContagemComAnimais, regra de contagem da Fazenda X.
 */
#ifndef FAZENDAX_REGRA_CONTAGEM_COM_ANIMAIS_HPP
#define FAZENDAX_REGRA_CONTAGEM_COM_ANIMAIS_HPP

#include "contagem/Contagem.hpp"
#include "core/Regra.hpp"

/**
 * @class RegraContagemComAnimais
 * @brief Regra de contagem da Fazenda X: uma contagem sem nenhum animal é recusada.
 *
 * Implementa Regra<Contagem> e é registrada no IServicoContagem de cada login pela
 * composição da Fazenda X. Uma foto em que o motor não detecta nenhum animal costuma
 * ser uma foto errada, então a Fazenda X prefere recusá-la a guardar um total 0. Não
 * guarda estado.
 *
 * @see Regra
 * @see contagem_gado::IServicoContagem::add
 */
class RegraContagemComAnimais : public Regra<Contagem> {
public:
    /** @brief Cria a regra. */
    RegraContagemComAnimais() = default;

    /** @brief Construtor de cópia: a regra não guarda estado. */
    RegraContagemComAnimais(const RegraContagemComAnimais&) = default;

    /** @brief Atribuição por cópia: a regra não guarda estado. */
    RegraContagemComAnimais& operator=(const RegraContagemComAnimais&) = default;

    /** @brief Destrutor. */
    ~RegraContagemComAnimais() override = default;

    /**
     * @brief Confere se a contagem encontrou algum animal.
     * @param contagem Resultado da análise da foto.
     * @return @c true se o total é maior que 0; @c false se nenhum animal foi detectado.
     */
    bool allows(const Contagem& contagem) const override;
};

#endif // FAZENDAX_REGRA_CONTAGEM_COM_ANIMAIS_HPP
