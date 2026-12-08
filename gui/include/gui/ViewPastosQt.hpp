/**
 * @file ViewPastosQt.hpp
 * @brief Declaração da classe ViewPastosQt.
 */
#ifndef VIEW_PASTOS_QT_HPP
#define VIEW_PASTOS_QT_HPP


#include "core/Exportacao.hpp"
#include <string>
#include <vector>
#include <QDialog>
#include <QLabel>
#include <QTableWidget>
#include "gui/IViewPastos.hpp"

/**
 * @brief Tela de pastos em Qt: diálogos modais para as entradas e uma janela de lista.
 *
 * As leituras são diálogos modais (contrato bloqueante da IViewPastos). As listas
 * aparecem numa janela não modal, que fica à vista enquanto o usuário escolhe o
 * pasto a editar ou remover, como a saída do console.
 *
 * A interface não tem "cancelar": cancelar um diálogo devolve um valor que o
 * serviço recusa (texto vazio, id 0 ou dados vazios), e a operação aparece como
 * recusada. Cancelar a busca devolve texto vazio (todos os pastos).
 *
 * Nomes de objeto (para os testes): @c "janelaPastos", @c "tabelaPastos",
 * @c "semPastos", @c "dialogoPasto", @c "nome", @c "localizacao" e @c "capacidade".
 *
 * @see ControladorPastos
 */
class BOVICOUNT_GUI_API ViewPastosQt : public IViewPastos {
public:
    /**
     * @brief Cria a view e a janela de lista, ainda escondida.
     * @param pai Janela sobre a qual os diálogos abrem (a do menu); deve viver mais que a view.
     */
    explicit ViewPastosQt(QWidget* pai);

    /** @brief Cópia proibida: a view é dona da janela de lista. */
    ViewPastosQt(const ViewPastosQt&) = delete;

    /** @brief Atribuição proibida: a view é dona da janela de lista. */
    ViewPastosQt& operator=(const ViewPastosQt&) = delete;

    /** @brief Destrutor. */
    ~ViewPastosQt() override = default;

    /**
     * @brief Pergunta o nome a buscar, num diálogo de texto.
     * @return Texto digitado; vazio (ou cancelado) significa todos os pastos.
     */
    std::string lerBusca() override;

    /**
     * @brief Pede os dados de um pasto novo, num formulário.
     * @return Nome, localização e capacidade informados; dados vazios se cancelado.
     */
    DadosPasto lerNovoPasto() override;

    /**
     * @brief Pergunta qual pasto será editado, entre os listados por último.
     * @return Número do pasto escolhido; 0 se cancelado.
     */
    int lerIdParaEdicao() override;

    /**
     * @brief Pede os novos dados do pasto em edição, num formulário já preenchido com os atuais.
     * @return Nome, localização e capacidade informados; dados vazios se cancelado.
     */
    DadosPasto lerDadosEdicao() override;

    /**
     * @brief Pergunta qual pasto será removido, entre os listados por último.
     * @return Número do pasto escolhido; 0 se cancelado.
     */
    int lerIdParaRemocao() override;

    /**
     * @brief Mostra os pastos na janela de lista.
     * @param pastos Pastos a exibir; se vazia, a janela informa que nada foi encontrado.
     */
    void mostrarPastos(const Colecao<Pasto>& pastos) override;

    /**
     * @brief Mostra um único pasto na janela de lista.
     * @param pasto Pasto a exibir.
     */
    void mostrarPasto(const Pasto& pasto) override;

    /**
     * @brief Informa, numa caixa de mensagem, se a operação foi realizada ou recusada.
     * @param ok @c true se foi realizada, @c false se foi recusada.
     */
    void mostrarResultado(bool ok) override;

private:
    /**
     * @brief Mostra a lista guardada em ultimos na janela de lista.
     * @param titulo Título da janela.
     */
    void atualizarLista(const QString& titulo);

    /**
     * @brief Pergunta um pasto: escolha entre os últimos listados, ou o número se não houver lista.
     * @param titulo Título do diálogo.
     * @return Número do pasto; 0 se cancelado.
     */
    int escolherPasto(const QString& titulo);

    /**
     * @brief Abre o formulário de dados de um pasto.
     * @param titulo  Título do diálogo.
     * @param inicial Valores iniciais dos campos.
     * @return Dados informados; dados vazios se cancelado.
     */
    DadosPasto lerDados(const QString& titulo, const DadosPasto& inicial);

    QWidget* pai;               ///< Janela sobre a qual os diálogos abrem (não possuída).
    QDialog lista;              ///< Janela não modal com a última lista.
    QTableWidget* tabela;       ///< Tabela da janela de lista (filha dela).
    QLabel* semPastos;          ///< Aviso de lista vazia (filho da janela de lista).
    std::vector<Pasto> ultimos; ///< Pastos mostrados por último, para escolher o id.
    int idEscolhido;            ///< Último pasto escolhido em lerIdParaEdicao().
};

#endif // VIEW_PASTOS_QT_HPP
