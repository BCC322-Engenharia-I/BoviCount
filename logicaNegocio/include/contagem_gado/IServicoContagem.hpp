/**
 * @file IServicoContagem.hpp
 * @brief Declaração da interface IServicoContagem.
 */
#ifndef ISERVICO_CONTAGEM_HPP
#define ISERVICO_CONTAGEM_HPP


#include "contagem/Contagem.hpp"
#include "contagem/Imagem.hpp"
#include "core/Regra.hpp"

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

    /**
     * @brief Liga à contagem uma regra própria da fazenda.
     *
     * A regra avalia o resultado da análise; se recusar, countByImage() devolve false.
     *
     * @param regra Regra a aplicar; não é copiada e deve viver mais que o serviço.
     */
    virtual void add(const Regra<Contagem>& regra) = 0;
};

} // namespace contagem_gado

#endif // ISERVICO_CONTAGEM_HPP
