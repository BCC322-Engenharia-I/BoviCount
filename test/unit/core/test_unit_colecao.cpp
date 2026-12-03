/**
 * @file test_unit_colecao.cpp
 * @brief Teste unitário da classe Colecao.
 *
 * Usa apenas Colecao, que é um template só de cabeçalho (o Iterador que ela devolve vem junto).
 * A classe TesteColecao é @c friend de Colecao e confere a lista interna diretamente.
 * Compile com `make compile-test-unit-colecao` e execute com `make run-test-unit-colecao`.
 */
#include <cassert>
#include <iostream>
#include <string>
#include "core/Colecao.hpp"

/** @brief Acesso aos membros privados de Colecao (declarada @c friend em Colecao). */
class TesteColecao {
public:
    /** @brief Uma Colecao nova começa vazia. */
    static void iniciaVazia() {
        Colecao<int> colecao;
        assert(colecao.itens.empty());
        assert(colecao.size() == 0);
    }

    /** @brief add() acrescenta no fim da lista e size() acompanha a quantidade. */
    static void adicionaItens() {
        Colecao<int> colecao;
        colecao.add(10);
        assert(colecao.itens.size() == 1 && colecao.size() == 1);
        colecao.add(20);
        assert(colecao.itens.size() == 2 && colecao.size() == 2);
        assert(colecao.itens[0] == 10 && colecao.itens[1] == 20);
    }

    /** @brief A Colecao funciona com outro tipo (texto no lugar de números). */
    static void outroTipo() {
        Colecao<std::string> colecao;
        colecao.add("boi");
        colecao.add("vaca");
        assert(colecao.size() == 2 && colecao.itens[1] == "vaca");
    }

    /** @brief O iterador de uma coleção vazia não tem próximo item. */
    static void iteradorDeColecaoVazia() {
        Colecao<int> colecao;
        assert(!colecao.iterator().hasNext());
    }

    /**
     * @brief O iterador percorre uma cópia dos itens: o que é acrescentado depois de criá-lo não
     *        aparece nele, mas fica na coleção.
     */
    static void iteradorPercorreCopiaDosItens() {
        Colecao<int> colecao;
        colecao.add(3);
        colecao.add(6);
        Iterador<int> iterador = colecao.iterator();
        colecao.add(9);
        assert(iterador.next() == 3 && iterador.next() == 6);
        assert(!iterador.hasNext());
        assert(colecao.size() == 3);
    }

    /** @brief A cópia e a atribuição têm os itens de quando foram feitas e são independentes do original. */
    static void copiaEAtribuicao() {
        Colecao<int> original;
        original.add(7);
        Colecao<int> copia(original);
        Colecao<int> atribuida;
        atribuida.add(1);
        atribuida = original;
        original.add(8);
        assert(copia.itens.size() == 1 && copia.itens[0] == 7);
        assert(atribuida.itens.size() == 1 && atribuida.itens[0] == 7);
        assert(original.itens.size() == 2);
    }
};

/**
 * @brief Executa o teste unitário de Colecao.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: COLECAO =====" << std::endl;
    TesteColecao::iniciaVazia();
    TesteColecao::adicionaItens();
    TesteColecao::outroTipo();
    TesteColecao::iteradorDeColecaoVazia();
    TesteColecao::iteradorPercorreCopiaDosItens();
    TesteColecao::copiaEAtribuicao();
    std::cout << "  test_unit_colecao: OK" << std::endl;
    std::cout << "===================================" << std::endl;
    return 0;
}