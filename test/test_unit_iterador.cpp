/**
 * @file test_unit_iterador.cpp
 * @brief Teste unitário da classe Iterador.
 *
 * Usa apenas Iterador, que é um template só de cabeçalho (não tem arquivo .cpp). A classe
 * TesteIterador é @c friend de Iterador e confere a posição e os itens guardados diretamente.
 * Também confere em tempo de compilação, com @c static_assert, que um Iterador não pode ser
 * criado sem lista.
 * Compile com `make compile-test-unit-iterador` e execute com `make run-test-unit-iterador`.
 */
#include <cassert>
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>
#include "core/Iterador.hpp"

static_assert(!std::is_default_constructible<Iterador<int> >::value, "Iterador nao pode ser criado sem lista");

/** @brief Acesso aos membros privados de Iterador (declarada @c friend em Iterador). */
class TesteIterador {
public:
    /** @brief Um Iterador novo começa na posição 0, guarda os itens recebidos e tem próximo item. */
    static void estadoInicial() {
        Iterador<int> iterador(std::vector<int>{4, 8, 12});
        assert(iterador.posicao == 0);
        assert(iterador.itens.size() == 3);
        assert(iterador.hasNext());
    }

    /** @brief next() devolve os itens na ordem e avança a posição; hasNext() fica falso depois do último. */
    static void percorreTodosOsItens() {
        Iterador<int> iterador(std::vector<int>{4, 8, 12});
        assert(iterador.next() == 4);
        assert(iterador.posicao == 1 && iterador.hasNext());
        assert(iterador.next() == 8);
        assert(iterador.posicao == 2 && iterador.hasNext());
        assert(iterador.next() == 12);
        assert(iterador.posicao == 3 && !iterador.hasNext());
    }

    /** @brief Com a lista vazia, a posição é 0 e não há próximo item. */
    static void listaVazia() {
        Iterador<int> iterador((std::vector<int>()));
        assert(iterador.itens.empty() && iterador.posicao == 0);
        assert(!iterador.hasNext());
    }

    /** @brief O Iterador guarda uma cópia da lista: mudar a lista original depois não o afeta. */
    static void guardaCopiaDaLista() {
        std::vector<int> origem{1, 2};
        Iterador<int> iterador(origem);
        origem.push_back(3);
        origem[0] = 99;
        assert(iterador.itens.size() == 2 && iterador.itens[0] == 1);
    }

    /** @brief A cópia mantém os itens e a posição atual e depois anda sozinha, sem mexer no original. */
    static void copiaPreservaPosicao() {
        Iterador<int> original(std::vector<int>{2, 5, 9});
        assert(original.next() == 2);
        Iterador<int> copia(original);
        assert(copia.posicao == 1 && copia.itens == original.itens);
        assert(copia.next() == 5);
        assert(copia.posicao == 2 && original.posicao == 1);
    }

    /**
     * @brief A atribuição copia itens e posição (aqui com texto no lugar de números), e o original
     *        continua como estava.
     */
    static void atribuicao() {
        Iterador<std::string> origem(std::vector<std::string>{"a", "b", "c"});
        origem.next();
        origem.next();
        Iterador<std::string> destino(std::vector<std::string>{"x"});
        destino = origem;
        assert(destino.posicao == 2 && destino.itens.size() == 3);
        assert(destino.next() == "c" && !destino.hasNext());
        assert(origem.posicao == 2 && origem.hasNext());
    }
};

/**
 * @brief Executa o teste unitário de Iterador.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: ITERADOR =====" << std::endl;
    TesteIterador::estadoInicial();
    TesteIterador::percorreTodosOsItens();
    TesteIterador::listaVazia();
    TesteIterador::guardaCopiaDaLista();
    TesteIterador::copiaPreservaPosicao();
    TesteIterador::atribuicao();
    std::cout << "  test_unit_iterador: OK" << std::endl;
    std::cout << "====================================" << std::endl;
    return 0;
}
