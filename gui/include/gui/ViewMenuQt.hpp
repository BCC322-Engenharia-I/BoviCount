/**
 * @file ViewMenuQt.hpp
 * @brief Declaração da classe ViewMenuQt.
 */
#ifndef VIEW_MENU_QT_HPP
#define VIEW_MENU_QT_HPP


#include "core/Exportacao.hpp"
#include "gui/IViewMenu.hpp"
#include "gui/JanelaMenuQt.hpp"

/**
 * @brief Tela de entrada em Qt: login num diálogo modal e menu numa janela principal.
 *
 * Mantém o contrato bloqueante da IViewMenu: lerLogin() abre um diálogo modal e
 * lerOpcao() mostra a janela do menu e espera um clique. A janela do menu continua
 * aberta enquanto o usuário está logado, e as outras telas abrem os seus diálogos
 * sobre ela (janela()).
 *
 * Nomes de objeto do diálogo de login (para os testes): @c "dialogoLogin",
 * @c "papel", @c "idUsuario" e @c "idFazenda".
 *
 * @see JanelaMenuQt
 * @see ControladorPrincipal
 */
class BOVICOUNT_GUI_API ViewMenuQt : public IViewMenu {
public:
    /** @brief Cria a view e a janela do menu, ainda escondida. */
    ViewMenuQt();

    /** @brief Cópia proibida: a view é dona da janela. */
    ViewMenuQt(const ViewMenuQt&) = delete;

    /** @brief Atribuição proibida: a view é dona da janela. */
    ViewMenuQt& operator=(const ViewMenuQt&) = delete;

    /** @brief Destrutor. */
    ~ViewMenuQt() override = default;

    /** @brief Guarda a mensagem de abertura, exibida no topo do diálogo de login. */
    void mostrarBoasVindas() override;

    /**
     * @brief Esconde o menu e abre o diálogo modal de login.
     *
     * Cancelar ou fechar o diálogo encerra o programa, como o fim da entrada no
     * console, porque a interface exige um usuário.
     *
     * @return Usuário com o papel, o id e a fazenda informados.
     */
    Usuario lerLogin() override;

    /**
     * @brief Mostra o usuário logado no topo da janela do menu.
     * @param usuario Usuário logado.
     */
    void mostrarMenu(const Usuario& usuario) override;

    /**
     * @brief Mostra a janela do menu e espera o clique numa opção.
     * @return Número da opção, como no console; fechar a janela devolve 0 (sair).
     */
    int lerOpcao() override;

    /** @brief Avisa, numa caixa de mensagem, que a opção não existe. */
    void mostrarOpcaoInvalida() override;

    /** @brief Esconde o menu e mostra a mensagem de saída. */
    void mostrarDespedida() override;

    /**
     * @brief Janela principal, para as outras telas abrirem diálogos sobre ela.
     * @return A janela do menu.
     */
    QWidget* janela();

private:
    JanelaMenuQt menu;    ///< Janela principal com as opções.
    bool boasVindas;      ///< mostrarBoasVindas() já foi chamada?
};

#endif // VIEW_MENU_QT_HPP
