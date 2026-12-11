/**
 * @file ViewHistoricoConsole.cpp
 * @brief Implementação da classe ViewHistoricoConsole.
 */
#include "gui/ViewHistoricoConsole.hpp"

ViewHistoricoConsole::ViewHistoricoConsole(ConsoleIO& console, IViewPastos& viewPastos)
    : console(console), viewPastos(viewPastos) {}

void ViewHistoricoConsole::mostrarSemContagem() {
    console.saida() << ">> Nenhuma contagem para salvar. Conte uma foto primeiro." << std::endl;
}

void ViewHistoricoConsole::mostrarContagemCalculada(int total) {
    console.saida() << "Contagem calculada: " << total << " animais" << std::endl;
}

void ViewHistoricoConsole::mostrarPastos(const Colecao<Pasto>& pastos) {
    viewPastos.mostrarPastos(pastos);
}

int ViewHistoricoConsole::lerIdPasto() {
    return console.lerInt("Id do pasto contado: ");
}

int ViewHistoricoConsole::lerTotalConfirmado() {
    return console.lerInt("Total confirmado (pode corrigir o calculado): ");
}

bool ViewHistoricoConsole::confirmarSalvamento() {
    return console.lerSimNao("Confirma o salvamento?");
}

void ViewHistoricoConsole::mostrarCancelamento() {
    console.saida() << ">> Cancelado. Nada foi salvo." << std::endl;
}

void ViewHistoricoConsole::mostrarFalhaMarcacao() {
    console.saida() << ">> Nao foi possivel gerar a imagem marcada. Nada foi salvo." << std::endl;
}

void ViewHistoricoConsole::mostrarResultado(bool ok) {
    console.mostrarResultado(ok);
}

void ViewHistoricoConsole::mostrarRegistroSalvo(const Registro& registro) {
    console.saida() << "  Registro " << registro.id() << " salvo: calculado "
                    << registro.automaticTotal() << ", confirmado "
                    << registro.confirmedTotal() << std::endl;
}

FiltroHistorico ViewHistoricoConsole::lerFiltro() {
    const Data inicio = lerData("Data inicial:");
    const Data fim = lerData("Data final:");
    const int idPasto = console.lerInt("Id do pasto (0 = todos): ");
    const int idOperador = console.lerInt("Id do funcionario (0 = todos): ");
    return FiltroHistorico(inicio, fim, idPasto, idOperador);
}

void ViewHistoricoConsole::mostrarRegistros(const Colecao<Registro>& registros) {
    if (registros.size() == 0) {
        console.saida() << "  (nenhuma contagem encontrada ou sem permissao)" << std::endl;
        return;
    }

    for (Iterador<Registro> it = registros.iterator(); it.hasNext(); ) {
        const Registro& r = it.next();
        const DataHora dh = r.dateTime();
        console.saida() << "  [" << r.id() << "] "
                        << doisDigitos(dh.date().day()) << "/"
                        << doisDigitos(dh.date().month()) << "/"
                        << dh.date().year() << " "
                        << doisDigitos(dh.hour()) << ":"
                        << doisDigitos(dh.minute()) << ":"
                        << doisDigitos(dh.second())
                        << " | operador " << r.operatorId()
                        << " | pasto " << r.pastureId()
                        << " | calculado " << r.automaticTotal()
                        << " | confirmado " << r.confirmedTotal()
                        << " | " << r.imagePath() << std::endl;
    }
}

void ViewHistoricoConsole::mostrarErro(double taxa) {
    console.saida() << ">> Erro medio da contagem: " << taxa << "%" << std::endl;
}

void ViewHistoricoConsole::mostrarErroIndisponivel() {
    console.saida() << ">> Nao foi possivel calcular (sem permissao ou sem contagens no periodo)."
                    << std::endl;
}

Data ViewHistoricoConsole::lerData(const std::string& titulo) {
    console.saida() << titulo << std::endl;
    const int dia = console.lerInt("  dia: ");
    const int mes = console.lerInt("  mes: ");
    const int ano = console.lerInt("  ano: ");
    return Data(ano, mes, dia);
}

std::string ViewHistoricoConsole::doisDigitos(int n) {
    if (n < 10) {
        return "0" + std::to_string(n);
    }
    return std::to_string(n);
}