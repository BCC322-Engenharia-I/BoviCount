/**
 * @file ControladorSessao.cpp
 * @brief Implementação da classe ControladorSessao.
 */
#include "gui/ControladorSessao.hpp"

ControladorSessao::ControladorSessao(const Usuario& usuario,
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
                                     EstadoContagem& estado)
    : pastos(servicoPastos, viewPastos),
      contagem(servicoContagem, viewContagem, motor, gerador, estado),
      historico(servicoHistorico, servicoPastos, viewHistorico, estado, marcador),
      principal(usuario, viewMenu, pastos, contagem, historico) {}

IControladorPrincipal::Saida ControladorSessao::executar() {
    return principal.executar();
}
