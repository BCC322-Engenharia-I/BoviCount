/**
 * @file ViewMenuConsole.hpp
 * @brief Declaração da classe ViewMenuConsole.
 */
#ifndef VIEW_MENU_CONSOLE_HPP
#define VIEW_MENU_CONSOLE_HPP


#include "core/Exportacao.hpp"
#include "gui/ConsoleIO.hpp"
#include "gui/IViewMenu.hpp"

/**
 * @brief Tela de entrada em modo texto: boas-vindas, login e menu principal.
 *
 * Só pergunta e mostra; as decisões são do controlador.
 *
 * @see ControladorPrincipal
 */
class BOVICOUNT_GUI_API ViewMenuConsole : public IViewMenu {
public:
    /** @brief Construtor padrão proibido: a view precisa do console. */
    ViewMenuConsole() = delete;

    /**
     * @brief Cria a view.
     * @param console Entrada e saída; deve viver mais que a view.
     */
    explicit ViewMenuConsole(ConsoleIO& console);

    /** @brief Cópia proibida: a view está ligada ao console. */
    ViewMenuConsole(const ViewMenuConsole&) = delete;

    /** @brief Atribuição proibida: a view está ligada ao console. */
    ViewMenuConsole& operator=(const ViewMenuConsole&) = delete;

    /** @brief Destrutor. */
    ~ViewMenuConsole() override = default;

    /** @copydoc IViewMenu::mostrarBoasVindas */
    void mostrarBoasVindas() override;

    /** @copydoc IViewMenu::lerLogin */
    Usuario lerLogin() override;

    /** @copydoc IViewMenu::mostrarMenu */
    void mostrarMenu(const Usuario& usuario) override;

    /** @copydoc IViewMenu::lerOpcao */
    int lerOpcao() override;

    /** @copydoc IViewMenu::mostrarOpcaoInvalida */
    void mostrarOpcaoInvalida() override;

    /** @copydoc IViewMenu::mostrarDespedida */
    void mostrarDespedida() override;

private:
    ConsoleIO& console; ///< Entrada e saída (não possuída).
};

#endif // VIEW_MENU_CONSOLE_HPP