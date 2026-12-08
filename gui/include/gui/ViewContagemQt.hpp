/**
 * @file ViewContagemQt.hpp
 * @brief Declaração da classe ViewContagemQt.
 */
#ifndef VIEW_CONTAGEM_QT_HPP
#define VIEW_CONTAGEM_QT_HPP


#include "core/Exportacao.hpp"
#include <optional>
#include <string>
#include <QString>
#include <QWidget>
#include "gui/IViewContagem.hpp"

/**
 * @brief Tela de contagem e de imagem de teste em Qt, com formulários modais.
 *
 * Cada caso de uso pede tudo num formulário só:
 *  - contar: lerCaminhoImagem() abre o formulário com a foto (botão que abre um
 *    QFileDialog) e a quantidade de animais; lerQuantidadeAnimais() devolve a
 *    quantidade já informada, sem abrir outro diálogo;
 *  - criar imagem: lerNomeArquivo() abre o formulário com o nome, a largura e a
 *    altura; lerLargura() e lerAltura() devolvem os valores já informados.
 *
 * Se lerQuantidadeAnimais(), lerLargura() ou lerAltura() forem chamados sem o
 * formulário antes, perguntam o valor num QInputDialog. Cancelar o formulário
 * devolve caminho ou nome vazio, que o serviço ou o gerador recusam.
 *
 * Uma análise aceita não abre caixa própria em mostrarResultado(): o
 * mostrarContagem() seguinte já informa que foi realizada, junto com o total.
 *
 * Nomes de objeto (para os testes): @c "dialogoContagem", @c "caminho",
 * @c "quantidade", @c "dialogoImagem", @c "nomeArquivo", @c "largura" e @c "altura".
 *
 * @see ControladorContagem
 */
class BOVICOUNT_GUI_API ViewContagemQt : public IViewContagem {
public:
    /**
     * @brief Cria a view.
     * @param pai Janela sobre a qual os diálogos abrem (a do menu); deve viver mais que a view.
     */
    explicit ViewContagemQt(QWidget* pai);

    /** @brief Cópia proibida: a view está ligada à janela. */
    ViewContagemQt(const ViewContagemQt&) = delete;

    /** @brief Atribuição proibida: a view está ligada à janela. */
    ViewContagemQt& operator=(const ViewContagemQt&) = delete;

    /** @brief Destrutor. */
    ~ViewContagemQt() override = default;

    /**
     * @brief Abre o formulário de contagem (foto e quantidade de animais).
     * @return Caminho da foto; vazio se cancelado.
     */
    std::string lerCaminhoImagem() override;

    /**
     * @brief Quantidade informada no formulário de contagem.
     * @return A quantidade; sem formulário antes, pergunta num diálogo (0 se cancelado).
     */
    int lerQuantidadeAnimais() override;

    /**
     * @brief Avisa, numa caixa de mensagem, que a análise foi recusada.
     * @param ok @c true se foi realizada (nada a mostrar ainda), @c false se foi recusada.
     */
    void mostrarResultado(bool ok) override;

    /**
     * @brief Mostra o resultado da análise ainda não salva, numa caixa de mensagem.
     * @param contagem Resultado da análise.
     */
    void mostrarContagem(const Contagem& contagem) override;

    /**
     * @brief Abre o formulário da imagem de teste (nome, largura e altura).
     * @return Nome do arquivo; vazio se cancelado.
     */
    std::string lerNomeArquivo() override;

    /**
     * @brief Largura informada no formulário da imagem.
     * @return A largura; sem formulário antes, pergunta num diálogo (0 se cancelado).
     */
    int lerLargura() override;

    /**
     * @brief Altura informada no formulário da imagem.
     * @return A altura; sem formulário antes, pergunta num diálogo (0 se cancelado).
     */
    int lerAltura() override;

    /**
     * @brief Informa, numa caixa de mensagem, que a imagem de teste foi criada.
     * @param nome    Nome do arquivo.
     * @param largura Largura em pixels.
     * @param altura  Altura em pixels.
     */
    void mostrarImagemCriada(const std::string& nome, int largura, int altura) override;

    /** @brief Avisa, numa caixa de mensagem, que não foi possível criar o arquivo. */
    void mostrarFalhaCriacao() override;

private:
    friend class TesteViewsQt; ///< Acesso do teste unitário (test_unit_views_qt.cpp).

    /**
     * @brief Devolve um valor já informado num formulário, ou pergunta num diálogo.
     * @param pendente Valor guardado pelo formulário; é consumido.
     * @param titulo   Título do diálogo, se for preciso perguntar.
     * @param rotulo   Pergunta do diálogo.
     * @return O valor; 0 se o diálogo for cancelado.
     */
    int valorOuPergunta(std::optional<int>& pendente, const QString& titulo, const QString& rotulo);

    QWidget* pai;                    ///< Janela sobre a qual os diálogos abrem (não possuída).
    std::optional<int> quantidade;   ///< Quantidade do último formulário de contagem.
    std::optional<int> largura;      ///< Largura do último formulário de imagem.
    std::optional<int> altura;       ///< Altura do último formulário de imagem.
};

#endif // VIEW_CONTAGEM_QT_HPP
