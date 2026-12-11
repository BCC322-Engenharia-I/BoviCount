/**
 * @file ViewHistoricoQt.hpp
 * @brief Declaração da classe ViewHistoricoQt.
 */
#ifndef VIEW_HISTORICO_QT_HPP
#define VIEW_HISTORICO_QT_HPP


#include "core/Exportacao.hpp"
#include <optional>
#include <vector>
#include <QDialog>
#include <QLabel>
#include <QTableWidget>
#include "gui/IViewHistorico.hpp"

/**
 * @brief Tela de histórico em Qt: formulários modais e uma janela de registros.
 *
 * Salvar:
 *  - mostrarContagemCalculada() e mostrarPastos() só guardam o total e os pastos;
 *  - lerIdPasto() abre o formulário com o total calculado, a escolha do pasto e o
 *    total confirmado (que começa igual ao calculado); lerTotalConfirmado() devolve
 *    o total já informado;
 *  - confirmarSalvamento() pergunta "Confirma o salvamento?"; se o formulário foi
 *    cancelado, devolve @c false sem perguntar, e o controlador mostra o cancelamento.
 *
 * Consultar e calcular o erro: lerFiltro() abre o formulário do período, do pasto e
 * do funcionário. Se for cancelado, o resultado seguinte (registros ou erro) não é
 * mostrado. Os registros aparecem numa janela não modal.
 *
 * Uma gravação aceita não abre caixa própria em mostrarResultado(): o
 * mostrarRegistroSalvo() seguinte já informa o registro salvo.
 *
 * Nomes de objeto (para os testes): @c "dialogoSalvar", @c "pasto", @c "idPasto",
 * @c "totalConfirmado", @c "dialogoFiltro", @c "inicio", @c "fim", @c "pastoFiltro",
 * @c "operadorFiltro", @c "janelaHistorico", @c "tabelaRegistros" e @c "semRegistros".
 *
 * @see ControladorHistorico
 */
class BOVICOUNT_GUI_API ViewHistoricoQt : public IViewHistorico {
public:
    /**
     * @brief Cria a view e a janela de registros, ainda escondida.
     * @param pai Janela sobre a qual os diálogos abrem (a do menu); deve viver mais que a view.
     */
    explicit ViewHistoricoQt(QWidget* pai);

    /** @brief Cópia proibida: a view é dona da janela de registros. */
    ViewHistoricoQt(const ViewHistoricoQt&) = delete;

    /** @brief Atribuição proibida: a view é dona da janela de registros. */
    ViewHistoricoQt& operator=(const ViewHistoricoQt&) = delete;

    /** @brief Destrutor. */
    ~ViewHistoricoQt() override = default;

    /** @brief Avisa, numa caixa de mensagem, que ainda não há contagem para salvar. */
    void mostrarSemContagem() override;

    /**
     * @brief Guarda o total calculado, exibido no formulário de salvamento.
     * @param total Total calculado pelo sistema.
     */
    void mostrarContagemCalculada(int total) override;

    /**
     * @brief Guarda os pastos entre os quais o usuário escolhe no formulário de salvamento.
     * @param pastos Pastos da fazenda; pode vir vazia (o formulário pede o número).
     */
    void mostrarPastos(const Colecao<Pasto>& pastos) override;

    /**
     * @brief Abre o formulário de salvamento (pasto e total confirmado).
     * @return Número do pasto escolhido; 0 se cancelado.
     */
    int lerIdPasto() override;

    /**
     * @brief Total confirmado no formulário de salvamento.
     * @return O total; sem formulário antes, pergunta num diálogo (0 se cancelado).
     */
    int lerTotalConfirmado() override;

    /**
     * @brief Pede a confirmação do salvamento.
     * @return @c true se o usuário confirmou; @c false, sem perguntar, se o formulário foi cancelado.
     */
    bool confirmarSalvamento() override;

    /** @brief Informa, numa caixa de mensagem, que o salvamento foi cancelado. */
    void mostrarCancelamento() override;

    /**
     * @brief Avisa, numa caixa de mensagem, que o salvamento foi recusado.
     * @param ok @c true se foi realizado (nada a mostrar ainda), @c false se foi recusado.
     */
    void mostrarResultado(bool ok) override;

    /**
     * @brief Mostra o resumo do registro recém-salvo, numa caixa de mensagem.
     * @param registro Registro devolvido pelo serviço.
     */
    void mostrarRegistroSalvo(const Registro& registro) override;

    /**
     * @brief Abre o formulário do filtro (período, pasto e funcionário).
     * @return Filtro montado com as respostas; se cancelado, o próximo resultado não é mostrado.
     */
    FiltroHistorico lerFiltro() override;

    /**
     * @brief Mostra as contagens encontradas na janela de registros.
     * @param registros Registros a exibir; se vazia, a janela informa que nada foi encontrado.
     */
    void mostrarRegistros(const Colecao<Registro>& registros) override;

    /**
     * @brief Mostra o erro médio da contagem, numa caixa de mensagem.
     * @param taxa Erro médio, em %.
     */
    void mostrarErro(double taxa) override;

    /** @brief Avisa, numa caixa de mensagem, que não foi possível calcular o erro. */
    void mostrarErroIndisponivel() override;

    /** @brief Avisa, numa caixa de mensagem, que a imagem marcada não pôde ser gerada e nada foi salvo. */
    void mostrarFalhaMarcacao() override;

private:
    friend class TesteViewsQt; ///< Acesso do teste unitário (test_unit_views_qt.cpp).

    /**
     * @brief Consome o aviso de filtro cancelado.
     * @return @c true se o último filtro foi cancelado (e o resultado não deve ser mostrado).
     */
    bool consultaCancelada();

    QWidget* pai;                  ///< Janela sobre a qual os diálogos abrem (não possuída).
    QDialog janela;                ///< Janela não modal com os últimos registros.
    QTableWidget* tabela;          ///< Tabela da janela de registros (filha dela).
    QLabel* semRegistros;          ///< Aviso de lista vazia (filho da janela de registros).
    int totalCalculado;            ///< Total da contagem que será salva.
    std::vector<Pasto> pastos;     ///< Pastos para escolher no salvamento.
    std::optional<int> confirmado; ///< Total confirmado no último formulário de salvamento.
    bool salvamentoCancelado;      ///< O último formulário de salvamento foi cancelado?
    bool filtroCancelado;          ///< O último formulário de filtro foi cancelado?
};

#endif // VIEW_HISTORICO_QT_HPP
