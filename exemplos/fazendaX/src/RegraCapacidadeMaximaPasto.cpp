/**
 * @file RegraCapacidadeMaximaPasto.cpp
 * @brief Implementação da classe RegraCapacidadeMaximaPasto.
 */
#include "fazendaX/RegraCapacidadeMaximaPasto.hpp"

bool RegraCapacidadeMaximaPasto::allows(const DadosPasto& dados) const {
    return dados.capacity() <= CAPACIDADE_MAXIMA;
}
