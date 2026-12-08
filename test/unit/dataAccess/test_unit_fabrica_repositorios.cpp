/**
 * @file test_unit_fabrica_repositorios.cpp
 * @brief Teste unitário das fábricas de repositórios (IFabricaRepositorios).
 *
 * Cobre FabricaRepositoriosMemoria, FabricaRepositoriosSQLite e as funções
 * @c extern "C" de entrada do componente dataAccess. As fábricas são usadas só
 * pela interface IFabricaRepositorios, como o resto do programa fará. A classe
 * TesteFabricaRepositorios é @c friend de FabricaRepositoriosSQLite. Cada teste
 * com arquivo usa um arquivo temporário novo (BancoTemporario.hpp).
 * Compile com `make compile-test-unit-fabrica-repositorios` e execute com
 * `make run-test-unit-fabrica-repositorios`.
 */
#include <cassert>
#include <iostream>
#include <memory>
#include <string>
#include <typeinfo>
#include "BancoTemporario.hpp"
#include "fabrica/EntradaDataAccess.hpp"
#include "fabrica/FabricaRepositoriosMemoria.hpp"
#include "fabrica/FabricaRepositoriosSQLite.hpp"
#include "historico/MapeadorRegistro.hpp"
#include "historico/RepositorioHistorico.hpp"
#include "pasto/MapeadorPasto.hpp"
#include "pasto/RepositorioPastos.hpp"

/** @brief Acesso aos membros privados de FabricaRepositoriosSQLite (declarada @c friend nela). */
class TesteFabricaRepositorios {
private:
    /** @brief Atalho para os dados de um pasto. */
    static DadosPasto dados(const std::string& nome) {
        return DadosPasto(nome, "Local de " + nome, 100);
    }

    /** @brief Momento fixo usado nos registros. */
    static DataHora momento() {
        return DataHora(Data(2026, 10, 6), 9, 0, 0);
    }

public:
    /** @brief A fábrica em memória cria os repositórios em memória, vazios. */
    static void memoriaCriaRepositoriosEmMemoria() {
        FabricaRepositoriosMemoria fabrica;
        IFabricaRepositorios& interface = fabrica;

        std::unique_ptr<IRepositorioPastos> pastos = interface.criarRepositorioPastos();
        std::unique_ptr<IRepositorioHistorico> historico = interface.criarRepositorioHistorico();

        assert(pastos != nullptr && historico != nullptr);
        assert(dynamic_cast<RepositorioPastos*>(pastos.get()) != nullptr);
        assert(dynamic_cast<RepositorioHistorico*>(historico.get()) != nullptr);
        assert(pastos->listar(1).empty());
        assert(historico->listar(1).empty());

        assert(pastos->inserir(dados("A"), 1).id() == 1);
        assert(historico->inserir(momento(), 1, 1, 10, 10, "a.jpg", 1).id() == 1);
    }

    /** @brief Cada chamada da fábrica em memória devolve um repositório novo e independente. */
    static void memoriaDevolveObjetoNovoACadaChamada() {
        FabricaRepositoriosMemoria fabrica;

        std::unique_ptr<IRepositorioPastos> primeiro = fabrica.criarRepositorioPastos();
        std::unique_ptr<IRepositorioPastos> segundo = fabrica.criarRepositorioPastos();
        assert(primeiro.get() != segundo.get());

        primeiro->inserir(dados("A"), 1);
        assert(primeiro->listar(1).size() == 1);
        assert(segundo->listar(1).empty());     // não enxerga os dados do outro

        std::unique_ptr<IRepositorioHistorico> h1 = fabrica.criarRepositorioHistorico();
        std::unique_ptr<IRepositorioHistorico> h2 = fabrica.criarRepositorioHistorico();
        assert(h1.get() != h2.get());
        h1->inserir(momento(), 1, 1, 10, 10, "a.jpg", 1);
        assert(h2->listar(1).empty());
    }

    /** @brief Duas fábricas em memória não compartilham nada (sem Singleton). */
    static void memoriaFabricasIndependentes() {
        FabricaRepositoriosMemoria f1;
        FabricaRepositoriosMemoria f2;
        std::unique_ptr<IRepositorioPastos> p1 = f1.criarRepositorioPastos();
        std::unique_ptr<IRepositorioPastos> p2 = f2.criarRepositorioPastos();

        p1->inserir(dados("A"), 1);
        assert(p2->listar(1).empty());
        assert(p2->inserir(dados("A"), 1).id() == 1);   // numeração própria
    }

    /** @brief A fábrica SQLite cria os mapeadores, vazios, e cria o arquivo do banco. */
    static void sqliteCriaMapeadores() {
        FabricaRepositoriosSQLite fabrica(bancoTemporario("fabrica_mapeadores"));
        IFabricaRepositorios& interface = fabrica;

        std::unique_ptr<IRepositorioPastos> pastos = interface.criarRepositorioPastos();
        std::unique_ptr<IRepositorioHistorico> historico = interface.criarRepositorioHistorico();

        assert(pastos != nullptr && historico != nullptr);
        assert(dynamic_cast<MapeadorPasto*>(pastos.get()) != nullptr);
        assert(dynamic_cast<MapeadorRegistro*>(historico.get()) != nullptr);
        assert(pastos->listar(1).empty());
        assert(historico->listar(1).empty());
    }

    /** @brief Os repositórios criados por uma fábrica SQLite usam a mesma conexão e enxergam os mesmos dados. */
    static void sqliteRepositoriosCompartilhamOBanco() {
        FabricaRepositoriosSQLite fabrica(bancoTemporario("fabrica_compartilhado"));
        std::unique_ptr<IRepositorioPastos> escrita = fabrica.criarRepositorioPastos();
        std::unique_ptr<IRepositorioPastos> leitura = fabrica.criarRepositorioPastos();
        assert(escrita.get() != leitura.get());     // cada chamada devolve um objeto novo

        Pasto fundo = escrita->inserir(dados("Fundo"), 1);
        Pasto lido;
        assert(leitura->buscar(fundo.id(), lido));
        assert(lido.name() == "Fundo");

        // os dois mapeadores usam a conexão da fábrica
        MapeadorPasto* m1 = dynamic_cast<MapeadorPasto*>(escrita.get());
        MapeadorPasto* m2 = dynamic_cast<MapeadorPasto*>(leitura.get());
        assert(m1 != nullptr && m2 != nullptr);
        assert(&m1->conexao == &fabrica.conexao);
        assert(&m2->conexao == &fabrica.conexao);

        std::unique_ptr<IRepositorioHistorico> historico = fabrica.criarRepositorioHistorico();
        MapeadorRegistro* mr = dynamic_cast<MapeadorRegistro*>(historico.get());
        assert(mr != nullptr && &mr->conexao == &fabrica.conexao);
    }

    /** @brief Os dados gravados por uma fábrica SQLite aparecem em outra fábrica aberta depois, no mesmo arquivo. */
    static void sqlitePersisteEntreFabricas() {
        const std::string caminho = bancoTemporario("fabrica_persistencia");
        {
            FabricaRepositoriosSQLite fabrica(caminho);
            std::unique_ptr<IRepositorioPastos> pastos = fabrica.criarRepositorioPastos();
            std::unique_ptr<IRepositorioHistorico> historico = fabrica.criarRepositorioHistorico();
            pastos->inserir(dados("Fundo"), 1);
            pastos->registrarContagem(1);
            historico->inserir(momento(), 5, 1, 90, 95, "foto.jpg", 1);
        }   // os repositórios morrem antes da fábrica, que fecha o banco

        FabricaRepositoriosSQLite fabrica(caminho);
        std::unique_ptr<IRepositorioPastos> pastos = fabrica.criarRepositorioPastos();
        std::unique_ptr<IRepositorioHistorico> historico = fabrica.criarRepositorioHistorico();

        assert(pastos->listar(1).size() == 1);
        assert(pastos->temContagens(1));
        assert(historico->listar(1).size() == 1);
        assert(historico->listar(1)[0].confirmedTotal() == 95);
        assert(pastos->inserir(dados("Brejo"), 1).id() == 2);   // a numeração continua
    }

    /** @brief Abrir um caminho impossível na fábrica SQLite lança runtime_error. */
    static void sqliteCaminhoInvalido() {
        bool lancou = false;
        try {
            FabricaRepositoriosSQLite fabrica("bin/pasta_que_nao_existe/banco.db");
        } catch (const std::runtime_error&) {
            lancou = true;
        }
        assert(lancou);
    }

    /** @brief A função de entrada sem caminho (ou com caminho vazio) devolve a fábrica em memória. */
    static void entradaSemCaminhoDevolveMemoria() {
        IFabricaRepositorios* sem = bovicount_dataaccess_criar_fabrica(nullptr);
        IFabricaRepositorios* vazio = bovicount_dataaccess_criar_fabrica("");
        assert(sem != nullptr && vazio != nullptr);
        assert(dynamic_cast<FabricaRepositoriosMemoria*>(sem) != nullptr);
        assert(dynamic_cast<FabricaRepositoriosMemoria*>(vazio) != nullptr);

        {
            std::unique_ptr<IRepositorioPastos> pastos = sem->criarRepositorioPastos();
            assert(pastos->inserir(dados("A"), 1).id() == 1);
        }
        bovicount_dataaccess_destruir_fabrica(sem);
        bovicount_dataaccess_destruir_fabrica(vazio);
    }

    /** @brief A função de entrada com caminho devolve a fábrica SQLite, que grava no arquivo. */
    static void entradaComCaminhoDevolveSQLite() {
        const std::string caminho = bancoTemporario("fabrica_entrada");
        IFabricaRepositorios* fabrica = bovicount_dataaccess_criar_fabrica(caminho.c_str());
        assert(fabrica != nullptr);
        assert(dynamic_cast<FabricaRepositoriosSQLite*>(fabrica) != nullptr);
        {
            std::unique_ptr<IRepositorioPastos> pastos = fabrica->criarRepositorioPastos();
            pastos->inserir(dados("A"), 1);
        }
        bovicount_dataaccess_destruir_fabrica(fabrica);

        IFabricaRepositorios* outra = bovicount_dataaccess_criar_fabrica(caminho.c_str());
        assert(outra != nullptr);
        {
            std::unique_ptr<IRepositorioPastos> pastos = outra->criarRepositorioPastos();
            assert(pastos->listar(1).size() == 1);
        }
        bovicount_dataaccess_destruir_fabrica(outra);
    }

    /** @brief A função de entrada devolve nullptr, sem lançar exceção, se o banco não abrir. */
    static void entradaComCaminhoInvalidoDevolveNulo() {
        assert(bovicount_dataaccess_criar_fabrica("bin/pasta_que_nao_existe/banco.db") == nullptr);
    }

    /** @brief Destruir um ponteiro nulo é permitido e não faz nada. */
    static void destruirNuloEPermitido() {
        bovicount_dataaccess_destruir_fabrica(nullptr);
    }
};

/**
 * @brief Executa o teste unitário das fábricas de repositórios.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: FABRICA REPOSITORIOS =====" << std::endl;
    TesteFabricaRepositorios::memoriaCriaRepositoriosEmMemoria();
    TesteFabricaRepositorios::memoriaDevolveObjetoNovoACadaChamada();
    TesteFabricaRepositorios::memoriaFabricasIndependentes();
    TesteFabricaRepositorios::sqliteCriaMapeadores();
    TesteFabricaRepositorios::sqliteRepositoriosCompartilhamOBanco();
    TesteFabricaRepositorios::sqlitePersisteEntreFabricas();
    TesteFabricaRepositorios::sqliteCaminhoInvalido();
    TesteFabricaRepositorios::entradaSemCaminhoDevolveMemoria();
    TesteFabricaRepositorios::entradaComCaminhoDevolveSQLite();
    TesteFabricaRepositorios::entradaComCaminhoInvalidoDevolveNulo();
    TesteFabricaRepositorios::destruirNuloEPermitido();
    std::cout << "  test_unit_fabrica_repositorios: OK" << std::endl;
    std::cout << "================================================" << std::endl;
    return 0;
}
