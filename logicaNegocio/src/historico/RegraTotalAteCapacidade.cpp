/**
 * @file RegraTotalAteCapacidade.cpp
 * @brief Implementação da classe RegraTotalAteCapacidade.
 */
#include "historico/RegraTotalAteCapacidade.hpp"

RegraTotalAteCapacidade::RegraTotalAteCapacidade() {}

bool RegraTotalAteCapacidade::allows(const DadosSalvamento& dados) const {
    return dados.confirmedTotal() <= dados.capacity();
}
