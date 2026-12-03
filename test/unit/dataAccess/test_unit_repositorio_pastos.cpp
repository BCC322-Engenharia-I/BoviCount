/**
 * @file test_unit_repositorio_pastos.cpp
 * @brief Teste unitário da classe RepositorioPastos (repositório em memória).
 *
 * Usa apenas RepositorioPastos e as classes de dado que ele guarda (Pasto e
 * DadosPasto): nenhum serviço participa. Cada teste cria o seu próprio
 * repositório local. A classe TesteRepositorioPastos é @c friend de
 * RepositorioPastos e confere o estado interno diretamente.
 * Compile com `make compile-test-unit-repositorio-pastos` e execute com
 * `make run-test-unit-repositorio-pastos`.
 */
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "pasto/RepositorioPastos.hpp"

/** @brief Acesso aos membros privados de RepositorioPastos (declarada @c friend em RepositorioPastos). */
class TesteRepositorioPastos {
private:
    /** @brief Atalho para criar os dados de um pasto. */
    static DadosPasto dados(const std::string& nome, int capacidade = 100) {
        return DadosPasto(nome, "Local de " + nome, capacidade);
    }

public:
    /** @brief inserir grava o pasto e devolve uma cópia com o id gerado. */
    static void inserir() {
        RepositorioPastos repo;
        Pasto p = repo.inserir(DadosPasto("Pasto Fundo", "Divisa Norte", 200), 3);

        assert(p.id() == 1);
        assert(p.name() == "Pasto Fundo");
        assert(p.location() == "Divisa Norte");
        assert(p.capacity() == 200);
        assert(p.propertyId() == 3);

        assert(repo.pastos.size() == 1);
        assert(repo.pastos[0].id() == 1);
        assert(repo.pastos[0].name() == "Pasto Fundo");
        assert(repo.pastos[0].propertyId() == 3);
        assert(repo.proximoId == 2);
    }

    /** @brief Os ids são sequenciais a partir de 1, mesmo entre fazendas diferentes. */
    static void idsSequenciais() {
        RepositorioPastos repo;
        assert(repo.inserir(dados("A"), 1).id() == 1);
        assert(repo.inserir(dados("B"), 2).id() == 2);
        assert(repo.inserir(dados("C"), 1).id() == 3);
        assert(repo.proximoId == 4);
    }

    /** @brief buscar encontra o pasto pelo número e copia para o parâmetro de saída. */
    static void buscarExistente() {
        RepositorioPastos repo;
        repo.inserir(dados("A"), 1);
        repo.inserir(DadosPasto("B", "Beira do Rio", 50), 2);

        Pasto achado;
        assert(repo.buscar(2, achado));
        assert(achado.id() == 2);
        assert(achado.name() == "B");
        assert(achado.location() == "Beira do Rio");
        assert(achado.capacity() == 50);
        assert(achado.propertyId() == 2);
    }

    /** @brief buscar de um número que não existe devolve false e não altera o parâmetro. */
    static void buscarInexistente() {
        RepositorioPastos repo;
        repo.inserir(dados("A"), 1);

        Pasto sentinela(99, DadosPasto("Sentinela", "Nenhum", 1), 9);
        assert(!repo.buscar(42, sentinela));
        assert(sentinela.id() == 99);
        assert(sentinela.name() == "Sentinela");
        assert(sentinela.propertyId() == 9);
    }

    /** @brief listar devolve só os pastos da fazenda, na ordem de inserção. */
    static void listarPorPropriedade() {
        RepositorioPastos repo;
        repo.inserir(dados("A1"), 1);
        repo.inserir(dados("B1"), 2);
        repo.inserir(dados("A2"), 1);
        repo.inserir(dados("A3"), 1);

        std::vector<Pasto> fazenda1 = repo.listar(1);
        assert(fazenda1.size() == 3);
        assert(fazenda1[0].name() == "A1");
        assert(fazenda1[1].name() == "A2");
        assert(fazenda1[2].name() == "A3");

        std::vector<Pasto> fazenda2 = repo.listar(2);
        assert(fazenda2.size() == 1);
        assert(fazenda2[0].name() == "B1");

        assert(repo.listar(99).empty());
    }

    /** @brief atualizar troca os dados e preserva o id e a fazenda. */
    static void atualizar() {
        RepositorioPastos repo;
        repo.inserir(dados("A"), 1);
        repo.inserir(dados("B"), 2);

        assert(repo.atualizar(2, DadosPasto("Novo Nome", "Nova Localização", 500)));

        Pasto p;
        assert(repo.buscar(2, p));
        assert(p.id() == 2);
        assert(p.propertyId() == 2);
        assert(p.name() == "Novo Nome");
        assert(p.location() == "Nova Localização");
        assert(p.capacity() == 500);

        // o outro pasto não foi tocado
        assert(repo.buscar(1, p));
        assert(p.name() == "A");
        assert(repo.pastos.size() == 2);
    }

    /** @brief atualizar de um pasto que não existe devolve false e não muda nada. */
    static void atualizarInexistente() {
        RepositorioPastos repo;
        repo.inserir(dados("A"), 1);

        assert(!repo.atualizar(42, dados("X")));
        assert(repo.pastos.size() == 1);
        assert(repo.pastos[0].name() == "A");
    }

    /** @brief remover apaga só o pasto indicado e mantém a ordem dos demais. */
    static void remover() {
        RepositorioPastos repo;
        repo.inserir(dados("A"), 1);
        repo.inserir(dados("B"), 1);
        repo.inserir(dados("C"), 1);

        // remove o do meio: não pode ser confundido com o primeiro nem com o último
        assert(repo.remover(2));
        assert(repo.pastos.size() == 2);

        Pasto p;
        assert(!repo.buscar(2, p));

        std::vector<Pasto> restantes = repo.listar(1);
        assert(restantes.size() == 2);
        assert(restantes[0].name() == "A");
        assert(restantes[1].name() == "C");
    }

    /** @brief remover de um pasto que não existe devolve false e não muda nada. */
    static void removerInexistente() {
        RepositorioPastos repo;
        repo.inserir(dados("A"), 1);

        assert(!repo.remover(42));
        assert(repo.pastos.size() == 1);

        assert(repo.remover(1));
        assert(!repo.remover(1));   // já foi removido
        assert(repo.pastos.empty());
    }

    /** @brief Nome duplicado: existeNome acusa o mesmo nome na mesma fazenda, e só nela. */
    static void nomeDuplicado() {
        RepositorioPastos repo;
        repo.inserir(dados("Pasto Fundo"), 1);

        assert(repo.existeNome(1, "Pasto Fundo"));     // mesmo nome, mesma fazenda
        assert(!repo.existeNome(1, "Outro"));          // nome diferente
        assert(!repo.existeNome(2, "Pasto Fundo"));    // mesmo nome, outra fazenda
    }

    /** @brief limpar apaga pastos e contagens e volta a numeração para 1. */
    static void limpar() {
        RepositorioPastos repo;
        repo.inserir(dados("A"), 1);
        repo.inserir(dados("B"), 2);
        repo.registrarContagem(1);

        repo.limpar();
        assert(repo.pastos.empty());
        assert(repo.pastosComContagem.empty());
        assert(repo.proximoId == 1);
        assert(repo.listar(1).empty());

        assert(repo.inserir(dados("C"), 1).id() == 1);
    }
};

/**
 * @brief Executa o teste unitário de RepositorioPastos.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: REPOSITORIO PASTOS =====" << std::endl;
    TesteRepositorioPastos::inserir();
    TesteRepositorioPastos::idsSequenciais();
    TesteRepositorioPastos::buscarExistente();
    TesteRepositorioPastos::buscarInexistente();
    TesteRepositorioPastos::listarPorPropriedade();
    TesteRepositorioPastos::atualizar();
    TesteRepositorioPastos::atualizarInexistente();
    TesteRepositorioPastos::remover();
    TesteRepositorioPastos::removerInexistente();
    TesteRepositorioPastos::nomeDuplicado();
    TesteRepositorioPastos::limpar();
    std::cout << "  test_unit_repositorio_pastos: OK" << std::endl;
    std::cout << "==============================================" << std::endl;
    return 0;
}
