/**
 * @file test_unit_regra_composta.cpp
 * @brief Teste unitário do template RegraComposta (padrão Composite sobre Regra).
 *
 * Usa regras simples de apoio (folhas) sobre @c int e confere o composto vazio, todas
 * aceitando, uma recusando e um composto dentro de outro. A classe TesteRegraComposta é
 * @c friend de RegraComposta e confere a lista interna de filhas diretamente.
 * Compile com `make compile-test-unit-regra-composta` e execute com
 * `make run-test-unit-regra-composta`.
 */
#include <cassert>
#include <iostream>
#include <type_traits>
#include "core/RegraComposta.hpp"

static_assert(std::is_base_of<Regra<int>, RegraComposta<int> >::value,
              "RegraComposta<T> deve ser uma Regra<T>");
static_assert(!std::is_abstract<RegraComposta<int> >::value, "RegraComposta deve ser concreta");

/** @brief Agrupa os testes de RegraComposta (declarada @c friend nela) e as regras de apoio. */
class TesteRegraComposta {
    /** @brief Folha de apoio: aceita números de @c minimo para cima e conta as consultas. */
    class RegraMinimo : public Regra<int> {
    public:
        int minimo;           ///< Menor número aceito.
        mutable int consultas; ///< Quantas vezes allows() foi chamado.

        /** @brief Cria a regra com o mínimo aceito. */
        explicit RegraMinimo(int minimo) : minimo(minimo), consultas(0) {}

        bool allows(const int& valor) const override {
            ++consultas;
            return valor >= minimo;
        }
    };

    /** @brief Folha de apoio: aceita números de até @c maximo. */
    class RegraMaximo : public Regra<int> {
    public:
        int maximo; ///< Maior número aceito.

        /** @brief Cria a regra com o máximo aceito. */
        explicit RegraMaximo(int maximo) : maximo(maximo) {}

        bool allows(const int& valor) const override { return valor <= maximo; }
    };

public:
    /** @brief Um composto vazio não tem filhas e aceita qualquer valor. */
    static void vazioAceita() {
        RegraComposta<int> composto;
        assert(composto.filhas.empty());
        assert(composto.allows(0));
        assert(composto.allows(-100));
    }

    /** @brief Com todas as filhas aceitando, o composto aceita; as filhas ficam na ordem do add(). */
    static void todasAceitam() {
        RegraMinimo minimo(1);
        RegraMaximo maximo(10);
        RegraComposta<int> composto;
        composto.add(minimo);
        composto.add(maximo);

        assert(composto.filhas.size() == 2);
        assert(composto.filhas[0] == &minimo && composto.filhas[1] == &maximo);
        assert(composto.allows(1));
        assert(composto.allows(5));
        assert(composto.allows(10));
    }

    /** @brief Basta uma filha recusar para o composto recusar; ele para na primeira recusa. */
    static void umaRecusa() {
        RegraMaximo maximo(10);
        RegraMinimo minimo(1);
        RegraComposta<int> composto;
        composto.add(maximo);
        composto.add(minimo);

        assert(!composto.allows(0));   // recusado pela segunda (mínimo)
        assert(!composto.allows(11));  // recusado pela primeira (máximo)...
        assert(minimo.consultas == 1); // ...sem consultar a segunda
    }

    /**
     * @brief Um composto dentro de outro é tratado como uma regra qualquer: a recusa de uma
     *        folha do composto interno recusa o externo.
     */
    static void compostoDentroDeComposto() {
        RegraMinimo minimo(1);
        RegraMaximo maximo(10);
        RegraComposta<int> faixa;  // 1..10
        faixa.add(minimo);
        faixa.add(maximo);

        RegraMaximo limiteDaFazenda(5);
        RegraComposta<int> todas;  // 1..5
        todas.add(faixa);
        todas.add(limiteDaFazenda);

        assert(todas.filhas.size() == 2);
        assert(todas.allows(3));
        assert(!todas.allows(0));  // folha do composto interno recusa
        assert(!todas.allows(7));  // aceito pelo interno, recusado pela folha externa

        // usado pela interface, como um serviço usaria
        const Regra<int>& regra = todas;
        assert(regra.allows(5) && !regra.allows(6));
    }

    /** @brief A cópia aponta para as mesmas filhas; acrescentar o próprio composto é ignorado. */
    static void copiaEAutoinclusao() {
        RegraMaximo maximo(10);
        RegraComposta<int> original;
        original.add(maximo);
        original.add(original);  // ignorado: allows() chamaria a si mesmo sem fim
        assert(original.filhas.size() == 1);

        RegraComposta<int> copia(original);
        assert(copia.filhas.size() == 1 && copia.filhas[0] == &maximo);
        RegraComposta<int> atribuida;
        atribuida = original;
        assert(atribuida.filhas == original.filhas);
        assert(!copia.allows(11) && atribuida.allows(10));
    }
};

/**
 * @brief Executa o teste unitário de RegraComposta.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: REGRA COMPOSTA =====" << std::endl;
    TesteRegraComposta::vazioAceita();
    TesteRegraComposta::todasAceitam();
    TesteRegraComposta::umaRecusa();
    TesteRegraComposta::compostoDentroDeComposto();
    TesteRegraComposta::copiaEAutoinclusao();
    std::cout << "  test_unit_regra_composta: OK" << std::endl;
    std::cout << "==========================================" << std::endl;
    return 0;
}
