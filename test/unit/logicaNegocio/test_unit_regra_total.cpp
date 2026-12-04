/**
 * @file test_unit_regra_total.cpp
 * @brief Teste unitário da RegraTotalAteCapacidade e do DadosSalvamento.
 *
 * Usa apenas a regra e o tipo de dados que ela avalia: nenhum serviço ou repositório
 * participa. Confere em tempo de compilação, com @c static_assert, que a regra é uma
 * Regra<DadosSalvamento> e que não é abstrata.
 * Compile com `make compile-test-unit-regra-total` e execute com `make run-test-unit-regra-total`.
 */
#include <cassert>
#include <iostream>
#include <type_traits>
#include "core/Regra.hpp"
#include "historico/DadosSalvamento.hpp"
#include "historico/RegraTotalAteCapacidade.hpp"

static_assert(std::is_base_of<Regra<DadosSalvamento>, RegraTotalAteCapacidade>::value,
              "RegraTotalAteCapacidade deve ser uma Regra<DadosSalvamento>");
static_assert(!std::is_abstract<RegraTotalAteCapacidade>::value,
              "RegraTotalAteCapacidade deve ser concreta");

// ---------- DadosSalvamento ----------

/**
 * @brief DADO um DadosSalvamento padrão, QUANDO se consultam os valores,
 *        ENTÃO o total confirmado e a capacidade são 0.
 */
static void testeDadosPadrao() {
    DadosSalvamento d;
    assert(d.confirmedTotal() == 0);
    assert(d.capacity() == 0);
}

/**
 * @brief DADO um DadosSalvamento com total 185 e capacidade 200, QUANDO se consultam os valores,
 *        ENTÃO os getters devolvem o que foi informado.
 */
static void testeDadosComValores() {
    DadosSalvamento d(185, 200);
    assert(d.confirmedTotal() == 185);
    assert(d.capacity() == 200);
}

/**
 * @brief DADO um DadosSalvamento, QUANDO ele é copiado e atribuído,
 *        ENTÃO a cópia e o destino têm os mesmos valores.
 */
static void testeDadosCopiaEAtribuicao() {
    DadosSalvamento original(185, 200);
    DadosSalvamento copia(original);
    assert(copia.confirmedTotal() == 185 && copia.capacity() == 200);

    DadosSalvamento destino;
    destino = original;
    assert(destino.confirmedTotal() == 185 && destino.capacity() == 200);
}

// ---------- RegraTotalAteCapacidade ----------

/**
 * @brief DADA a regra, QUANDO o total confirmado é menor que a capacidade (185 de 200),
 *        ENTÃO a regra aceita.
 */
static void testeAceitaAbaixoDaCapacidade() {
    RegraTotalAteCapacidade regra;
    assert(regra.allows(DadosSalvamento(185, 200)));
    assert(regra.allows(DadosSalvamento(1, 200)));
}

/**
 * @brief DADA a regra, QUANDO o total confirmado é igual à capacidade (200 de 200),
 *        ENTÃO a regra aceita: só o total maior que a capacidade é recusado.
 */
static void testeAceitaIgualACapacidade() {
    RegraTotalAteCapacidade regra;
    assert(regra.allows(DadosSalvamento(200, 200)));
}

/**
 * @brief DADA a regra, QUANDO o total confirmado passa da capacidade (201 de 200),
 *        ENTÃO a regra recusa.
 */
static void testeRecusaAcimaDaCapacidade() {
    RegraTotalAteCapacidade regra;
    assert(!regra.allows(DadosSalvamento(201, 200)));
    assert(!regra.allows(DadosSalvamento(1000, 200)));
}

/**
 * @brief DADA a regra, QUANDO o total confirmado é 0 (foto sem animais),
 *        ENTÃO a regra aceita, mesmo num pasto de capacidade pequena.
 */
static void testeAceitaTotalZero() {
    RegraTotalAteCapacidade regra;
    assert(regra.allows(DadosSalvamento(0, 200)));
    assert(regra.allows(DadosSalvamento(0, 1)));
}

/**
 * @brief DADA a regra usada pela interface Regra, por referência e por ponteiro,
 *        QUANDO ela avalia os dados, ENTÃO decide como a regra concreta.
 */
static void testeFuncionaPorPolimorfismo() {
    RegraTotalAteCapacidade concreta;
    const Regra<DadosSalvamento>& interface = concreta;
    const Regra<DadosSalvamento>* ponteiro = &concreta;
    assert(interface.allows(DadosSalvamento(200, 200)) && !interface.allows(DadosSalvamento(201, 200)));
    assert(ponteiro->allows(DadosSalvamento(10, 200)) && !ponteiro->allows(DadosSalvamento(300, 200)));
}

/**
 * @brief DADA uma regra copiada e outra atribuída, QUANDO elas avaliam os mesmos dados,
 *        ENTÃO decidem igual à original (a regra não guarda estado).
 */
static void testeCopiaEAtribuicao() {
    RegraTotalAteCapacidade original;
    RegraTotalAteCapacidade copia(original);
    RegraTotalAteCapacidade destino;
    destino = original;
    assert(copia.allows(DadosSalvamento(200, 200)) && !copia.allows(DadosSalvamento(201, 200)));
    assert(destino.allows(DadosSalvamento(200, 200)) && !destino.allows(DadosSalvamento(201, 200)));
}

/**
 * @brief Executa o teste unitário da RegraTotalAteCapacidade e do DadosSalvamento.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: REGRA TOTAL ATE CAPACIDADE =====" << std::endl;
    testeDadosPadrao();
    testeDadosComValores();
    testeDadosCopiaEAtribuicao();
    testeAceitaAbaixoDaCapacidade();
    testeAceitaIgualACapacidade();
    testeRecusaAcimaDaCapacidade();
    testeAceitaTotalZero();
    testeFuncionaPorPolimorfismo();
    testeCopiaEAtribuicao();
    std::cout << "  test_unit_regra_total: OK" << std::endl;
    std::cout << "======================================================" << std::endl;
    return 0;
}
