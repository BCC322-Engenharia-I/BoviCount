/**
 * @file GeradorImagemPng.hpp
 * @brief Declaração da classe GeradorImagemPng.
 */
#ifndef GERADOR_IMAGEM_PNG_HPP
#define GERADOR_IMAGEM_PNG_HPP


#include "core/Exportacao.hpp"
#include <ostream>
#include <string>
#include "gui/IGeradorImagem.hpp"

/**
 * @brief Grava um arquivo com cabeçalho PNG válido nas dimensões pedidas.
 *
 * O arquivo tem só a assinatura e o bloco IHDR, sem os pixels. Serve para testar
 * o formato e o limite de 4K sem uma foto real.
 */
class BOVICOUNT_GUI_API GeradorImagemPng : public IGeradorImagem {
public:
    /** @brief Construtor padrão: o gerador não tem estado. */
    GeradorImagemPng() = default;

    /** @brief Construtor de cópia. */
    GeradorImagemPng(const GeradorImagemPng&) = default;

    /** @brief Atribuição por cópia. */
    GeradorImagemPng& operator=(const GeradorImagemPng&) = default;

    /** @brief Destrutor. */
    ~GeradorImagemPng() override = default;

    /** @copydoc IGeradorImagem::gerar */
    bool gerar(const std::string& caminho, int largura, int altura) override;

private:
    /**
     * @brief Escreve um inteiro de 32 bits com o byte mais significativo primeiro.
     * @param arquivo Onde escrever.
     * @param n       Valor a escrever.
     */
    static void escreverInt32(std::ostream& arquivo, unsigned int n);
};

#endif // GERADOR_IMAGEM_PNG_HPP
