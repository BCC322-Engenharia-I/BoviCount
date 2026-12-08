/**
 * @file test_unit_mapeador_registro.cpp
 * @brief Teste unitário da classe MapeadorRegistro (histórico em SQLite).
 *
 * Repete os casos do teste do RepositorioHistorico (em memória), que valem para
 * qualquer IRepositorioHistorico, e acrescenta o que só o arquivo faz: fechar e
 * reabrir mantém os registros (inclusive data e hora), a numeração continua de
 * onde parou e o esquema é criado em um arquivo novo. Cada teste usa um arquivo
 * temporário novo (BancoTemporario.hpp). A classe TesteMapeadorRegistro é
 * @c friend de MapeadorRegistro.
 * Compile com `make compile-test-unit-mapeador-registro` e execute com
 * `make run-test-unit-mapeador-registro`.
 */
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "BancoTemporario.hpp"
#include "historico/MapeadorRegistro.hpp"
#include "sqlite/ComandoSQLite.hpp"
#include "sqlite/ConexaoSQLite.hpp"

/** @brief Acesso aos membros privados de MapeadorRegistro (declarada @c friend em MapeadorRegistro). */
class TesteMapeadorRegistro {
private:
    /** @brief Atalho para um momento em outubro de 2026. */
    static DataHora momento(int dia, int hora = 8) {
        return DataHora(Data(2026, 10, dia), hora, 0, 0);
    }

    /** @brief Conta as linhas da tabela registro, direto no banco. */
    static int linhasNoBanco(const MapeadorRegistro& mapeador) {
        ComandoSQLite comando(mapeador.conexao, "SELECT COUNT(*) FROM registro");
        assert(comando.proximo());
        return comando.inteiro(0);
    }

public:
    /** @brief inserir guarda o registro com a fazenda e devolve o registro com o id gerado. */
    static void inserir() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_registro_inserir"));
        MapeadorRegistro repo(conexao);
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

        assert(linhasNoBanco(repo) == 1);

        // o que foi lido do banco é igual ao que foi devolvido
        std::vector<Registro> lidos = repo.listar(3);
        assert(lidos.size() == 1);
        assert(lidos[0].id() == 1);
        assert(lidos[0].dateTime().date() == Data(2026, 10, 6));
        assert(lidos[0].dateTime().hour() == 14);
        assert(lidos[0].dateTime().minute() == 30);
        assert(lidos[0].dateTime().second() == 5);
        assert(lidos[0].operatorId() == 5);
        assert(lidos[0].pastureId() == 2);
        assert(lidos[0].automaticTotal() == 180);
        assert(lidos[0].confirmedTotal() == 200);
        assert(lidos[0].imagePath() == "foto.jpg");
    }

    /** @brief Os ids são sequenciais a partir de 1, mesmo entre fazendas diferentes. */
    static void idsSequenciais() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_registro_ids"));
        MapeadorRegistro repo(conexao);
        assert(repo.inserir(momento(1), 1, 1, 10, 10, "a.jpg", 1).id() == 1);
        assert(repo.inserir(momento(2), 1, 1, 10, 10, "b.jpg", 2).id() == 2);
        assert(repo.inserir(momento(3), 1, 1, 10, 10, "c.jpg", 1).id() == 3);
    }

    /** @brief listar devolve só os registros da fazenda pedida. */
    static void listarFiltraPorPropriedade() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_registro_listar"));
        MapeadorRegistro repo(conexao);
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
        ConexaoSQLite conexao(bancoTemporario("mapeador_registro_ordem"));
        MapeadorRegistro repo(conexao);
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
        ConexaoSQLite conexao(bancoTemporario("mapeador_registro_remover"));
        MapeadorRegistro repo(conexao);
        repo.inserir(momento(1), 1, 1, 10, 10, "a.jpg", 1);   // id 1
        repo.inserir(momento(2), 1, 1, 10, 10, "b.jpg", 2);   // id 2
        repo.inserir(momento(3), 1, 1, 10, 10, "c.jpg", 1);   // id 3

        // remove o do meio: não pode ser confundido com o primeiro nem com o último
        assert(repo.remover(2));
        assert(linhasNoBanco(repo) == 2);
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
        ConexaoSQLite conexao(bancoTemporario("mapeador_registro_remover_inexistente"));
        MapeadorRegistro repo(conexao);
        repo.inserir(momento(1), 1, 1, 10, 10, "a.jpg", 1);

        assert(!repo.remover(42));
        assert(linhasNoBanco(repo) == 1);

        assert(repo.remover(1));
        assert(!repo.remover(1));   // já foi removido
        assert(linhasNoBanco(repo) == 0);
    }

    /** @brief A data e a hora são gravadas e lidas sem perder nenhum campo, inclusive nos limites. */
    static void dataHoraIntegra() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_registro_data_hora"));
        MapeadorRegistro repo(conexao);
        repo.inserir(DataHora(Data(2026, 1, 1), 0, 0, 0), 1, 1, 1, 1, "inicio.jpg", 1);
        repo.inserir(DataHora(Data(2026, 12, 31), 23, 59, 59), 1, 1, 1, 1, "fim.jpg", 1);

        std::vector<Registro> lista = repo.listar(1);
        assert(lista.size() == 2);
        assert(lista[0].dateTime().date() == Data(2026, 1, 1));
        assert(lista[0].dateTime().hour() == 0 && lista[0].dateTime().minute() == 0 && lista[0].dateTime().second() == 0);
        assert(lista[1].dateTime().date() == Data(2026, 12, 31));
        assert(lista[1].dateTime().hour() == 23 && lista[1].dateTime().minute() == 59 && lista[1].dateTime().second() == 59);
    }

    /** @brief Caminhos com acentos e aspas são gravados e lidos sem alteração. */
    static void textosEspeciais() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_registro_textos"));
        MapeadorRegistro repo(conexao);
        const std::string caminho = "fotos/Pasto d'Água \"Grande\"/imagem; DROP TABLE registro;--.jpg";
        repo.inserir(momento(1), 1, 1, 10, 10, caminho, 1);

        std::vector<Registro> lista = repo.listar(1);
        assert(lista.size() == 1);
        assert(lista[0].imagePath() == caminho);
        assert(linhasNoBanco(repo) == 1);
    }

    /** @brief Fechar e reabrir o arquivo mantém os registros, com todos os campos. */
    static void reabrirMantemOsDados() {
        const std::string caminho = bancoTemporario("mapeador_registro_reabrir");
        {
            ConexaoSQLite conexao(caminho);
            MapeadorRegistro repo(conexao);
            repo.inserir(DataHora(Data(2026, 10, 6), 14, 30, 5), 5, 2, 180, 200, "foto1.jpg", 1);
            repo.inserir(momento(7), 6, 3, 90, 95, "foto2.jpg", 2);
            repo.inserir(momento(8), 5, 2, 70, 70, "foto3.jpg", 1);
        }

        ConexaoSQLite conexao(caminho);
        MapeadorRegistro repo(conexao);

        std::vector<Registro> fazenda1 = repo.listar(1);
        assert(fazenda1.size() == 2);
        assert(fazenda1[0].id() == 1);
        assert(fazenda1[0].dateTime().date() == Data(2026, 10, 6));
        assert(fazenda1[0].dateTime().hour() == 14);
        assert(fazenda1[0].dateTime().minute() == 30);
        assert(fazenda1[0].dateTime().second() == 5);
        assert(fazenda1[0].operatorId() == 5);
        assert(fazenda1[0].pastureId() == 2);
        assert(fazenda1[0].automaticTotal() == 180);
        assert(fazenda1[0].confirmedTotal() == 200);
        assert(fazenda1[0].imagePath() == "foto1.jpg");
        assert(fazenda1[1].id() == 3);
        assert(fazenda1[1].imagePath() == "foto3.jpg");

        std::vector<Registro> fazenda2 = repo.listar(2);
        assert(fazenda2.size() == 1);
        assert(fazenda2[0].id() == 2);
        assert(fazenda2[0].operatorId() == 6);
    }

    /** @brief Depois de reabrir, a numeração continua de onde parou e um id removido não é reaproveitado. */
    static void idsContinuamDepoisDeReabrir() {
        const std::string caminho = bancoTemporario("mapeador_registro_ids_reabrir");
        {
            ConexaoSQLite conexao(caminho);
            MapeadorRegistro repo(conexao);
            repo.inserir(momento(1), 1, 1, 10, 10, "a.jpg", 1);
            repo.inserir(momento(2), 1, 1, 10, 10, "b.jpg", 1);
            assert(repo.remover(2));   // o último id foi usado e apagado
        }

        ConexaoSQLite conexao(caminho);
        MapeadorRegistro repo(conexao);
        assert(repo.inserir(momento(3), 1, 1, 10, 10, "c.jpg", 1).id() == 3);
        assert(repo.inserir(momento(4), 1, 1, 10, 10, "d.jpg", 1).id() == 4);
    }

    /** @brief Em um arquivo novo, a conexão cria a tabela registro e ela começa vazia. */
    static void esquemaCriadoEmArquivoNovo() {
        ConexaoSQLite conexao(bancoTemporario("mapeador_registro_esquema"));
        MapeadorRegistro repo(conexao);

        ComandoSQLite comando(conexao, "SELECT 1 FROM sqlite_master WHERE type = 'table' AND name = 'registro'");
        assert(comando.proximo());
        assert(linhasNoBanco(repo) == 0);
        assert(repo.listar(1).empty());
    }
};

/**
 * @brief Executa o teste unitário de MapeadorRegistro.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: MAPEADOR REGISTRO =====" << std::endl;
    TesteMapeadorRegistro::inserir();
    TesteMapeadorRegistro::idsSequenciais();
    TesteMapeadorRegistro::listarFiltraPorPropriedade();
    TesteMapeadorRegistro::listarMantemOrdemDeSalvamento();
    TesteMapeadorRegistro::remover();
    TesteMapeadorRegistro::removerInexistente();
    TesteMapeadorRegistro::dataHoraIntegra();
    TesteMapeadorRegistro::textosEspeciais();
    TesteMapeadorRegistro::reabrirMantemOsDados();
    TesteMapeadorRegistro::idsContinuamDepoisDeReabrir();
    TesteMapeadorRegistro::esquemaCriadoEmArquivoNovo();
    std::cout << "  test_unit_mapeador_registro: OK" << std::endl;
    std::cout << "=============================================" << std::endl;
    return 0;
}
