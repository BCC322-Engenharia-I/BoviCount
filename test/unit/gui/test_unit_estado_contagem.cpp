/**
 * @file test_unit_estado_contagem.cpp
 * @brief Teste unitário da classe EstadoContagem.
 *
 * Usa apenas EstadoContagem e os tipos que compõem uma Contagem. A classe
 * TesteEstadoContagem é @c friend de EstadoContagem e confere o estado interno
 * diretamente.
 * Compile com `make compile-test-unit-estado-contagem` e execute com
 * `make run-test-unit-estado-contagem`.
 */
#include <cassert>
#include <iostream>
#include <string>
#include "gui/EstadoContagem.hpp"

/** @brief Acesso aos membros privados de EstadoContagem (declarada @c friend em EstadoContagem). */
class TesteEstadoContagem {
private:
    /** @brief Monta uma contagem da foto @p caminho com @p animais marcações. */
    static Contagem contagemDe(const std::string& caminho, int animais) {
        Colecao<Retangulo> caixas;
        for (int i = 0; i < animais; ++i) {
            caixas.add(Retangulo(i, i, 10, 10));
        }
        return Contagem(Imagem(caminho), caixas, 0.5);
    }

public:
    /** @brief Um estado novo não tem contagem. */
    static void construtorPadrao() {
        EstadoContagem estado;
        assert(!estado.preenchido);
        assert(!estado.existe());
        assert(estado.contagem.total() == 0);
        assert(estado.contagem.image().path().empty());
    }

    /** @brief guardar() registra a contagem e uma nova substitui a anterior. */
    static void guardar() {
        EstadoContagem estado;
        estado.guardar(contagemDe("a.png", 3));
        assert(estado.preenchido);
        assert(estado.contagem.total() == 3);

        estado.guardar(contagemDe("b.png", 5));
        assert(estado.contagem.total() == 5);
        assert(estado.contagem.image().path() == "b.png");
    }

    /** @brief Uma foto sem animais (total 0) também conta como contagem existente. */
    static void guardarContagemZero() {
        EstadoContagem estado;
        estado.guardar(contagemDe("vazio.png", 0));
        assert(estado.existe());
        assert(estado.ultima().total() == 0);
    }

    /** @brief existe() e ultima() devolvem o que está guardado. */
    static void consultas() {
        EstadoContagem estado;
        estado.guardar(contagemDe("a.png", 3));
        assert(estado.existe());
        assert(estado.ultima().total() == 3);
        assert(estado.ultima().image().path() == "a.png");
    }

    /** @brief A cópia e a atribuição têm os mesmos valores e são independentes do original. */
    static void copiaEAtribuicao() {
        EstadoContagem original;
        original.guardar(contagemDe("a.png", 3));
        EstadoContagem copia(original);
        EstadoContagem atribuido;
        atribuido = original;

        original.guardar(contagemDe("b.png", 5));

        assert(copia.preenchido && copia.contagem.total() == 3);
        assert(atribuido.preenchido && atribuido.contagem.total() == 3);
    }
};

/**
 * @brief Executa o teste unitário de EstadoContagem.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: ESTADO CONTAGEM =====" << std::endl;
    TesteEstadoContagem::construtorPadrao();
    TesteEstadoContagem::guardar();
    TesteEstadoContagem::guardarContagemZero();
    TesteEstadoContagem::consultas();
    TesteEstadoContagem::copiaEAtribuicao();
    std::cout << "  test_unit_estado_contagem: OK" << std::endl;
    std::cout << "===========================================" << std::endl;
    return 0;
}