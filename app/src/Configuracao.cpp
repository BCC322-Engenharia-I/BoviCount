/**
 * @file Configuracao.cpp
 * @brief Implementação da classe Configuracao.
 */
#include "app/Configuracao.hpp"
#include <cstdlib>
#include <cstring>

const char* const Configuracao::BANCO_PADRAO = "bovicount.db";

Configuracao::Configuracao() : banco(BANCO_PADRAO), familia("qt"), carregada(false), valida(false) {}

Configuracao::~Configuracao() = default;

Configuracao& Configuracao::instancia() {
    static Configuracao unica;  // criada no primeiro uso; inicialização segura entre threads (C++11)
    return unica;
}

void Configuracao::reiniciar() {
    banco = BANCO_PADRAO;
    familia = "qt";
    carregada = false;
    valida = false;
}

bool Configuracao::carregar(int argc, char* argv[]) {
    if (carregada) {
        return valida;
    }
    carregada = true;

    const char* valor = std::getenv("BOVICOUNT_DB");
    banco = (valor != nullptr && valor[0] != '\0') ? valor : BANCO_PADRAO;

    if (argc == 2 && std::strcmp(argv[1], "--console") == 0) {
        familia = "console";
        valida = true;
    } else {
        familia = "qt";
        valida = (argc == 1);
    }
    return valida;
}

const std::string& Configuracao::caminhoDoBanco() const { return banco; }

const std::string& Configuracao::familiaGui() const { return familia; }
