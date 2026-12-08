/**
 * @file IViewPastos.hpp
 * @brief Declaração da interface IViewPastos.
 */
#ifndef IVIEW_PASTOS_HPP
#define IVIEW_PASTOS_HPP


#include <string>
#include "core/Colecao.hpp"
#include "pasto/DadosPasto.hpp"
#include "pasto/Pasto.hpp"

/**
 * @brief Contrato da tela de pastos (ler entradas e exibir respostas).
 *
 * Interface pura, sem atributos e sem dependência de toolkit gráfico. A view
 * só pergunta e mostra: quem decide o que fazer é o controlador.
 *
 * @see IControladorPastos
 */
class IViewPastos {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IViewPastos() = default;

    /**
     * @brief Pergunta o nome a buscar.
     * @return Texto digitado; vazio significa todos os pastos.
     */
    virtual std::string lerBusca() = 0;

    /**
     * @brief Pergunta os dados de um pasto a cadastrar.
     * @return Nome, localização e capacidade informados, sem validação.
     */
    virtual DadosPasto lerNovoPasto() = 0;

    /**
     * @brief Pergunta qual pasto será editado.
     * @return Número informado.
     */
    virtual int lerIdParaEdicao() = 0;

    /**
     * @brief Pergunta os novos dados do pasto em edição.
     * @return Nome, localização e capacidade informados, sem validação.
     */
    virtual DadosPasto lerDadosEdicao() = 0;

    /**
     * @brief Pergunta qual pasto será removido.
     * @return Número informado.
     */
    virtual int lerIdParaRemocao() = 0;

    /**
     * @brief Exibe uma lista de pastos.
     * @param pastos Pastos a exibir; se vazia, informa que nada foi encontrado.
     */
    virtual void mostrarPastos(const Colecao<Pasto>& pastos) = 0;

    /**
     * @brief Exibe um único pasto.
     * @param pasto Pasto a exibir.
     */
    virtual void mostrarPasto(const Pasto& pasto) = 0;

    /**
     * @brief Informa se a operação foi realizada ou recusada.
     * @param ok @c true se foi realizada, @c false se foi recusada.
     */
    virtual void mostrarResultado(bool ok) = 0;
};

#endif // IVIEW_PASTOS_HPP