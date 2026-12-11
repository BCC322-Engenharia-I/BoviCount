/**
 * @file test_unit_handle.cpp
 * @brief Teste unitário do template Handle.
 *
 * Usa um corpo de teste (CorpoTeste) que conta quantas vezes foi destruído. A classe
 * TesteHandle é @c friend de Handle e confere o ponteiro interno diretamente.
 * Compile com `make compile-test-unit-handle` e execute com `make run-test-unit-handle`.
 */
#include <cassert>
#include <iostream>
#include "core/Colecao.hpp"
#include "core/Handle.hpp"
#include "core/ObjetoContado.hpp"

/** @brief Corpo de teste: guarda um valor e conta as destruições. */
class CorpoTeste : public ObjetoContado {
public:
    static int destruidos; ///< Quantos CorpoTeste já foram destruídos.
    int valor;             ///< Dado do corpo.

    /** @brief Cria o corpo com um valor. */
    explicit CorpoTeste(int valor) : valor(valor) {}

    /** @brief Conta a destruição. */
    ~CorpoTeste() { ++destruidos; }
};

int CorpoTeste::destruidos = 0;

/** @brief Acesso aos membros privados de Handle (declarada @c friend em Handle). */
class TesteHandle {
public:
    /** @brief Criar um handle assume o corpo e leva o contador a 1. */
    static void criacao() {
        CorpoTeste::destruidos = 0;
        {
            Handle<CorpoTeste> h(new CorpoTeste(5));
            assert(h.corpo->referencias() == 1);
            assert(h->valor == 5 && (*h).valor == 5);
            assert(CorpoTeste::destruidos == 0);
        }
        assert(CorpoTeste::destruidos == 1);
    }

    /** @brief A cópia compartilha o mesmo corpo e leva o contador a 2. */
    static void copia() {
        CorpoTeste::destruidos = 0;
        {
            Handle<CorpoTeste> h(new CorpoTeste(1));
            Handle<CorpoTeste> copia(h);
            assert(copia.corpo == h.corpo);
            assert(h.corpo->referencias() == 2);
            assert(CorpoTeste::destruidos == 0);
        }
        assert(CorpoTeste::destruidos == 1);
    }

    /** @brief Atribuir entre handles de corpos diferentes libera o corpo antigo. */
    static void atribuicaoEntreDiferentes() {
        CorpoTeste::destruidos = 0;
        {
            Handle<CorpoTeste> a(new CorpoTeste(1));
            Handle<CorpoTeste> b(new CorpoTeste(2));
            a = b;
            assert(CorpoTeste::destruidos == 1); // o corpo de 'a' foi apagado
            assert(a.corpo == b.corpo);
            assert(a->valor == 2);
            assert(b.corpo->referencias() == 2);
        }
        assert(CorpoTeste::destruidos == 2);
    }

    /** @brief Atribuir a um handle que compartilha o corpo com outro só decrementa o contador. */
    static void atribuicaoCompartilhando() {
        CorpoTeste::destruidos = 0;
        {
            Handle<CorpoTeste> a(new CorpoTeste(1));
            Handle<CorpoTeste> b(a);
            Handle<CorpoTeste> c(new CorpoTeste(3));
            b = c;
            assert(CorpoTeste::destruidos == 0); // 'a' ainda usa o primeiro corpo
            assert(a.corpo->referencias() == 1);
            assert(c.corpo->referencias() == 2);
        }
        assert(CorpoTeste::destruidos == 2);
    }

    /** @brief A autoatribuição não muda nada: nem o contador, nem o corpo. */
    static void autoatribuicao() {
        CorpoTeste::destruidos = 0;
        {
            Handle<CorpoTeste> h(new CorpoTeste(9));
            Handle<CorpoTeste>& mesmo = h; // evita o aviso de autoatribuição do compilador
            h = mesmo;
            assert(h.corpo->referencias() == 1);
            assert(h->valor == 9);
            assert(CorpoTeste::destruidos == 0);
        }
        assert(CorpoTeste::destruidos == 1);
    }

    /** @brief O corpo só é apagado quando a última cópia é destruída, e uma vez só. */
    static void destruicaoDaUltimaCopia() {
        CorpoTeste::destruidos = 0;
        Handle<CorpoTeste>* a = new Handle<CorpoTeste>(new CorpoTeste(4));
        Handle<CorpoTeste>* b = new Handle<CorpoTeste>(*a);
        delete a;
        assert(CorpoTeste::destruidos == 0);
        assert((*b)->valor == 4); // o corpo continua válido
        assert((*b).corpo->referencias() == 1);
        delete b;
        assert(CorpoTeste::destruidos == 1);
    }

    /** @brief Handles guardados numa Colecao compartilham o corpo e o liberam ao fim. */
    static void emColecao() {
        CorpoTeste::destruidos = 0;
        {
            Handle<CorpoTeste> h(new CorpoTeste(7));
            {
                Colecao<Handle<CorpoTeste> > colecao;
                colecao.add(h);
                colecao.add(h);
                assert(colecao.size() == 2);
                assert(h.corpo->referencias() == 3);
                Iterador<Handle<CorpoTeste> > it = colecao.iterator();
                assert(it.next()->valor == 7);
                assert(h.corpo->referencias() == 5); // o iterador guarda uma cópia dos handles
            }
            assert(h.corpo->referencias() == 1);
            assert(CorpoTeste::destruidos == 0);
        }
        assert(CorpoTeste::destruidos == 1);
    }
};

/**
 * @brief Executa o teste unitário de Handle.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: HANDLE =====" << std::endl;
    TesteHandle::criacao();
    TesteHandle::copia();
    TesteHandle::atribuicaoEntreDiferentes();
    TesteHandle::atribuicaoCompartilhando();
    TesteHandle::autoatribuicao();
    TesteHandle::destruicaoDaUltimaCopia();
    TesteHandle::emColecao();
    std::cout << "  test_unit_handle: OK" << std::endl;
    std::cout << "==================================" << std::endl;
    return 0;
}
