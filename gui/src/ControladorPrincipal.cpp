/**
 * @file ControladorPrincipal.cpp
 * @brief Implementação da classe ControladorPrincipal.
 */
#include "gui/ControladorPrincipal.hpp"

ControladorPrincipal::ControladorPrincipal(const Usuario& usuario,
                                           IViewMenu& view,
                                           IControladorPastos& pastos,
                                           IControladorContagem& contagem,
                                           IControladorHistorico& historico)
    : usuario(usuario),
      view(view),
      pastos(pastos),
      contagem(contagem),
      historico(historico) {}

ControladorPrincipal::Saida ControladorPrincipal::executar() {
    while (true) {
        view.mostrarMenu(usuario);
        switch (view.lerOpcao()) {
            case 1:  return Saida::TrocarUsuario;
            case 2:  pastos.cadastrar(); break;
            case 3:  pastos.consultar(); break;
            case 4:  pastos.editar(); break;
            case 5:  pastos.remover(); break;
            case 6:  contagem.criarImagem(); break;
            case 7:  contagem.contar(); break;
            case 8:  historico.salvar(); break;
            case 9:  historico.consultar(); break;
            case 10: historico.calcularErro(); break;
            case 0:
                view.mostrarDespedida();
                return Saida::Encerrar;
            default:
                view.mostrarOpcaoInvalida();
        }
    }
}