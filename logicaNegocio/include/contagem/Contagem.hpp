/**
 * @file Contagem.hpp
 * @brief Declaração da classe Contagem.
 */

#ifndef CONTAGEM_HPP
#define CONTAGEM_HPP

#include "core/Exportacao.hpp"
#include "core/Colecao.hpp"
#include "core/Handle.hpp"
#include "contagem/Imagem.hpp"
#include "contagem/Retangulo.hpp"

class CorpoContagem;

/**
 * @class Contagem
 * @brief O resultado da análise de uma foto.
 *
 * Traz a foto analisada, uma marcação (Retangulo) para cada animal e o tempo
 * gasto na análise. Ainda **não** é o histórico: só vira histórico quando o
 * usuário confirma o total e chama ServicoHistorico::save.
 *
 * O total de animais é a quantidade de marcações; uma foto sem animais gera
 * uma Contagem válida com total 0.
 *
 * Internamente, Contagem é um handle para um CorpoContagem compartilhado e
 * contado. Copiar uma Contagem compartilha o corpo e incrementa seu contador,
 * sem copiar a coleção de marcações.
 *
 * @par Por que não há copy-on-write
 * A interface pública oferece apenas getters e CorpoContagem é imutável.
 * Portanto, não há escrita sobre um corpo compartilhado que exija separar uma
 * cópia: todas as Contagens podem compartilhar o mesmo corpo com segurança.
 *
 * @see Registro
 * @see ServicoHistorico::save
 */
class BOVICOUNT_LOGICA_API Contagem {
public:
    /** @brief Cria uma contagem vazia: sem foto, sem marcações, tempo 0. */
    Contagem();

    /**
     * @brief Cria uma contagem a partir do resultado de uma análise.
     * @param imagem Foto que foi analisada.
     * @param caixas Uma marcação para cada animal encontrado.
     * @param segundos Tempo gasto na análise, em segundos.
     */
    Contagem(const Imagem& imagem, const Colecao<Retangulo>& caixas, double segundos);

    /**
     * @brief Construtor de cópia: compartilha o corpo da outra Contagem.
     * @param outra Contagem cujo corpo será compartilhado.
     */
    Contagem(const Contagem& outra);

    /**
     * @brief Atribuição por cópia: passa a compartilhar o corpo de outra Contagem.
     * @param outra Contagem cujo corpo será compartilhado.
     * @return Esta Contagem.
     */
    Contagem& operator=(const Contagem& outra);

    /** @brief Libera a referência ao corpo compartilhado. */
    ~Contagem();

    /** @brief Devolve o total de animais encontrados (número de marcações). */
    int total() const;

    /** @brief Devolve o tempo gasto na análise, em segundos. */
    double processingSeconds() const;

    /** @brief Devolve as marcações, uma para cada animal. */
    Colecao<Retangulo> boxes() const;

    /** @brief Devolve a foto que foi analisada. */
    Imagem image() const;

private:
    friend class TesteContagem; ///< Acesso do teste unitário (test_unit_contagem.cpp).

    Handle<CorpoContagem> corpo; ///< Corpo imutável compartilhado entre cópias.
};

#endif
