/**
 * @file ViewPastosConsole.cpp
 * @brief Implementação da classe ViewPastosConsole.
 */
#include "gui/ViewPastosConsole.hpp"

ViewPastosConsole::ViewPastosConsole(ConsoleIO& console) : console(console) {}

std::string ViewPastosConsole::lerBusca() {
    return console.lerTexto("Buscar pelo nome (vazio = todos): ");
}

DadosPasto ViewPastosConsole::lerNovoPasto() {
    const std::string nome = console.lerTexto("Nome: ");
    const std::string local = console.lerTexto("Localizacao: ");
    const int capacidade = console.lerInt("Capacidade maxima: ");
    return DadosPasto(nome, local, capacidade);
}

int ViewPastosConsole::lerIdParaEdicao() {
    return console.lerInt("Id do pasto a editar: ");
}

DadosPasto ViewPastosConsole::lerDadosEdicao() {
    const std::string nome = console.lerTexto("Novo nome: ");
    const std::string local = console.lerTexto("Nova localizacao: ");
    const int capacidade = console.lerInt("Nova capacidade: ");
    return DadosPasto(nome, local, capacidade);
}

int ViewPastosConsole::lerIdParaRemocao() {
    return console.lerInt("Id do pasto a remover: ");
}

void ViewPastosConsole::mostrarPastos(const Colecao<Pasto>& pastos) {
    if (pastos.size() == 0) {
        console.saida() << "  (nenhum pasto encontrado)" << std::endl;
        return;
    }
    for (Iterador<Pasto> it = pastos.iterator(); it.hasNext(); ) {
        mostrarPasto(it.next());
    }
}

void ViewPastosConsole::mostrarPasto(const Pasto& pasto) {
    console.saida() << "  [" << pasto.id() << "] " << pasto.name()
                    << " | " << pasto.location()
                    << " | capacidade " << pasto.capacity() << std::endl;
}

void ViewPastosConsole::mostrarResultado(bool ok) {
    console.mostrarResultado(ok);
}