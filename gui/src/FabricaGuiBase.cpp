/**
 * @file FabricaGuiBase.cpp
 * @brief Implementação da classe FabricaGuiBase.
 */
#include "gui/FabricaGuiBase.hpp"
#include "gui/ControladorSessao.hpp"

std::unique_ptr<IControladorPrincipal> FabricaGuiBase::criarControladorPrincipal(
    const Usuario& usuario,
    IServicoPastos& servicoPastos,
    IServicoHistorico& servicoHistorico,
    contagem_gado::IServicoContagem& servicoContagem,
    contagem_gado::IMotorConfiguravel& motor) {
    return std::unique_ptr<IControladorPrincipal>(new ControladorSessao(
        usuario, viewMenu(), viewPastos(), viewContagem(), viewHistorico(),
        servicoPastos, servicoHistorico, servicoContagem, motor, gerador, marcador, estado));
}
