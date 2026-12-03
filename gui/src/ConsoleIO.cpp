/**
 * @file ConsoleIO.cpp
 * @brief Implementação da classe ConsoleIO.
 */
#include "gui/ConsoleIO.hpp"
#include <cstdlib>

ConsoleIO::ConsoleIO(std::istream& entrada, std::ostream& saida)
    : fluxoEntrada(entrada), fluxoSaida(saida) {}

std::string ConsoleIO::lerTexto(const std::string& pergunta) {
    std::string linha;
    fluxoSaida << pergunta;
    if (!std::getline(fluxoEntrada, linha)) {
        fluxoSaida << "\nEntrada encerrada." << std::endl;
        std::exit(0);
    }
    return linha;
}

int ConsoleIO::lerInt(const std::string& pergunta) {
    const std::string linha = lerTexto(pergunta);
    return std::atoi(linha.c_str());  // texto invalido vira 0
}

bool ConsoleIO::lerSimNao(const std::string& pergunta) {
    const std::string r = lerTexto(pergunta + " (s/n): ");
    return r == "s" || r == "S";
}

void ConsoleIO::mostrarResultado(bool ok) {
    if (ok) {
        fluxoSaida << ">> OK: operacao realizada." << std::endl;
    } else {
        fluxoSaida << ">> RECUSADO: sem permissao, dados invalidos ou item inexistente." << std::endl;
    }
}

std::ostream& ConsoleIO::saida() { return fluxoSaida; }