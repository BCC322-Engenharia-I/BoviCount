/**
 * @file ViewPastosConsole.hpp
 * @brief Declaração da classe ViewPastosConsole.
 */
#ifndef VIEW_PASTOS_CONSOLE_HPP
#define VIEW_PASTOS_CONSOLE_HPP


#include "core/Exportacao.hpp"
#include "gui/ConsoleIO.hpp"
#include "gui/IViewPastos.hpp"

/**
 * @brief Tela de pastos em modo texto.
 *
 * Só pergunta e mostra; as decisões são do controlador.
 *
 * @see ControladorPastos
 */
class BOVICOUNT_GUI_API ViewPastosConsole : public IViewPastos {
public:
    /** @brief Construtor padrão proibido: a view precisa do console. */
    ViewPastosConsole() = delete;

    /**
     * @brief Cria a view.
     * @param console Entrada e saída; deve viver mais que a view.
     */
    explicit ViewPastosConsole(ConsoleIO& console);

    /** @brief Cópia proibida: a view está ligada ao console. */
    ViewPastosConsole(const ViewPastosConsole&) = delete;

    /** @brief Atribuição proibida: a view está ligada ao console. */
    ViewPastosConsole& operator=(const ViewPastosConsole&) = delete;

    /** @brief Destrutor. */
    ~ViewPastosConsole() override = default;

    /** @copydoc IViewPastos::lerBusca */
    std::string lerBusca() override;

    /** @copydoc IViewPastos::lerNovoPasto */
    DadosPasto lerNovoPasto() override;

    /** @copydoc IViewPastos::lerIdParaEdicao */
    int lerIdParaEdicao() override;

    /** @copydoc IViewPastos::lerDadosEdicao */
    DadosPasto lerDadosEdicao() override;

    /** @copydoc IViewPastos::lerIdParaRemocao */
    int lerIdParaRemocao() override;

    /** @copydoc IViewPastos::mostrarPastos */
    void mostrarPastos(const Colecao<Pasto>& pastos) override;

    /** @copydoc IViewPastos::mostrarPasto */
    void mostrarPasto(const Pasto& pasto) override;

    /** @copydoc IViewPastos::mostrarResultado */
    void mostrarResultado(bool ok) override;

private:
    ConsoleIO& console; ///< Entrada e saída (não possuída).
};

#endif // VIEW_PASTOS_CONSOLE_HPP