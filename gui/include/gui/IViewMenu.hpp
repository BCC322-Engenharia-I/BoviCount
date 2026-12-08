/**
 * @file IViewMenu.hpp
 * @brief Declaração da interface IViewMenu.
 */
#ifndef IVIEW_MENU_HPP
#define IVIEW_MENU_HPP


#include "usuario/Usuario.hpp"

/**
 * @brief Contrato da tela de entrada: boas-vindas, login e menu principal.
 *
 * Interface pura, sem atributos e sem dependência de toolkit gráfico.
 *
 * @see ControladorPrincipal
 */
class IViewMenu {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IViewMenu() = default;

    /** @brief Exibe a mensagem de abertura do programa. */
    virtual void mostrarBoasVindas() = 0;

    /**
     * @brief Pergunta quem está entrando e confirma o login na tela.
     * @return Usuário com o papel, o id e a fazenda informados.
     */
    virtual Usuario lerLogin() = 0;

    /**
     * @brief Exibe o menu principal.
     * @param usuario Usuário logado.
     */
    virtual void mostrarMenu(const Usuario& usuario) = 0;

    /**
     * @brief Pergunta a opção do menu.
     * @return Número informado.
     */
    virtual int lerOpcao() = 0;

    /** @brief Informa que a opção não existe. */
    virtual void mostrarOpcaoInvalida() = 0;

    /** @brief Exibe a mensagem de saída do programa. */
    virtual void mostrarDespedida() = 0;
};

#endif // IVIEW_MENU_HPP