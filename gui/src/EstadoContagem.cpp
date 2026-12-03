/**
 * @file EstadoContagem.cpp
 * @brief Implementação da classe EstadoContagem.
 */
#include "gui/EstadoContagem.hpp"

EstadoContagem::EstadoContagem() : contagem(), preenchido(false) {}

void EstadoContagem::guardar(const Contagem& nova) {
    contagem = nova;
    preenchido = true;
}

bool EstadoContagem::existe() const { return preenchido; }

Contagem EstadoContagem::ultima() const { return contagem; }