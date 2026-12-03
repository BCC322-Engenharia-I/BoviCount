/**
 * @file test_unit_data.cpp
 * @brief Teste unitário da classe Data.
 *
 * Usa apenas Data. A classe TesteData é @c friend de Data e confere o estado interno
 * diretamente.
 * Compile com `make compile-test-unit-data` e execute com `make run-test-unit-data`.
 */
#include <cassert>
#include <iostream>
#include "core/Data.hpp"

/** @brief Acesso aos membros privados de Data (declarada @c friend em Data). */
class TesteData {
public:
    /** @brief Uma Data padrão é 0/0/0 (nenhuma data informada). */
    static void construtorPadrao() {
        Data data;
        assert(data.ano == 0 && data.mes == 0 && data.dia == 0);
    }

    /** @brief O construtor guarda ano, mês e dia, e year(), month() e day() devolvem esses valores. */
    static void construtorEGetters() {
        Data data(2026, 11, 26);
        assert(data.ano == 2026 && data.mes == 11 && data.dia == 26);
        assert(data.year() == 2026 && data.month() == 11 && data.day() == 26);
    }

    /** @brief A igualdade compara ano, mês e dia: mudar qualquer um dos três torna as datas diferentes. */
    static void igualdade() {
        Data base(2026, 11, 26);
        assert(base == Data(2026, 11, 26));
        assert(!(base == Data(2025, 11, 26)));
        assert(!(base == Data(2026, 10, 26)));
        assert(!(base == Data(2026, 11, 25)));
    }

    /**
     * @brief A ordem compara primeiro o ano, depois o mês e depois o dia, e uma data nunca é menor
     *        que ela mesma.
     */
    static void ordem() {
        Data base(2026, 11, 26);
        assert(Data(2025, 12, 31) < Data(2026, 1, 1));
        assert(Data(2026, 1, 31) < Data(2026, 2, 1));
        assert(Data(2026, 11, 25) < base);
        assert(!(base < Data(2025, 12, 31)));
        assert(!(base < Data(2026, 1, 31)));
        assert(!(base < Data(2026, 11, 25)));
        assert(!(base < Data(2026, 11, 26)));
    }

    /** @brief A cópia e a atribuição têm os mesmos valores e são independentes do original. */
    static void copiaEAtribuicao() {
        Data original(2025, 5, 10);
        Data copia(original);
        Data atribuida;
        atribuida = original;
        assert(copia.ano == 2025 && copia.mes == 5 && copia.dia == 10);
        assert(atribuida.ano == 2025 && atribuida.mes == 5 && atribuida.dia == 10);
        original = Data(2000, 1, 1);
        assert(copia.ano == 2025 && atribuida.ano == 2025);
    }
};

/**
 * @brief Executa o teste unitário de Data.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: DATA =====" << std::endl;
    TesteData::construtorPadrao();
    TesteData::construtorEGetters();
    TesteData::igualdade();
    TesteData::ordem();
    TesteData::copiaEAtribuicao();
    std::cout << "  test_unit_data: OK" << std::endl;
    std::cout << "================================" << std::endl;
    return 0;
}
