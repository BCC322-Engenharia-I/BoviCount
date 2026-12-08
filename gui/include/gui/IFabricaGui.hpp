/**
 * @file IFabricaGui.hpp
 * @brief Declaração da interface IFabricaGui.
 */
#ifndef IFABRICA_GUI_HPP
#define IFABRICA_GUI_HPP


#include <memory>
#include "contagem_gado/IMotorConfiguravel.hpp"
#include "contagem_gado/IServicoContagem.hpp"
#include "gui/IControladorPrincipal.hpp"
#include "gui/IViewMenu.hpp"
#include "historico/IServicoHistorico.hpp"
#include "pasto/IServicoPastos.hpp"
#include "usuario/Usuario.hpp"

/**
 * @brief Contrato da fábrica da camada de GUI (Abstract Factory).
 *
 * Cada implementação é uma família de views (console, Qt). A fábrica guarda as
 * views e o estado compartilhado entre logins e, a cada login, monta os
 * controladores ligados aos serviços daquele usuário. Trocar a fábrica troca a
 * família de views sem mudar os controladores.
 *
 * Uso típico:
 * @code
 * fabrica.viewMenu().mostrarBoasVindas();
 * IControladorPrincipal::Saida saida = IControladorPrincipal::Saida::TrocarUsuario;
 * while (saida == IControladorPrincipal::Saida::TrocarUsuario) {
 *     const Usuario usuario = fabrica.viewMenu().lerLogin();
 *     // ... cria os serviços da sessão ...
 *     saida = fabrica.criarControladorPrincipal(usuario, pastos, historico, contagem, motor)->executar();
 * }
 * @endcode
 *
 * @see FabricaGuiBase
 */
class IFabricaGui {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IFabricaGui() = default;

    /**
     * @brief Tela de entrada, para as boas-vindas e o login.
     * @return A view de menu da família; vive tanto quanto a fábrica.
     */
    virtual IViewMenu& viewMenu() = 0;

    /**
     * @brief Monta o controlador principal de um usuário logado, com os controladores filhos.
     *
     * Cada chamada devolve um controlador novo. As views e o estado da última
     * contagem são os da fábrica, reaproveitados entre logins.
     *
     * @param usuario          Usuário logado (é copiado).
     * @param servicoPastos    Serviço de pastos da sessão.
     * @param servicoHistorico Serviço de histórico da sessão.
     * @param servicoContagem  Serviço de contagem da sessão.
     * @param motor            Motor simulado, para escolher a quantidade detectada.
     * @return Controlador novo, dono dos controladores filhos. Os serviços, o motor e
     *         a fábrica devem viver mais que ele.
     */
    virtual std::unique_ptr<IControladorPrincipal> criarControladorPrincipal(
        const Usuario& usuario,
        IServicoPastos& servicoPastos,
        IServicoHistorico& servicoHistorico,
        contagem_gado::IServicoContagem& servicoContagem,
        contagem_gado::IMotorConfiguravel& motor) = 0;
};

#endif // IFABRICA_GUI_HPP
