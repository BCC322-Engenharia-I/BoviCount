/**
 * @file test_unit_regra.cpp
 * @brief Teste unitário da classe Regra.
 *
 * Usa apenas Regra, que é uma interface (classe abstrata) só de cabeçalho com o método
 * allows(). O teste cria classes concretas de apoio para exercitá-la. Também confere em tempo
 * de compilação, com @c static_assert, que Regra é abstrata e tem destrutor virtual.
 * Compile com `make compile-test-unit-regra` e execute com `make run-test-unit-regra`.
 */
#include <cassert>
#include <iostream>
#include <string>
#include <type_traits>
#include "core/Regra.hpp"

static_assert(std::is_abstract<Regra<int> >::value, "Regra deve ser abstrata");
static_assert(std::has_virtual_destructor<Regra<int> >::value, "Regra deve ter destrutor virtual");

/** @brief Agrupa os testes de Regra (declarada @c friend em Regra) e as regras de apoio usadas neles. */
class TesteRegra {
    /** @brief Regra de apoio: só aceita números maiores que 0. */
    class RegraPositiva : public Regra<int> {
    public:
        bool allows(const int& valor) const override { return valor > 0; }
    };

    /** @brief Regra de apoio para texto: só aceita texto não vazio. */
    class RegraTextoNaoVazio : public Regra<std::string> {
    public:
        bool allows(const std::string& texto) const override { return !texto.empty(); }
    };

    /** @brief Regra de apoio que avisa, por uma flag externa, quando é destruída. */
    class RegraComAviso : public Regra<int> {
        /** @brief Flag que passa a valer @c true quando a regra é destruída. */
        bool* destruida;
    public:
        explicit RegraComAviso(bool* flag) : destruida(flag) {}
        /** @brief Avisa que a regra foi destruída. */
        ~RegraComAviso() { *destruida = true; }
        bool allows(const int&) const override { return true; }
    };
public:
    /**
     * @brief Uma regra concreta aceita ou recusa conforme a sua condição: aqui, só aceita números
     *        maiores que 0.
     */
    static void aceitaERecusa() {
        RegraPositiva regra;
        assert(regra.allows(5));
        assert(!regra.allows(0));
        assert(!regra.allows(-2));
    }

    /** @brief A regra funciona pela interface Regra, tanto por referência quanto por ponteiro. */
    static void funcionaPorPolimorfismo() {
        RegraPositiva concreta;
        const Regra<int>& interface = concreta;
        const Regra<int>* ponteiro = &concreta;
        assert(interface.allows(1) && !interface.allows(-1));
        assert(ponteiro->allows(1) && !ponteiro->allows(-1));
    }

    /** @brief A interface também funciona com outro tipo (texto). */
    static void outroTipo() {
        RegraTextoNaoVazio regra;
        const Regra<std::string>& interface = regra;
        assert(interface.allows("pasto 1"));
        assert(!interface.allows(""));
    }

    /**
     * @brief Apagar a regra pelo ponteiro da interface chama o destrutor da classe concreta
     *        (destrutor virtual).
     */
    static void destrutorVirtual() {
        bool destruida = false;
        Regra<int>* regra = new RegraComAviso(&destruida);
        assert(regra->allows(0));
        delete regra;
        assert(destruida);
    }
};

/**
 * @brief Executa o teste unitário de Regra.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: REGRA =====" << std::endl;
    TesteRegra::aceitaERecusa();
    TesteRegra::funcionaPorPolimorfismo();
    TesteRegra::outroTipo();
    TesteRegra::destrutorVirtual();
    std::cout << "  test_unit_regra: OK" << std::endl;
    std::cout << "=================================" << std::endl;
    return 0;
}
