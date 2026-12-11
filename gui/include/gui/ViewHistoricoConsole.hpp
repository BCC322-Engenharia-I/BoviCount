/**
 * @file ViewHistoricoConsole.hpp
 * @brief Declaração da classe ViewHistoricoConsole.
 */
#ifndef VIEW_HISTORICO_CONSOLE_HPP
#define VIEW_HISTORICO_CONSOLE_HPP


#include "core/Exportacao.hpp"
#include <string>
#include "gui/ConsoleIO.hpp"
#include "gui/IViewHistorico.hpp"
#include "gui/IViewPastos.hpp"

/**
 * @brief Tela de histórico em modo texto.
 *
 * Só pergunta e mostra; as decisões são do controlador. A lista de pastos é
 * exibida pela tela de pastos, para o formato existir em um só lugar.
 *
 * @see ControladorHistorico
 */
class BOVICOUNT_GUI_API ViewHistoricoConsole : public IViewHistorico {
public:
    /** @brief Construtor padrão proibido: a view precisa das dependências. */
    ViewHistoricoConsole() = delete;

    /**
     * @brief Cria a view. Os dois objetos devem viver mais que ela.
     * @param console    Entrada e saída.
     * @param viewPastos Tela usada para listar os pastos.
     */
    ViewHistoricoConsole(ConsoleIO& console, IViewPastos& viewPastos);

    /** @brief Cópia proibida: a view está ligada às dependências. */
    ViewHistoricoConsole(const ViewHistoricoConsole&) = delete;

    /** @brief Atribuição proibida: a view está ligada às dependências. */
    ViewHistoricoConsole& operator=(const ViewHistoricoConsole&) = delete;

    /** @brief Destrutor. */
    ~ViewHistoricoConsole() override = default;

    /** @copydoc IViewHistorico::mostrarSemContagem */
    void mostrarSemContagem() override;

    /** @copydoc IViewHistorico::mostrarContagemCalculada */
    void mostrarContagemCalculada(int total) override;

    /** @copydoc IViewHistorico::mostrarPastos */
    void mostrarPastos(const Colecao<Pasto>& pastos) override;

    /** @copydoc IViewHistorico::lerIdPasto */
    int lerIdPasto() override;

    /** @copydoc IViewHistorico::lerTotalConfirmado */
    int lerTotalConfirmado() override;

    /** @copydoc IViewHistorico::confirmarSalvamento */
    bool confirmarSalvamento() override;

    /** @copydoc IViewHistorico::mostrarCancelamento */
    void mostrarCancelamento() override;

    /** @copydoc IViewHistorico::mostrarFalhaMarcacao */
    void mostrarFalhaMarcacao() override;

    /** @copydoc IViewHistorico::mostrarResultado */
    void mostrarResultado(bool ok) override;

    /** @copydoc IViewHistorico::mostrarRegistroSalvo */
    void mostrarRegistroSalvo(const Registro& registro) override;

    /** @copydoc IViewHistorico::lerFiltro */
    FiltroHistorico lerFiltro() override;

    /** @copydoc IViewHistorico::mostrarRegistros */
    void mostrarRegistros(const Colecao<Registro>& registros) override;

    /** @copydoc IViewHistorico::mostrarErro */
    void mostrarErro(double taxa) override;

    /** @copydoc IViewHistorico::mostrarErroIndisponivel */
    void mostrarErroIndisponivel() override;

private:
    /**
     * @brief Pergunta dia, mês e ano.
     * @param titulo Texto exibido antes das perguntas.
     * @return Data informada, sem validação.
     */
    Data lerData(const std::string& titulo);

    /**
     * @brief Escreve um número com pelo menos 2 dígitos (4 vira "04").
     * @param n Número a formatar.
     * @return Texto formatado.
     */
    static std::string doisDigitos(int n);

    ConsoleIO& console;      ///< Entrada e saída (não possuída).
    IViewPastos& viewPastos; ///< Tela de pastos (não possuída).
};

#endif // VIEW_HISTORICO_CONSOLE_HPP