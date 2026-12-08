/**
 * @file IServicoContagem.hpp
 * @brief Declaração da interface IServicoContagem.
 */
#ifndef ISERVICO_CONTAGEM_HPP
#define ISERVICO_CONTAGEM_HPP


#include "contagem/Contagem.hpp"
#include "contagem/Imagem.hpp"

namespace contagem_gado {

/**
 * @class IServicoContagem
 * @brief Contrato do serviço que conta o gado a partir de uma foto.
 *
 * Interface pura: sem atributos nem construtores.
 *
 * @see ServicoContagem
 */
class IServicoContagem {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IServicoContagem() = default;

    /**
     * @brief Valida uma imagem e obtém a contagem de animais.
     * @param imagem   Imagem a ser analisada.
     * @param contagem Recebe o resultado quando o retorno é true; permanece
     *                 inalterada quando o retorno é false.
     * @return @c true se a análise foi concluída, @c false se recusou ou falhou.
     */
    virtual bool countByImage(const Imagem& imagem, Contagem& contagem) = 0;
};

} // namespace contagem_gado

#endif // ISERVICO_CONTAGEM_HPP
