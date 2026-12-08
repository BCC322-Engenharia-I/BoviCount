/**
 * @file IGeradorImagem.hpp
 * @brief Declaração da interface IGeradorImagem.
 */
#ifndef IGERADOR_IMAGEM_HPP
#define IGERADOR_IMAGEM_HPP


#include <string>

/**
 * @brief Contrato de quem grava em disco uma imagem de teste.
 *
 * Interface pura. Mantém a escrita de arquivos fora do controlador.
 */
class IGeradorImagem {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IGeradorImagem() = default;

    /**
     * @brief Grava uma imagem de teste com as dimensões pedidas.
     * @param caminho Arquivo a criar.
     * @param largura Largura em pixels.
     * @param altura  Altura em pixels.
     * @return @c true se o arquivo foi criado, @c false caso contrário.
     */
    virtual bool gerar(const std::string& caminho, int largura, int altura) = 0;
};

#endif // IGERADOR_IMAGEM_HPP