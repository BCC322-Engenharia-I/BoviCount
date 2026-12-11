/**
 * @file IMarcadorImagem.hpp
 * @brief Declaração da interface IMarcadorImagem.
 */
#ifndef IMARCADOR_IMAGEM_HPP
#define IMARCADOR_IMAGEM_HPP

#include <string>
#include "contagem/Contagem.hpp"

/**
 * @brief Contrato de quem grava em disco uma cópia da foto com as caixas marcadas.
 *
 * A implementação recebe uma Contagem e devolve o caminho do novo arquivo.
 * A imagem original nunca é alterada.
 */
class IMarcadorImagem {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IMarcadorImagem() = default;

    /**
     * @brief Cria uma cópia da foto com um retângulo desenhado para cada caixa.
     * @param contagem Contagem cuja foto e marcações serão usadas.
     * @param caminhoMarcado Recebe o caminho do arquivo PNG criado.
     * @return @c true se a foto foi aberta, marcada e salva; @c false em caso de falha.
     */
    virtual bool marcar(const Contagem& contagem, std::string& caminhoMarcado) = 0;
};

#endif // IMARCADOR_IMAGEM_HPP
