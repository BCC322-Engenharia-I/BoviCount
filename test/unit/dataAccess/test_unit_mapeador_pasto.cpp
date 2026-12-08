/**
 * @file test_unit_mapeador_pasto.cpp
 * @brief Teste unitário da classe MapeadorPasto (repositório de pastos em SQLite).
 *
 * Repete os casos do teste do RepositorioPastos (em memória), que valem para
 * qualquer IRepositorioPastos, e acrescenta o que só o arquivo faz: fechar e
 * reabrir mantém os dados, os números continuam de onde pararam (e nunca são
 * reaproveitados) e o esquema é criado em um arquivo novo. Cada teste usa um
 * arquivo temporário novo (BancoTemporario.hpp). A classe TesteMapeadorPasto é
 * @c friend de MapeadorPasto.
 * Compile com `make compile-test-unit-mapeador-pasto` e execute com
 * `make run-test-unit-mapeador-pasto`.
 */
#include <cassert>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "BancoTemporario.hpp"
#include "pasto/MapeadorPasto.hpp"
#include "sqlite/ComandoSQLite.hpp"
#include "sqlite/ConexaoSQLite.hpp"

/** @brief Acesso aos membros privados de MapeadorPasto (declarada @c friend em MapeadorPasto). */
class TesteMapeadorPasto {
private:
    /** @brief Atalho para criar os dados de um pasto. */
    static DadosPasto dados(const std::string& nome, int capacidade = 100) {
        return DadosPasto(nome, "Local de " + nome, capacidade);
    }

    /** @brief Conta as linhas da tabela pasto, direto no banco. */
    static int linhasNoBanco(const MapeadorPasto& mapeador) {
        ComandoSQLite comando(mapeador.conexao, "SELECT COUNT(*) FROM pasto");
        assert(comando.proximo());
        return comando.inteiro(0);
    }

public:
    /** @brief inserir grava o pasto e devolve uma cópia com o id gerado. */
    static void inserir() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_pasto_inserir"));
        MapeadorPasto repo(conexao);
        Pasto p = repo.inserir(DadosPasto("Pasto Fundo", "Divisa Norte", 200), 3);

        assert(p.id() == 1);
        assert(p.name() == "Pasto Fundo");
        assert(p.location() == "Divisa Norte");
        assert(p.capacity() == 200);
        assert(p.propertyId() == 3);

        assert(linhasNoBanco(repo) == 1);
        Pasto lido;
        assert(repo.buscar(1, lido));
        assert(lido.name() == "Pasto Fundo");
        assert(lido.propertyId() == 3);
    }

    /** @brief Os ids são sequenciais a partir de 1, mesmo entre fazendas diferentes. */
    static void idsSequenciais() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_pasto_ids"));
        MapeadorPasto repo(conexao);
        assert(repo.inserir(dados("A"), 1).id() == 1);
        assert(repo.inserir(dados("B"), 2).id() == 2);
        assert(repo.inserir(dados("C"), 1).id() == 3);
    }

    /** @brief buscar encontra o pasto pelo número e copia para o parâmetro de saída. */
    static void buscarExistente() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_pasto_buscar"));
        MapeadorPasto repo(conexao);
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
        ConexaoSQLite conexao(bancoTemporario("mapeador_pasto_buscar_inexistente"));
        MapeadorPasto repo(conexao);
        repo.inserir(dados("A"), 1);

        Pasto sentinela(99, DadosPasto("Sentinela", "Nenhum", 1), 9);
        assert(!repo.buscar(42, sentinela));
        assert(sentinela.id() == 99);
        assert(sentinela.name() == "Sentinela");
        assert(sentinela.propertyId() == 9);
    }

    /** @brief listar devolve só os pastos da fazenda, na ordem de inserção. */
    static void listarPorPropriedade() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_pasto_listar"));
        MapeadorPasto repo(conexao);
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
        ConexaoSQLite conexao(bancoTemporario("mapeador_pasto_atualizar"));
        MapeadorPasto repo(conexao);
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
        assert(linhasNoBanco(repo) == 2);
    }

    /** @brief atualizar de um pasto que não existe devolve false e não muda nada. */
    static void atualizarInexistente() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_pasto_atualizar_inexistente"));
        MapeadorPasto repo(conexao);
        repo.inserir(dados("A"), 1);

        assert(!repo.atualizar(42, dados("X")));
        assert(linhasNoBanco(repo) == 1);
        Pasto p;
        assert(repo.buscar(1, p));
        assert(p.name() == "A");
    }

    /** @brief remover apaga só o pasto indicado e mantém a ordem dos demais. */
    static void remover() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_pasto_remover"));
        MapeadorPasto repo(conexao);
        repo.inserir(dados("A"), 1);
        repo.inserir(dados("B"), 1);
        repo.inserir(dados("C"), 1);

        // remove o do meio: não pode ser confundido com o primeiro nem com o último
        assert(repo.remover(2));
        assert(linhasNoBanco(repo) == 2);

        Pasto p;
        assert(!repo.buscar(2, p));

        std::vector<Pasto> restantes = repo.listar(1);
        assert(restantes.size() == 2);
        assert(restantes[0].name() == "A");
        assert(restantes[1].name() == "C");
    }

    /** @brief remover de um pasto que não existe devolve false e não muda nada. */
    static void removerInexistente() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_pasto_remover_inexistente"));
        MapeadorPasto repo(conexao);
        repo.inserir(dados("A"), 1);

        assert(!repo.remover(42));
        assert(linhasNoBanco(repo) == 1);

        assert(repo.remover(1));
        assert(!repo.remover(1));   // já foi removido
        assert(linhasNoBanco(repo) == 0);
    }

    /** @brief Nome duplicado: existeNome acusa o mesmo nome na mesma fazenda, e só nela. */
    static void nomeDuplicado() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_pasto_nome"));
        MapeadorPasto repo(conexao);
        Pasto fundo = repo.inserir(dados("Pasto Fundo"), 1);

        assert(repo.existeNome(1, "Pasto Fundo"));     // mesmo nome, mesma fazenda
        assert(!repo.existeNome(1, "Outro"));          // nome diferente
        assert(!repo.existeNome(2, "Pasto Fundo"));    // mesmo nome, outra fazenda
        assert(!repo.existeNome(1, "pasto fundo"));    // diferencia maiúsculas de minúsculas
        assert(!repo.existeNome(1, "Pasto Fundo", fundo.id()));   // o próprio pasto é ignorado na edição
    }

    /** @brief registrarContagem marca só o pasto indicado; um pasto novo não tem contagens. */
    static void contagens() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_pasto_contagens"));
        MapeadorPasto repo(conexao);
        repo.inserir(dados("A"), 1);
        repo.inserir(dados("B"), 1);

        assert(!repo.temContagens(1));
        assert(!repo.temContagens(2));

        repo.registrarContagem(1);
        assert(repo.temContagens(1));
        assert(!repo.temContagens(2));
        assert(!repo.temContagens(42));   // pasto que não existe

        repo.registrarContagem(1);        // repetir não muda nada
        assert(repo.temContagens(1));
    }

    /** @brief Textos com aspas, acentos e SQL dentro são gravados e lidos sem alteração. */
    static void textosEspeciais() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_pasto_textos"));
        MapeadorPasto repo(conexao);
        const std::string nome = "Pasto d'Água \"Grande\"; DROP TABLE pasto;--";
        repo.inserir(DadosPasto(nome, "Região do Açude", 10), 1);

        Pasto p;
        assert(repo.buscar(1, p));
        assert(p.name() == nome);
        assert(p.location() == "Região do Açude");
        assert(repo.existeNome(1, nome));
        assert(linhasNoBanco(repo) == 1);
    }

    /** @brief Fechar e reabrir o arquivo mantém pastos, dados e marcação de contagem. */
    static void reabrirMantemOsDados() {
        const std::string caminho = bancoTemporario("mapeador_pasto_reabrir");
        {
            ConexaoSQLite conexao(caminho);
            MapeadorPasto repo(conexao);
            repo.inserir(DadosPasto("Pasto Fundo", "Divisa Norte", 200), 1);
            repo.inserir(dados("Brejo"), 2);
            repo.inserir(dados("Morro"), 1);
            repo.atualizar(3, DadosPasto("Morro Alto", "Serra", 80));
            repo.registrarContagem(1);
        }

        ConexaoSQLite conexao(caminho);
        MapeadorPasto repo(conexao);

        std::vector<Pasto> fazenda1 = repo.listar(1);
        assert(fazenda1.size() == 2);
        assert(fazenda1[0].id() == 1);
        assert(fazenda1[0].name() == "Pasto Fundo");
        assert(fazenda1[0].location() == "Divisa Norte");
        assert(fazenda1[0].capacity() == 200);
        assert(fazenda1[1].id() == 3);
        assert(fazenda1[1].name() == "Morro Alto");

        assert(repo.listar(2).size() == 1);
        assert(repo.temContagens(1));
        assert(!repo.temContagens(3));
        assert(repo.existeNome(1, "Morro Alto"));
    }

    /** @brief Depois de reabrir, os ids continuam de onde pararam e um id removido não é reaproveitado. */
    static void idsContinuamDepoisDeReabrir() {
        const std::string caminho = bancoTemporario("mapeador_pasto_ids_reabrir");
        {
            ConexaoSQLite conexao(caminho);
            MapeadorPasto repo(conexao);
            repo.inserir(dados("A"), 1);
            repo.inserir(dados("B"), 1);
            assert(repo.remover(2));   // o último id foi usado e apagado
        }

        ConexaoSQLite conexao(caminho);
        MapeadorPasto repo(conexao);
        assert(repo.inserir(dados("C"), 1).id() == 3);
        assert(repo.inserir(dados("D"), 1).id() == 4);
    }

    /** @brief Dois mapeadores sobre a mesma conexão enxergam os mesmos pastos. */
    static void mapeadoresCompartilhamAConexao() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_pasto_compartilhado"));
        MapeadorPasto escrita(conexao);
        MapeadorPasto leitura(conexao);

        escrita.inserir(dados("A"), 1);
        Pasto p;
        assert(leitura.buscar(1, p));
        assert(p.name() == "A");
    }

    /** @brief Em um arquivo novo, a conexão cria o arquivo e as tabelas pasto e registro. */
    static void esquemaCriadoEmArquivoNovo() {
        const std::string caminho = bancoTemporario("mapeador_pasto_esquema");
        {
            std::ifstream antes(caminho.c_str());
            assert(!antes.good());   // o arquivo ainda não existe
        }
        {
            ConexaoSQLite conexao(caminho);
            for (const char* tabela : {"pasto", "registro"}) {
                ComandoSQLite comando(conexao, "SELECT 1 FROM sqlite_master WHERE type = 'table' AND name = ?");
                comando.vincular(1, std::string(tabela));
                assert(comando.proximo());
            }
        }
        std::ifstream depois(caminho.c_str());
        assert(depois.good());       // o arquivo foi criado

        // reabrir um arquivo que já tem o esquema não dá erro nem apaga dados
        ConexaoSQLite conexao(caminho);
        MapeadorPasto repo(conexao);
        repo.inserir(dados("A"), 1);
        ConexaoSQLite outra(caminho);
        MapeadorPasto outroRepo(outra);
        assert(outroRepo.listar(1).size() == 1);
    }

    /** @brief Abrir um caminho impossível lança runtime_error em vez de derrubar o programa. */
    static void caminhoInvalido() {
        bool lancou = false;
        try {
            ConexaoSQLite conexao("bin/pasta_que_nao_existe/banco.db");
        } catch (const std::runtime_error&) {
            lancou = true;
        }
        assert(lancou);
    }
};

/**
 * @brief Executa o teste unitário de MapeadorPasto.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: MAPEADOR PASTO =====" << std::endl;
    TesteMapeadorPasto::inserir();
    TesteMapeadorPasto::idsSequenciais();
    TesteMapeadorPasto::buscarExistente();
    TesteMapeadorPasto::buscarInexistente();
    TesteMapeadorPasto::listarPorPropriedade();
    TesteMapeadorPasto::atualizar();
    TesteMapeadorPasto::atualizarInexistente();
    TesteMapeadorPasto::remover();
    TesteMapeadorPasto::removerInexistente();
    TesteMapeadorPasto::nomeDuplicado();
    TesteMapeadorPasto::contagens();
    TesteMapeadorPasto::textosEspeciais();
    TesteMapeadorPasto::reabrirMantemOsDados();
    TesteMapeadorPasto::idsContinuamDepoisDeReabrir();
    TesteMapeadorPasto::mapeadoresCompartilhamAConexao();
    TesteMapeadorPasto::esquemaCriadoEmArquivoNovo();
    TesteMapeadorPasto::caminhoInvalido();
    std::cout << "  test_unit_mapeador_pasto: OK" << std::endl;
    std::cout << "==========================================" << std::endl;
    return 0;
}
