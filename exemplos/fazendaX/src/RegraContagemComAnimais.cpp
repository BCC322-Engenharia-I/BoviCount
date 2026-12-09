/**
 * @file RegraContagemComAnimais.cpp
 * @brief Implementação da classe RegraContagemComAnimais.
 */
#include "fazendaX/RegraContagemComAnimais.hpp"

bool RegraContagemComAnimais::allows(const Contagem& contagem) const {
    return contagem.total() > 0;
}
