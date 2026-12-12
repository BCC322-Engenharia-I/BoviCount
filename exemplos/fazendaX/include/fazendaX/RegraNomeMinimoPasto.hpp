/**
 * @file RegraNomeMinimoPasto.hpp
 * @brief Declaração da classe RegraNomeMinimoPasto, regra de pastos da Fazenda X.
 */
#ifndef FAZENDAX_REGRA_NOME_MINIMO_PASTO_HPP
#define FAZENDAX_REGRA_NOME_MINIMO_PASTO_HPP

#include "core/Regra.hpp"
#include "pasto/DadosPasto.hpp"

/**
 * @class RegraNomeMinimoPasto
 * @brief Regra de pastos da Fazenda X: o nome do pasto precisa ter ao menos 3 letras.
 *
 * Implementa Regra<DadosPasto>. Na composição da Fazenda X, entra numa
 * RegraComposta<DadosPasto> junto com a RegraCapacidadeMaximaPasto, e o grupo é registrado
 * no IServicoPastos de cada login com um único add(). É consultada no cadastro e na edição.
 *
 * Contam como letras as letras ASCII (a-z, A-Z) e cada caractere UTF-8 fora do ASCII (as
 * letras acentuadas, como "á" e "Ç"). Espaços, dígitos e pontuação não contam: "P 1" tem
 * uma letra só e é recusado; "Ipê" tem três e é aceito. Não guarda estado.
 *
 * @see Regra
 * @see RegraComposta
 * @see IServicoPastos::add
 */
class RegraNomeMinimoPasto : public Regra<DadosPasto> {
public:
    /** @brief Menor quantidade de letras aceita no nome de um pasto da Fazenda X. */
    static const int MINIMO_LETRAS = 3;

    /** @brief Cria a regra. */
    RegraNomeMinimoPasto() = default;

    /** @brief Construtor de cópia: a regra não guarda estado. */
    RegraNomeMinimoPasto(const RegraNomeMinimoPasto&) = default;

    /** @brief Atribuição por cópia: a regra não guarda estado. */
    RegraNomeMinimoPasto& operator=(const RegraNomeMinimoPasto&) = default;

    /** @brief Destrutor. */
    ~RegraNomeMinimoPasto() override = default;

    /**
     * @brief Conta as letras do nome do pasto.
     * @param dados Dados do pasto a cadastrar ou editar.
     * @return @c true se o nome tem ao menos MINIMO_LETRAS letras; @c false se tem menos.
     */
    bool allows(const DadosPasto& dados) const override;
};

#endif // FAZENDAX_REGRA_NOME_MINIMO_PASTO_HPP
