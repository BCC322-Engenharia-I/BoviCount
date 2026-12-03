/**
 * @file ViewMenuConsole.cpp
 * @brief Implementação da classe ViewMenuConsole.
 */
#include "gui/ViewMenuConsole.hpp"
#include <string>

ViewMenuConsole::ViewMenuConsole(ConsoleIO& console) : console(console) {}

void ViewMenuConsole::mostrarBoasVindas() {
    console.saida() << "Bem-vindo ao BoviCount (execucao interativa)" << std::endl;
}

Usuario ViewMenuConsole::lerLogin() {
    console.saida() << "\n=== LOGIN ===" << std::endl;
    console.saida() << "1 - Gestor" << std::endl;
    console.saida() << "2 - Funcionario" << std::endl;
    console.saida() << "3 - Administrador" << std::endl;

    int opcao = 0;
    while (opcao < 1 || opcao > 3) {
        opcao = console.lerInt("Escolha o papel: ");
    }

    std::string papel;
    if (opcao == 1) papel = "Gestor";
    if (opcao == 2) papel = "Funcionário";
    if (opcao == 3) papel = "Administrador";

    const int id = console.lerInt("Id do usuario: ");
    const int fazenda = console.lerInt("Id da fazenda: ");

    console.saida() << ">> Logado como " << papel << " (id " << id
                    << ", fazenda " << fazenda << ")" << std::endl;
    return Usuario(id, papel, fazenda);
}

void ViewMenuConsole::mostrarMenu(const Usuario& usuario) {
    console.saida() << "\n===== BOVICOUNT =====" << std::endl;
    console.saida() << "Usuario: " << usuario.role() << " (id " << usuario.id()
                    << ", fazenda " << usuario.propertyId() << ")" << std::endl;
    console.saida() << " 1 - Trocar de usuario" << std::endl;
    console.saida() << " 2 - Cadastrar pasto" << std::endl;
    console.saida() << " 3 - Consultar pastos" << std::endl;
    console.saida() << " 4 - Editar pasto" << std::endl;
    console.saida() << " 5 - Remover pasto" << std::endl;
    console.saida() << " 6 - Criar imagem de teste" << std::endl;
    console.saida() << " 7 - Contar gado por foto" << std::endl;
    console.saida() << " 8 - Salvar ultima contagem" << std::endl;
    console.saida() << " 9 - Consultar historico" << std::endl;
    console.saida() << "10 - Erro da contagem" << std::endl;
    console.saida() << " 0 - Sair" << std::endl;
}

int ViewMenuConsole::lerOpcao() {
    const int opcao = console.lerInt("Opcao: ");
    console.saida() << std::endl;
    return opcao;
}

void ViewMenuConsole::mostrarOpcaoInvalida() {
    console.saida() << "Opcao invalida." << std::endl;
}

void ViewMenuConsole::mostrarDespedida() {
    console.saida() << "Ate logo!" << std::endl;
}