/**
 * @file RegraTotalAteCapacidade.hpp
 * @brief Declaração da classe RegraTotalAteCapacidade.
 */
#ifndef REGRA_TOTAL_ATE_CAPACIDADE_HPP
#define REGRA_TOTAL_ATE_CAPACIDADE_HPP


#include "core/Exportacao.hpp"
#include "core/Regra.hpp"
#include "historico/DadosSalvamento.hpp"

/**
 * @brief Regra de salvamento: o total confirmado não pode passar da capacidade do pasto.
 *
 * Implementa Regra<DadosSalvamento>. Um total igual à capacidade é aceito; só é recusado o
 * total maior que ela. Não guarda estado: a mesma regra pode ser ligada a vários serviços.
 * É registrada pela composição do programa (main), sem alterar o framework de regras.
 *
 * @par Exemplo
 * @code
 * RegraTotalAteCapacidade regra;
 * historico.add(regra);   // historico: ServicoHistorico; a regra deve viver mais que ele
 * @endcode
 *
 * @see Regra
 * @see DadosSalvamento
 * @see ServicoHistorico::add
 */
class BOVICOUNT_LOGICA_API RegraTotalAteCapacidade : public Regra<DadosSalvamento> {
public:
    /** @brief Cria a regra. */
    RegraTotalAteCapacidade();

    /** @brief Construtor de cópia: a regra não guarda estado. */
    RegraTotalAteCapacidade(const RegraTotalAteCapacidade&) = default;

    /** @brief Atribuição por cópia: a regra não guarda estado. */
    RegraTotalAteCapacidade& operator=(const RegraTotalAteCapacidade&) = default;

    /** @brief Destrutor. */
    ~RegraTotalAteCapacidade() override = default;

    /**
     * @brief Confere se o total confirmado cabe no pasto.
     * @param dados Total confirmado e capacidade do pasto contado.
     * @return @c true se o total confirmado é menor ou igual à capacidade;
     *         @c false se passa dela.
     */
    bool allows(const DadosSalvamento& dados) const override;
};

#endif // REGRA_TOTAL_ATE_CAPACIDADE_HPP
