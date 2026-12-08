/**
 * @file FabricaGuiConsole.hpp
 * @brief Declaração da classe FabricaGuiConsole.
 */
#ifndef FABRICA_GUI_CONSOLE_HPP
#define FABRICA_GUI_CONSOLE_HPP


#include "core/Exportacao.hpp"
#include <iostream>
#include "gui/ConsoleIO.hpp"
#include "gui/FabricaGuiBase.hpp"
#include "gui/ViewContagemConsole.hpp"
#include "gui/ViewHistoricoConsole.hpp"
#include "gui/ViewMenuConsole.hpp"
#include "gui/ViewPastosConsole.hpp"

/**
 * @brief Fábrica da família de views em modo texto (console).
 *
 * Guarda o ConsoleIO e as quatro views de console, criadas uma vez e
 * reaproveitadas em todos os logins. A saída é a mesma das views de console
 * usadas diretamente.
 *
 * @see FabricaGuiBase
 * @see bovicount_gui_criar_fabrica
 */
class BOVICOUNT_GUI_API FabricaGuiConsole : public FabricaGuiBase {
public:
    /**
     * @brief Cria a fábrica e as views sobre dois fluxos.
     * @param entrada De onde ler; deve viver mais que a fábrica (padrão: teclado).
     * @param saida   Onde escrever; deve viver mais que a fábrica (padrão: tela).
     */
    explicit FabricaGuiConsole(std::istream& entrada = std::cin, std::ostream& saida = std::cout);

    /** @brief Cópia proibida: a fábrica é dona das views. */
    FabricaGuiConsole(const FabricaGuiConsole&) = delete;

    /** @brief Atribuição proibida: a fábrica é dona das views. */
    FabricaGuiConsole& operator=(const FabricaGuiConsole&) = delete;

    /** @brief Destrutor. */
    ~FabricaGuiConsole() override = default;

    /**
     * @brief Tela de entrada em modo texto.
     * @return A ViewMenuConsole da fábrica.
     */
    IViewMenu& viewMenu() override;

protected:
    /**
     * @brief Tela de pastos em modo texto.
     * @return A ViewPastosConsole da fábrica.
     */
    IViewPastos& viewPastos() override;

    /**
     * @brief Tela de contagem em modo texto.
     * @return A ViewContagemConsole da fábrica.
     */
    IViewContagem& viewContagem() override;

    /**
     * @brief Tela de histórico em modo texto.
     * @return A ViewHistoricoConsole da fábrica.
     */
    IViewHistorico& viewHistorico() override;

private:
    friend class TesteFabricaGui; ///< Acesso do teste unitário (test_unit_fabrica_gui.cpp).

    // A ordem importa: as views usam o console, e a de histórico usa a de pastos.
    ConsoleIO console;                  ///< Entrada e saída compartilhada pelas views.
    ViewMenuConsole menu;               ///< Boas-vindas, login e menu.
    ViewPastosConsole pastos;           ///< Tela de pastos.
    ViewContagemConsole contagem;       ///< Tela de contagem.
    ViewHistoricoConsole historico;     ///< Tela de histórico (lista os pastos pela de pastos).
};

#endif // FABRICA_GUI_CONSOLE_HPP
