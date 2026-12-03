/**
 * @file test_unit_datahora.cpp
 * @brief Teste unitário da classe DataHora.
 *
 * Usa DataHora e Data (que ela contém). A classe TesteDataHora é @c friend de DataHora e
 * confere o estado interno diretamente. O teste de agora() compara o resultado com o relógio
 * local do computador.
 * Compile com `make compile-test-unit-datahora` e execute com `make run-test-unit-datahora`.
 */
#include <cassert>
#include <ctime>
#include <iostream>
#include "core/DataHora.hpp"

/** @brief Acesso aos membros privados de DataHora (declarada @c friend em DataHora). */
class TesteDataHora {
    /**
     * @brief Confere se um DataHora é o instante dado, convertido pelo relógio local.
     *
     * @param momento DataHora a conferir.
     * @param t       Instante de referência.
     * @return @c true se data, hora, minuto e segundo coincidem.
     */
    static bool corresponde(const DataHora& momento, std::time_t t) {
        std::tm* p = std::localtime(&t);
        return momento.data == Data(p->tm_year + 1900, p->tm_mon + 1, p->tm_mday)
            && momento.hora == p->tm_hour
            && momento.minuto == p->tm_min
            && momento.segundo == p->tm_sec;
    }
public:
    /** @brief Um DataHora padrão é a data padrão (0/0/0) às 0h00min00s. */
    static void construtorPadrao() {
        DataHora momento;
        assert(momento.data == Data());
        assert(momento.hora == 0 && momento.minuto == 0 && momento.segundo == 0);
    }

    /**
     * @brief O construtor guarda data, hora, minuto e segundo, e date(), hour(), minute() e
     *        second() devolvem esses valores.
     */
    static void construtorEGetters() {
        Data dia(2026, 11, 26);
        DataHora momento(dia, 14, 35, 42);
        assert(momento.data == dia);
        assert(momento.hora == 14 && momento.minuto == 35 && momento.segundo == 42);
        assert(momento.date() == dia);
        assert(momento.hour() == 14 && momento.minute() == 35 && momento.second() == 42);
    }

    /** @brief A cópia e a atribuição têm os mesmos valores e são independentes do original. */
    static void copiaEAtribuicao() {
        DataHora original(Data(2025, 4, 3), 8, 9, 10);
        DataHora copia(original);
        DataHora atribuida;
        atribuida = original;
        assert(copia.data == Data(2025, 4, 3) && copia.hora == 8 && copia.minuto == 9 && copia.segundo == 10);
        assert(atribuida.data == Data(2025, 4, 3) && atribuida.hora == 8 && atribuida.minuto == 9 && atribuida.segundo == 10);
        original = DataHora(Data(2000, 1, 1), 1, 2, 3);
        assert(copia.hora == 8 && atribuida.hora == 8);
    }

    /**
     * @brief agora() devolve o instante atual do relógio local.
     *
     * O resultado precisa coincidir com o relógio lido antes ou depois da chamada, o que cobre a
     * virada de segundo entre as duas leituras.
     */
    static void agoraUsaRelogioLocal() {
        std::time_t antes = std::time(0);
        DataHora momento = DataHora::agora();
        std::time_t depois = std::time(0);
        assert(corresponde(momento, antes) || corresponde(momento, depois));
    }
};

/**
 * @brief Executa o teste unitário de DataHora.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: DATAHORA =====" << std::endl;
    TesteDataHora::construtorPadrao();
    TesteDataHora::construtorEGetters();
    TesteDataHora::copiaEAtribuicao();
    TesteDataHora::agoraUsaRelogioLocal();
    std::cout << "  test_unit_datahora: OK" << std::endl;
    std::cout << "====================================" << std::endl;
    return 0;
}
