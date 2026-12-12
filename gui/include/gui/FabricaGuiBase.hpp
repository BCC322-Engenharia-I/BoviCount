/**
 * @file FabricaGuiBase.hpp
 * @brief Declaração da classe FabricaGuiBase.
 */
#ifndef FABRICA_GUI_BASE_HPP
#define FABRICA_GUI_BASE_HPP


#include "core/Exportacao.hpp"
#include <memory>
#include "gui/EstadoContagem.hpp"
#include "gui/GeradorImagemPng.hpp"
#include "gui/IFabricaGui.hpp"
#include "gui/IViewContagem.hpp"
#include "gui/IViewHistorico.hpp"
#include "gui/IViewPastos.hpp"
#include "gui/MarcadorImagemQt.hpp"

/**
 * @brief Parte comum das fábricas de GUI: estado, gerador e montagem dos controladores.
 *
 * Template Method: criarControladorPrincipal() monta uma ControladorSessao com as
 * views que cada família (console, Qt) fornece pelos acessores virtuais. Assim a
 * ligação entre views, serviços e controladores fica escrita uma vez só.
 *
 * O EstadoContagem, o GeradorImagemPng e o MarcadorImagemQt vivem tanto quanto a fábrica: a última
 * contagem continua disponível depois de uma troca de usuário.
 *
 * @see ControladorSessao
 */
class BOVICOUNT_GUI_API FabricaGuiBase : public IFabricaGui {
public:
    /** @brief Cópia proibida: a fábrica é dona das views e do estado. */
    FabricaGuiBase(const FabricaGuiBase&) = delete;

    /** @brief Atribuição proibida: a fábrica é dona das views e do estado. */
    FabricaGuiBase& operator=(const FabricaGuiBase&) = delete;

    /** @brief Destrutor virtual. */
    ~FabricaGuiBase() override = default;

    /**
     * @brief Monta uma ControladorSessao com as views da família.
     * @param usuario          Usuário logado (é copiado).
     * @param servicoPastos    Serviço de pastos da sessão.
     * @param servicoHistorico Serviço de histórico da sessão.
     * @param servicoContagem  Serviço de contagem da sessão.
     * @param motor            Motor simulado, para escolher a quantidade detectada.
     * @return Controlador novo, dono dos controladores filhos.
     */
    std::unique_ptr<IControladorPrincipal> criarControladorPrincipal(
        const Usuario& usuario,
        IServicoPastos& servicoPastos,
        IServicoHistorico& servicoHistorico,
        contagem_gado::IServicoContagem& servicoContagem,
        contagem_gado::IMotorConfiguravel& motor) override;

protected:
    /** @brief Cria a parte comum, sem contagem guardada. */
    FabricaGuiBase() = default;

    /**
     * @brief Tela de pastos da família.
     * @return A view; vive tanto quanto a fábrica.
     */
    virtual IViewPastos& viewPastos() = 0;

    /**
     * @brief Tela de contagem da família.
     * @return A view; vive tanto quanto a fábrica.
     */
    virtual IViewContagem& viewContagem() = 0;

    /**
     * @brief Tela de histórico da família.
     * @return A view; vive tanto quanto a fábrica.
     */
    virtual IViewHistorico& viewHistorico() = 0;

private:
    friend class TesteFabricaGui; ///< Acesso do teste unitário (test_unit_fabrica_gui.cpp).

    EstadoContagem estado;    ///< Última contagem, compartilhada entre logins.
    GeradorImagemPng gerador; ///< Grava as imagens de teste.
    MarcadorImagemQt marcador; ///< Grava a cópia marcada da foto ao salvar no histórico.
};

#endif // FABRICA_GUI_BASE_HPP
