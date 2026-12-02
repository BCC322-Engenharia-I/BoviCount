/**
 * @file ControladorPastos.cpp
 * @brief Implementação da classe ControladorPastos.
 */
#include "gui/ControladorPastos.hpp"

ControladorPastos::ControladorPastos(IServicoPastos& servico, IViewPastos& view)
    : servico(servico), view(view) {}

void ControladorPastos::cadastrar() {
    const DadosPasto dados = view.lerNovoPasto();

    Pasto novo;
    const bool ok = servico.create(dados, novo);
    view.mostrarResultado(ok);
    if (ok) {
        view.mostrarPasto(novo);
    }
}

void ControladorPastos::consultar() {
    listar(view.lerBusca());
}

void ControladorPastos::editar() {
    listar("");
    const int id = view.lerIdParaEdicao();
    const DadosPasto dados = view.lerDadosEdicao();
    view.mostrarResultado(servico.update(id, dados));
}

void ControladorPastos::remover() {
    listar("");
    const int id = view.lerIdParaRemocao();
    view.mostrarResultado(servico.remove(id));
}

void ControladorPastos::listar(const std::string& busca) {
    view.mostrarPastos(servico.query(FiltroPasto(busca)));
}