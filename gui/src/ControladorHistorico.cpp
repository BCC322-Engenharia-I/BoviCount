/**
 * @file ControladorHistorico.cpp
 * @brief Implementação da classe ControladorHistorico.
 */
#include "gui/ControladorHistorico.hpp"

ControladorHistorico::ControladorHistorico(IServicoHistorico& servicoHistorico,
                                           IServicoPastos& servicoPastos,
                                           IViewHistorico& view,
                                           const EstadoContagem& estado)
    : servicoHistorico(servicoHistorico),
      servicoPastos(servicoPastos),
      view(view),
      estado(estado) {}

void ControladorHistorico::salvar() {
    if (!estado.existe()) {
        view.mostrarSemContagem();
        return;
    }

    const Contagem contagem = estado.ultima();
    view.mostrarContagemCalculada(contagem.total());
    view.mostrarPastos(servicoPastos.query(FiltroPasto()));
    const int idPasto = view.lerIdPasto();
    const int confirmado = view.lerTotalConfirmado();

    if (!view.confirmarSalvamento()) {
        view.mostrarCancelamento();
        return;
    }

    Registro registro;
    const bool ok = servicoHistorico.save(contagem, idPasto, confirmado, registro);
    view.mostrarResultado(ok);
    if (ok) {
        view.mostrarRegistroSalvo(registro);
    }
}

void ControladorHistorico::consultar() {
    const FiltroHistorico filtro = view.lerFiltro();
    view.mostrarRegistros(servicoHistorico.query(filtro));
}

void ControladorHistorico::calcularErro() {
    const FiltroHistorico filtro = view.lerFiltro();

    double taxa = 0.0;
    if (servicoHistorico.errorRate(filtro, taxa)) {
        view.mostrarErro(taxa);
    } else {
        view.mostrarErroIndisponivel();
    }
}