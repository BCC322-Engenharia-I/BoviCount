/**
 * @file IViewHistorico.hpp
 * @brief Declaração da interface IViewHistorico.
 */
#ifndef IVIEW_HISTORICO_HPP
#define IVIEW_HISTORICO_HPP


#include "core/Colecao.hpp"
#include "historico/FiltroHistorico.hpp"
#include "historico/Registro.hpp"
#include "pasto/Pasto.hpp"

/**
 * @brief Contrato da tela de histórico (salvar, consultar e medir o erro).
 *
 * Interface pura, sem atributos e sem dependência de toolkit gráfico.
 *
 * @see IControladorHistorico
 */
class IViewHistorico {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IViewHistorico() = default;

    /** @brief Informa que ainda não há contagem para salvar. */
    virtual void mostrarSemContagem() = 0;

    /**
     * @brief Exibe o total calculado da contagem que será salva.
     * @param total Total calculado pelo sistema.
     */
    virtual void mostrarContagemCalculada(int total) = 0;

    /**
     * @brief Exibe os pastos entre os quais o usuário escolhe.
     * @param pastos Pastos da fazenda; pode vir vazia.
     */
    virtual void mostrarPastos(const Colecao<Pasto>& pastos) = 0;

    /**
     * @brief Pergunta em qual pasto a contagem foi feita.
     * @return Número informado.
     */
    virtual int lerIdPasto() = 0;

    /**
     * @brief Pergunta o total confirmado (ou corrigido) pelo usuário.
     * @return Total informado, sem validação.
     */
    virtual int lerTotalConfirmado() = 0;

    /**
     * @brief Pede a confirmação do salvamento.
     * @return @c true se o usuário confirmou.
     */
    virtual bool confirmarSalvamento() = 0;

    /** @brief Informa que o salvamento foi cancelado. */
    virtual void mostrarCancelamento() = 0;

    /** @brief Informa que não foi possível gerar a imagem marcada e nada foi salvo. */
    virtual void mostrarFalhaMarcacao() = 0;

    /**
     * @brief Informa se o salvamento foi realizado ou recusado.
     * @param ok @c true se foi realizado, @c false se foi recusado.
     */
    virtual void mostrarResultado(bool ok) = 0;

    /**
     * @brief Exibe o resumo do registro recém-salvo.
     * @param registro Registro devolvido pelo serviço.
     */
    virtual void mostrarRegistroSalvo(const Registro& registro) = 0;

    /**
     * @brief Pergunta o período, o pasto e o funcionário da busca.
     * @return Filtro montado com as respostas.
     */
    virtual FiltroHistorico lerFiltro() = 0;

    /**
     * @brief Exibe as contagens encontradas.
     * @param registros Registros a exibir; se vazia, informa que nada foi encontrado.
     */
    virtual void mostrarRegistros(const Colecao<Registro>& registros) = 0;

    /**
     * @brief Exibe o erro médio da contagem.
     * @param taxa Erro médio, em %.
     */
    virtual void mostrarErro(double taxa) = 0;

    /** @brief Informa que não foi possível calcular o erro. */
    virtual void mostrarErroIndisponivel() = 0;
};

#endif // IVIEW_HISTORICO_HPP