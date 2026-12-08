/**
 * @file ControladorPrincipal.hpp
 * @brief Declaração da classe ControladorPrincipal.
 */
#ifndef CONTROLADOR_PRINCIPAL_HPP
#define CONTROLADOR_PRINCIPAL_HPP


#include "core/Exportacao.hpp"
#include "gui/IControladorContagem.hpp"
#include "gui/IControladorHistorico.hpp"
#include "gui/IControladorPastos.hpp"
#include "gui/IViewMenu.hpp"
#include "usuario/Usuario.hpp"

/**
 * @brief Conduz o menu principal de um usuário logado e encaminha cada opção.
 *
 * Vale para uma sessão: quando o usuário pede para trocar, executar() retorna e
 * quem montou os objetos cria outros para o novo usuário.
 *
 * @see IViewMenu
 */
class BOVICOUNT_GUI_API ControladorPrincipal {
public:
    /** @brief Por que o menu terminou. */
    enum class Saida {
        TrocarUsuario, ///< O usuário pediu um novo login.
        Encerrar       ///< O usuário pediu para sair do programa.
    };

    /** @brief Construtor padrão proibido: o controlador precisa das dependências. */
    ControladorPrincipal() = delete;

    /**
     * @brief Cria o controlador. A view e os controladores devem viver mais que ele.
     * @param usuario   Usuário logado (é copiado).
     * @param view      Tela do menu.
     * @param pastos    Ações de pastos.
     * @param contagem  Ações de contagem.
     * @param historico Ações de histórico.
     */
    ControladorPrincipal(const Usuario& usuario,
                         IViewMenu& view,
                         IControladorPastos& pastos,
                         IControladorContagem& contagem,
                         IControladorHistorico& historico);

    /** @brief Cópia proibida: o controlador está ligado às dependências injetadas. */
    ControladorPrincipal(const ControladorPrincipal&) = delete;

    /** @brief Atribuição proibida: o controlador está ligado às dependências injetadas. */
    ControladorPrincipal& operator=(const ControladorPrincipal&) = delete;

    /** @brief Destrutor. */
    ~ControladorPrincipal() = default;

    /**
     * @brief Mostra o menu e atende as opções até o usuário trocar ou sair.
     * @return Motivo do término.
     */
    Saida executar();

private:
    friend class TesteControladorPrincipal; ///< Acesso do teste unitário (test_unit_controlador_principal.cpp).

    Usuario usuario;                  ///< Usuário logado.
    IViewMenu& view;                  ///< View injetada.
    IControladorPastos& pastos;       ///< Ações de pastos.
    IControladorContagem& contagem;   ///< Ações de contagem.
    IControladorHistorico& historico; ///< Ações de histórico.
};

#endif // CONTROLADOR_PRINCIPAL_HPP