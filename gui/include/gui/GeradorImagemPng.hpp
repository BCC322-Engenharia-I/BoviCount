/**
 * @file GeradorImagemPng.hpp
 * @brief Declaração da classe GeradorImagemPng.
 */
#ifndef GERADOR_IMAGEM_PNG_HPP
#define GERADOR_IMAGEM_PNG_HPP


#include "core/Exportacao.hpp"
#include <string>
#include "gui/IGeradorImagem.hpp"

/**
 * @brief Gera uma imagem PNG branca válida nas dimensões pedidas.
 *
 * A imagem contém todos os pixels e pode ser aberta pelo Qt para a contagem e
 * para a geração posterior da versão marcada.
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

};

#endif // GERADOR_IMAGEM_PNG_HPP
