/**
 * @file DadosSalvamento.cpp
 * @brief Implementação da classe DadosSalvamento.
 */
#include "historico/DadosSalvamento.hpp"

/** @copydoc DadosSalvamento::DadosSalvamento() */
DadosSalvamento::DadosSalvamento() : totalConfirmado(0), capacidade(0) {}

/** @copydoc DadosSalvamento::DadosSalvamento(int, int) */
DadosSalvamento::DadosSalvamento(int totalConfirmado, int capacidade)
    : totalConfirmado(totalConfirmado), capacidade(capacidade) {}

/** @copydoc DadosSalvamento::confirmedTotal() const */
int DadosSalvamento::confirmedTotal() const { return totalConfirmado; }

/** @copydoc DadosSalvamento::capacity() const */
int DadosSalvamento::capacity() const { return capacidade; }
