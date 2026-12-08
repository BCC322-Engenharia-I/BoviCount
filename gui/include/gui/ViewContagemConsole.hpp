/**
 * @file ViewContagemConsole.hpp
 * @brief Declaração da classe ViewContagemConsole.
 */
#ifndef VIEW_CONTAGEM_CONSOLE_HPP
#define VIEW_CONTAGEM_CONSOLE_HPP


#include "core/Exportacao.hpp"
#include "gui/ConsoleIO.hpp"
#include "gui/IViewContagem.hpp"

/**
 * @brief Tela de contagem e de imagem de teste em modo texto.
 *
 * Só pergunta e mostra; as decisões são do controlador.
 *
 * @see ControladorContagem
 */
class BOVICOUNT_GUI_API ViewContagemConsole : public IViewContagem {
public:
    /** @brief Construtor padrão proibido: a view precisa do console. */
    ViewContagemConsole() = delete;

    /**
     * @brief Cria a view.
     * @param console Entrada e saída; deve viver mais que a view.
     */
    explicit ViewContagemConsole(ConsoleIO& console);

    /** @brief Cópia proibida: a view está ligada ao console. */
    ViewContagemConsole(const ViewContagemConsole&) = delete;

    /** @brief Atribuição proibida: a view está ligada ao console. */
    ViewContagemConsole& operator=(const ViewContagemConsole&) = delete;

    /** @brief Destrutor. */
    ~ViewContagemConsole() override = default;

    /** @copydoc IViewContagem::lerCaminhoImagem */
    std::string lerCaminhoImagem() override;

    /** @copydoc IViewContagem::lerQuantidadeAnimais */
    int lerQuantidadeAnimais() override;

    /** @copydoc IViewContagem::mostrarResultado */
    void mostrarResultado(bool ok) override;

    /** @copydoc IViewContagem::mostrarContagem */
    void mostrarContagem(const Contagem& contagem) override;

    /** @copydoc IViewContagem::lerNomeArquivo */
    std::string lerNomeArquivo() override;

    /** @copydoc IViewContagem::lerLargura */
    int lerLargura() override;

    /** @copydoc IViewContagem::lerAltura */
    int lerAltura() override;

    /** @copydoc IViewContagem::mostrarImagemCriada */
    void mostrarImagemCriada(const std::string& nome, int largura, int altura) override;

    /** @copydoc IViewContagem::mostrarFalhaCriacao */
    void mostrarFalhaCriacao() override;

private:
    ConsoleIO& console; ///< Entrada e saída (não possuída).
};

#endif // VIEW_CONTAGEM_CONSOLE_HPP
