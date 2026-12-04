/**
 * @file RegraTotalAteCapacidade.cpp
 * @brief Implementação da classe RegraTotalAteCapacidade.
 */
#include "historico/RegraTotalAteCapacidade.hpp"

/** @copydoc RegraTotalAteCapacidade::RegraTotalAteCapacidade() */
RegraTotalAteCapacidade::RegraTotalAteCapacidade() {}

/** @copydoc RegraTotalAteCapacidade::allows() */
bool RegraTotalAteCapacidade::allows(const DadosSalvamento& dados) const {
    return dados.confirmedTotal() <= dados.capacity();
}
