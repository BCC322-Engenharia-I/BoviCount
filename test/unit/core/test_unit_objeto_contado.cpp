/**
 * @file test_unit_objeto_contado.cpp
 * @brief Teste unitário da classe ObjetoContado.
 *
 * Usa apenas ObjetoContado, que é só de cabeçalho. A classe TesteObjetoContado é @c friend e
 * confere o contador interno diretamente.
 * Compile com `make compile-test-unit-objeto-contado` e execute com `make run-test-unit-objeto-contado`.
 */
#include <cassert>
#include <iostream>
#include <type_traits>
#include "core/ObjetoContado.hpp"

/** @brief Acesso aos membros privados de ObjetoContado (declarada @c friend em ObjetoContado). */
class TesteObjetoContado {
public:
    /** @brief Um ObjetoContado novo começa com o contador em 0. */
    static void iniciaComZero() {
        ObjetoContado objeto;
        assert(objeto.contador == 0);
        assert(objeto.referencias() == 0);
    }

    /** @brief adquirir() incrementa o contador, e referencias() o lê. */
    static void adquirirIncrementa() {
        ObjetoContado objeto;
        objeto.adquirir();
        assert(objeto.contador == 1 && objeto.referencias() == 1);
        objeto.adquirir();
        assert(objeto.contador == 2 && objeto.referencias() == 2);
    }

    /** @brief liberar() decrementa e só devolve true quando o contador chega a zero. */
    static void liberarDecrementa() {
        ObjetoContado objeto;
        objeto.adquirir();
        objeto.adquirir();
        assert(!objeto.liberar());
        assert(objeto.referencias() == 1);
        assert(objeto.liberar());
        assert(objeto.referencias() == 0);
    }

    /** @brief A cópia e a atribuição são proibidas: um corpo não se copia. */
    static void naoCopia() {
        static_assert(!std::is_copy_constructible<ObjetoContado>::value, "cópia deve ser proibida");
        static_assert(!std::is_copy_assignable<ObjetoContado>::value, "atribuição deve ser proibida");
    }

    /** @brief O destrutor é virtual: um corpo derivado é destruído pela base. */
    static void destrutorVirtual() {
        static_assert(std::has_virtual_destructor<ObjetoContado>::value, "destrutor deve ser virtual");
    }
};

/**
 * @brief Executa o teste unitário de ObjetoContado.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: OBJETO CONTADO =====" << std::endl;
    TesteObjetoContado::iniciaComZero();
    TesteObjetoContado::adquirirIncrementa();
    TesteObjetoContado::liberarDecrementa();
    TesteObjetoContado::naoCopia();
    TesteObjetoContado::destrutorVirtual();
    std::cout << "  test_unit_objeto_contado: OK" << std::endl;
    std::cout << "==========================================" << std::endl;
    return 0;
}
