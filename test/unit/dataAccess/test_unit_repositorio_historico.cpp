/**
 * @file test_unit_repositorio_historico.cpp
 * @brief Teste unitário da classe RepositorioHistorico (repositório em memória).
 *
 * Usa apenas RepositorioHistorico e as classes de dado que ele guarda (Registro,
 * DataHora e Data): nenhum serviço participa. O construtor do repositório é
 * privado (Singleton); a classe TesteRepositorioHistorico é @c friend e por isso
 * cria um repositório local para cada teste. Também confere o estado interno
 * diretamente.
 * Compile com `make compile-test-unit-repositorio-historico` e execute com
 * `make run-test-unit-repositorio-historico`.
 */
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "historico/RepositorioHistorico.hpp"

/** @brief Acesso aos membros privados de RepositorioHistorico (declarada @c friend em RepositorioHistorico). */
class TesteRepositorioHistorico {
private:
    /** @brief Atalho para um momento em outubro de 2026. */
    static DataHora momento(int dia, int hora = 8) {
        return DataHora(Data(2026, 10, dia), hora, 0, 0);
    }

public:
    /** @brief inserir guarda o registro com a fazenda e devolve o registro com o id gerado. */
    static void inserir() {
        RepositorioHistorico repo;
        Registro r = repo.inserir(DataHora(Data(2026, 10, 6), 14, 30, 5), 5, 2, 180, 200, "foto.jpg", 3);

        assert(r.id() == 1);
        assert(r.dateTime().date() == Data(2026, 10, 6));
        assert(r.dateTime().hour() == 14);
        assert(r.dateTime().minute() == 30);
        assert(r.dateTime().second() == 5);
        assert(r.operatorId() == 5);
        assert(r.pastureId() == 2);
        assert(r.automaticTotal() == 180);
        assert(r.confirmedTotal() == 200);
        assert(r.imagePath() == "foto.jpg");

        assert(repo.entradas.size() == 1);
        assert(repo.entradas[0].idPropriedade == 3);
        assert(repo.entradas[0].registro.id() == 1);
        assert(repo.entradas[0].registro.imagePath() == "foto.jpg");
        assert(repo.proximoId == 2);
    }

    /** @brief Os ids são sequenciais a partir de 1, mesmo entre fazendas diferentes. */
    static void idsSequenciais() {
        RepositorioHistorico repo;
        assert(repo.inserir(momento(1), 1, 1, 10, 10, "a.jpg", 1).id() == 1);
        assert(repo.inserir(momento(2), 1, 1, 10, 10, "b.jpg", 2).id() == 2);
        assert(repo.inserir(momento(3), 1, 1, 10, 10, "c.jpg", 1).id() == 3);
        assert(repo.proximoId == 4);
    }

    /** @brief listar devolve só os registros da fazenda pedida. */
    static void listarFiltraPorPropriedade() {
        RepositorioHistorico repo;
        repo.inserir(momento(1), 1, 1, 10, 10, "a1.jpg", 1);
        repo.inserir(momento(2), 2, 5, 20, 20, "b1.jpg", 2);
        repo.inserir(momento(3), 1, 1, 30, 30, "a2.jpg", 1);

        std::vector<Registro> fazenda1 = repo.listar(1);
        assert(fazenda1.size() == 2);
        assert(fazenda1[0].imagePath() == "a1.jpg");
        assert(fazenda1[1].imagePath() == "a2.jpg");

        std::vector<Registro> fazenda2 = repo.listar(2);
        assert(fazenda2.size() == 1);
        assert(fazenda2[0].imagePath() == "b1.jpg");
        assert(fazenda2[0].pastureId() == 5);

        assert(repo.listar(99).empty());
    }

    /** @brief listar mantém a ordem em que foram salvos, não a ordem das datas. */
    static void listarMantemOrdemDeSalvamento() {
        RepositorioHistorico repo;
        repo.inserir(momento(20), 1, 1, 10, 10, "terceira-data.jpg", 1);
        repo.inserir(momento(5),  1, 1, 10, 10, "primeira-data.jpg", 1);
        repo.inserir(momento(12), 1, 1, 10, 10, "segunda-data.jpg", 1);

        std::vector<Registro> lista = repo.listar(1);
        assert(lista.size() == 3);
        assert(lista[0].imagePath() == "terceira-data.jpg");
        assert(lista[1].imagePath() == "primeira-data.jpg");
        assert(lista[2].imagePath() == "segunda-data.jpg");
        assert(lista[0].id() == 1 && lista[1].id() == 2 && lista[2].id() == 3);
    }

    /** @brief remover apaga só o registro indicado e mantém a ordem dos demais. */
    static void remover() {
        RepositorioHistorico repo;
        repo.inserir(momento(1), 1, 1, 10, 10, "a.jpg", 1);   // id 1
        repo.inserir(momento(2), 1, 1, 10, 10, "b.jpg", 2);   // id 2
        repo.inserir(momento(3), 1, 1, 10, 10, "c.jpg", 1);   // id 3

        // remove o do meio: não pode ser confundido com o primeiro nem com o último
        assert(repo.remover(2));
        assert(repo.entradas.size() == 2);
        assert(repo.listar(2).empty());

        std::vector<Registro> fazenda1 = repo.listar(1);
        assert(fazenda1.size() == 2);
        assert(fazenda1[0].id() == 1);
        assert(fazenda1[1].id() == 3);

        // remove o primeiro: o restante continua na mesma ordem
        assert(repo.remover(1));
        fazenda1 = repo.listar(1);
        assert(fazenda1.size() == 1);
        assert(fazenda1[0].id() == 3);
    }

    /** @brief remover de um registro que não existe devolve false e não muda nada. */
    static void removerInexistente() {
        RepositorioHistorico repo;
        repo.inserir(momento(1), 1, 1, 10, 10, "a.jpg", 1);

        assert(!repo.remover(42));
        assert(repo.entradas.size() == 1);

        assert(repo.remover(1));
        assert(!repo.remover(1));   // já foi removido
        assert(repo.entradas.empty());
    }

    /** @brief limpar apaga todos os registros, de todas as fazendas, e volta a numeração para 1. */
    static void limpar() {
        RepositorioHistorico repo;
        repo.inserir(momento(1), 1, 1, 10, 10, "a.jpg", 1);
        repo.inserir(momento(2), 1, 1, 10, 10, "b.jpg", 2);

        repo.limpar();
        assert(repo.entradas.empty());
        assert(repo.proximoId == 1);
        assert(repo.listar(1).empty());
        assert(repo.listar(2).empty());

        assert(repo.inserir(momento(3), 1, 1, 10, 10, "c.jpg", 1).id() == 1);
    }
};

/**
 * @brief Executa o teste unitário de RepositorioHistorico.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: REPOSITORIO HISTORICO =====" << std::endl;
    TesteRepositorioHistorico::inserir();
    TesteRepositorioHistorico::idsSequenciais();
    TesteRepositorioHistorico::listarFiltraPorPropriedade();
    TesteRepositorioHistorico::listarMantemOrdemDeSalvamento();
    TesteRepositorioHistorico::remover();
    TesteRepositorioHistorico::removerInexistente();
    TesteRepositorioHistorico::limpar();
    std::cout << "  test_unit_repositorio_historico: OK" << std::endl;
    std::cout << "=================================================" << std::endl;
    return 0;
}
