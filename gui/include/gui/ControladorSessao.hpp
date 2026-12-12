/**
 * @file ControladorSessao.hpp
 * @brief Declaração da classe ControladorSessao.
 */
#ifndef CONTROLADOR_SESSAO_HPP
#define CONTROLADOR_SESSAO_HPP


#include "core/Exportacao.hpp"
#include "contagem_gado/IMotorConfiguravel.hpp"
#include "contagem_gado/IServicoContagem.hpp"
#include "gui/ControladorContagem.hpp"
#include "gui/ControladorHistorico.hpp"
#include "gui/ControladorPastos.hpp"
#include "gui/ControladorPrincipal.hpp"
#include "gui/EstadoContagem.hpp"
#include "gui/IControladorPrincipal.hpp"
#include "gui/IGeradorImagem.hpp"
#include "gui/IMarcadorImagem.hpp"
#include "gui/IViewContagem.hpp"
#include "gui/IViewHistorico.hpp"
#include "gui/IViewMenu.hpp"
#include "gui/IViewPastos.hpp"
#include "historico/IServicoHistorico.hpp"
#include "pasto/IServicoPastos.hpp"
#include "usuario/Usuario.hpp"

/**
 * @brief Controlador principal de uma sessão, dono dos controladores filhos.
 *
 * O ControladorPrincipal recebe os filhos por referência; esta classe guarda os
 * filhos e o principal por valor, para que o objeto devolvido pela fábrica seja
 * dono de tudo o que montou. Os atributos são declarados na ordem de construção:
 * primeiro os filhos, depois o principal que os referencia (e a destruição segue a
 * ordem inversa). executar() apenas repassa ao ControladorPrincipal.
 *
 * @see IFabricaGui::criarControladorPrincipal
 */
class BOVICOUNT_GUI_API ControladorSessao : public IControladorPrincipal {
public:
    /** @brief Construtor padrão proibido: a sessão precisa das dependências. */
    ControladorSessao() = delete;

    /**
     * @brief Monta os controladores da sessão. Todos os objetos devem viver mais que ela.
     * @param usuario          Usuário logado (é copiado).
     * @param viewMenu         Tela do menu.
     * @param viewPastos       Tela de pastos.
     * @param viewContagem     Tela de contagem.
     * @param viewHistorico    Tela de histórico.
     * @param servicoPastos    Serviço de pastos da sessão.
     * @param servicoHistorico Serviço de histórico da sessão.
     * @param servicoContagem  Serviço de contagem da sessão.
     * @param motor            Motor simulado, para escolher a quantidade detectada.
     * @param gerador          Quem grava a imagem de teste.
     * @param marcador         Quem grava a cópia marcada da foto ao salvar no histórico.
     * @param estado           Última contagem, compartilhada entre contagem e histórico.
     */
    ControladorSessao(const Usuario& usuario,
                      IViewMenu& viewMenu,
                      IViewPastos& viewPastos,
                      IViewContagem& viewContagem,
                      IViewHistorico& viewHistorico,
                      IServicoPastos& servicoPastos,
                      IServicoHistorico& servicoHistorico,
                      contagem_gado::IServicoContagem& servicoContagem,
                      contagem_gado::IMotorConfiguravel& motor,
                      IGeradorImagem& gerador,
                      IMarcadorImagem& marcador,
                      EstadoContagem& estado);

    /** @brief Cópia proibida: o principal referencia os filhos deste objeto. */
    ControladorSessao(const ControladorSessao&) = delete;

    /** @brief Atribuição proibida: o principal referencia os filhos deste objeto. */
    ControladorSessao& operator=(const ControladorSessao&) = delete;

    /** @brief Destrutor: destrói o principal e depois os filhos. */
    ~ControladorSessao() override = default;

    /**
     * @brief Atende o menu pelo ControladorPrincipal até o usuário trocar ou sair.
     * @return Motivo do término.
     */
    Saida executar() override;

private:
    friend class TesteFabricaGui; ///< Acesso do teste unitário (test_unit_fabrica_gui.cpp).

    ControladorPastos pastos;       ///< Ações de pastos.
    ControladorContagem contagem;   ///< Ações de contagem.
    ControladorHistorico historico; ///< Ações de histórico.
    ControladorPrincipal principal; ///< Menu; referencia os três filhos acima.
};

#endif // CONTROLADOR_SESSAO_HPP
