/**
 * @file DadosSalvamento.hpp
 * @brief Declaração da classe DadosSalvamento.
 */
#ifndef DADOS_SALVAMENTO_HPP
#define DADOS_SALVAMENTO_HPP


#include "core/Exportacao.hpp"
/**
 * @brief Dados de uma contagem que o usuário quer salvar, avaliados pelas regras de salvamento.
 *
 * Objeto de valor sem validação própria: reúne o total confirmado pelo usuário e a capacidade
 * do pasto contado. É o tipo das regras (Regra) que o ServicoHistorico consulta antes de
 * guardar uma contagem; as conferências básicas do salvamento (papel, foto, total não
 * negativo e pasto da fazenda) continuam sendo feitas pelo ServicoHistorico.
 *
 * @see ServicoHistorico::add
 * @see ServicoHistorico::save
 * @see RegraTotalAteCapacidade
 */
class BOVICOUNT_LOGICA_API DadosSalvamento {
private:
    int totalConfirmado;    ///< Total confirmado (ou corrigido) pelo usuário.
    int capacidade;         ///< Máximo de animais que o pasto contado comporta.

public:
    /** @brief Construtor padrão: total confirmado 0 e capacidade 0. */
    DadosSalvamento();

    /**
     * @brief Cria os dados de um salvamento.
     * @param totalConfirmado Total confirmado (ou corrigido) pelo usuário.
     * @param capacidade      Máximo de animais que o pasto contado comporta.
     */
    DadosSalvamento(int totalConfirmado, int capacidade);

    /** @brief Construtor de cópia: copia o total confirmado e a capacidade de outro DadosSalvamento. */
    DadosSalvamento(const DadosSalvamento&) = default;

    /** @brief Atribuição por cópia: copia o total confirmado e a capacidade de outro DadosSalvamento. */
    DadosSalvamento& operator=(const DadosSalvamento&) = default;

    /** @brief Destrutor. */
    ~DadosSalvamento() = default;

    /** @brief Total confirmado (ou corrigido) pelo usuário. */
    int confirmedTotal() const;

    /** @brief Máximo de animais que o pasto contado comporta. */
    int capacity() const;
};

#endif // DADOS_SALVAMENTO_HPP
