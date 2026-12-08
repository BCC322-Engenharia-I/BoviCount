/**
 * @file IViewContagem.hpp
 * @brief Declaração da interface IViewContagem.
 */
#ifndef IVIEW_CONTAGEM_HPP
#define IVIEW_CONTAGEM_HPP


#include <string>
#include "contagem/Contagem.hpp"

/**
 * @brief Contrato da tela de contagem por foto e de criação de imagem de teste.
 *
 * Interface pura, sem atributos e sem dependência de toolkit gráfico.
 *
 * @see IControladorContagem
 */
class IViewContagem {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IViewContagem() = default;

    /**
     * @brief Pergunta qual foto será analisada.
     * @return Caminho informado, sem validação.
     */
    virtual std::string lerCaminhoImagem() = 0;

    /**
     * @brief Pergunta quantos animais o motor simulado deve detectar.
     * @return Quantidade informada.
     */
    virtual int lerQuantidadeAnimais() = 0;

    /**
     * @brief Informa se a análise foi realizada ou recusada.
     * @param ok @c true se foi realizada, @c false se foi recusada.
     */
    virtual void mostrarResultado(bool ok) = 0;

    /**
     * @brief Exibe o resultado de uma análise ainda não salva.
     * @param contagem Resultado da análise.
     */
    virtual void mostrarContagem(const Contagem& contagem) = 0;

    /**
     * @brief Pergunta o nome da imagem de teste a criar.
     * @return Nome do arquivo informado.
     */
    virtual std::string lerNomeArquivo() = 0;

    /**
     * @brief Pergunta a largura da imagem de teste.
     * @return Largura em pixels.
     */
    virtual int lerLargura() = 0;

    /**
     * @brief Pergunta a altura da imagem de teste.
     * @return Altura em pixels.
     */
    virtual int lerAltura() = 0;

    /**
     * @brief Informa que a imagem de teste foi criada.
     * @param nome    Nome do arquivo.
     * @param largura Largura em pixels.
     * @param altura  Altura em pixels.
     */
    virtual void mostrarImagemCriada(const std::string& nome, int largura, int altura) = 0;

    /** @brief Informa que não foi possível criar o arquivo. */
    virtual void mostrarFalhaCriacao() = 0;
};

#endif // IVIEW_CONTAGEM_HPP