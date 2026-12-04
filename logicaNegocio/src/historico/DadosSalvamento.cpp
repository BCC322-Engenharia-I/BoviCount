/**
 * @file DadosSalvamento.cpp
 * @brief Implementação da classe DadosSalvamento.
 */
#include "historico/DadosSalvamento.hpp"

DadosSalvamento::DadosSalvamento() : totalConfirmado(0), capacidade(0) {}

DadosSalvamento::DadosSalvamento(int totalConfirmado, int capacidade)
    : totalConfirmado(totalConfirmado), capacidade(capacidade) {}

int DadosSalvamento::confirmedTotal() const { return totalConfirmado; }

int DadosSalvamento::capacity() const { return capacidade; }
