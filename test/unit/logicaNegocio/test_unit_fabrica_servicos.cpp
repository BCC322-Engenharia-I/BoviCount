/**
 * @file test_unit_fabrica_servicos.cpp
 * @brief Teste unitário da FabricaServicos e das funções de entrada da logicaNegocio.
 *
 * Usa repositórios em memória locais e um motor simulado escrito neste arquivo. A
 * contagem usa um arquivo só com cabeçalho PNG, criado na pasta temporária.
 * Compile com `make compile-test-unit-fabrica-servicos` e execute com
 * `make run-test-unit-fabrica-servicos`.
 */
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include "fabrica/EntradaLogicaNegocio.hpp"
#include "fabrica/FabricaServicos.hpp"
#include "historico/RepositorioHistorico.hpp"
#include "pasto/RepositorioPastos.hpp"

/** @brief Motor de apoio: sempre detecta um animal. */
class MotorDeUm : public contagem_gado::MotorVisao {
public:
    int chamadas = 0; ///< Quantas vezes detect() foi chamado.

    bool detect(const Imagem& imagem, Contagem& contagem) override {
        ++chamadas;
        Colecao<Retangulo> caixas;
        caixas.add(Retangulo(0, 0, 10, 10));
        contagem = Contagem(imagem, caixas, 0.5);
        return true;
    }
};

/** @brief Cria um PNG de 100x100 só com o cabeçalho e devolve o caminho. */
static std::string criarFoto() {
    const std::string caminho =
        (std::filesystem::temp_directory_path() / "bovicount_test_fabrica_servicos.png").string();
    const unsigned char bytes[] = {137, 80, 78, 71, 13, 10, 26, 10, 0, 0, 0, 13, 'I', 'H', 'D', 'R',
                                   0, 0, 0, 100, 0, 0, 0, 100, 8, 2, 0, 0, 0, 0, 0, 0, 0};
    std::ofstream saida(caminho, std::ios::binary);
    saida.write(reinterpret_cast<const char*>(bytes), sizeof(bytes));
    return caminho;
}

/** @brief Testes da FabricaServicos (declarada @c friend em FabricaServicos). */
class TesteFabricaServicos {
public:
    /** @brief O construtor guarda os objetos injetados. */
    static void construtor() {
        RepositorioPastos pastos;
        RepositorioHistorico historico;
        MotorDeUm motor;
        FabricaServicos fabrica(pastos, historico, motor);

        assert(&fabrica.repositorioPastos == &pastos);
        assert(&fabrica.repositorioHistorico == &historico);
        assert(&fabrica.motor == &motor);
        assert(motor.chamadas == 0);
    }

    /** @brief Os serviços criados usam os repositórios e o motor injetados. */
    static void compartilhaDependencias() {
        RepositorioPastos pastos;
        RepositorioHistorico historico;
        MotorDeUm motor;
        FabricaServicos concreta(pastos, historico, motor);
        IFabricaServicos& fabrica = concreta;
        const Sessao gestor(Usuario(1, "Gestor", 1));

        auto servicoPastos = fabrica.criarServicoPastos(gestor);
        auto outroServicoPastos = fabrica.criarServicoPastos(gestor);
        Pasto p;
        assert(servicoPastos->create(DadosPasto("Fundo", "Norte", 200), p));
        assert(pastos.listar(1).size() == 1);
        assert(outroServicoPastos->query(FiltroPasto()).size() == 1);

        Contagem contagem;
        assert(fabrica.criarServicoContagem(gestor)->countByImage(Imagem(criarFoto()), contagem));
        assert(motor.chamadas == 1 && contagem.total() == 1);

        Registro r;
        assert(fabrica.criarServicoHistorico(gestor)->save(contagem, p.id(), 1, r));
        assert(historico.listar(1).size() == 1);
        assert(pastos.temContagens(p.id()));
        assert(!outroServicoPastos->remove(p.id()));
    }

    /** @brief Cada chamada devolve um objeto novo. */
    static void objetoNovoACadaChamada() {
        RepositorioPastos pastos;
        RepositorioHistorico historico;
        MotorDeUm motor;
        FabricaServicos fabrica(pastos, historico, motor);
        const Sessao gestor(Usuario(1, "Gestor", 1));

        auto p1 = fabrica.criarServicoPastos(gestor);
        auto p2 = fabrica.criarServicoPastos(gestor);
        auto h1 = fabrica.criarServicoHistorico(gestor);
        auto h2 = fabrica.criarServicoHistorico(gestor);
        auto c1 = fabrica.criarServicoContagem(gestor);
        auto c2 = fabrica.criarServicoContagem(gestor);
        assert(p1.get() != p2.get() && h1.get() != h2.get() && c1.get() != c2.get());
    }

    /** @brief Cada serviço respeita o papel e a fazenda da sessão com que foi criado. */
    static void respeitaSessao() {
        RepositorioPastos pastos;
        RepositorioHistorico historico;
        MotorDeUm motor;
        FabricaServicos fabrica(pastos, historico, motor);
        historico.inserir(DataHora(Data(2026, 10, 6), 9, 0, 0), 5, 1, 1, 1, "a.png", 1);
        const FiltroHistorico outubro(Data(2026, 10, 1), Data(2026, 10, 31));

        Pasto p;
        const Sessao funcionario(Usuario(5, "Funcionário", 1));
        assert(!fabrica.criarServicoPastos(funcionario)->create(DadosPasto("A", "B", 1), p));
        assert(fabrica.criarServicoHistorico(funcionario)->query(outubro).size() == 0);
        assert(fabrica.criarServicoHistorico(Sessao(Usuario(1, "Gestor", 1)))->query(outubro).size() == 1);
        assert(fabrica.criarServicoHistorico(Sessao(Usuario(9, "Gestor", 2)))->query(outubro).size() == 0);

        Contagem contagem;
        const Sessao visitante(Usuario(7, "Visitante", 1));
        assert(!fabrica.criarServicoContagem(visitante)->countByImage(Imagem(criarFoto()), contagem));
        assert(motor.chamadas == 0);
    }

    /** @brief As funções de entrada criam e destroem a fábrica; ponteiro nulo é recusado. */
    static void funcoesDeEntrada() {
        RepositorioPastos pastos;
        RepositorioHistorico historico;
        MotorDeUm motor;

        assert(bovicount_logicanegocio_criar_fabrica(nullptr, &historico, &motor) == nullptr);
        assert(bovicount_logicanegocio_criar_fabrica(&pastos, nullptr, &motor) == nullptr);
        assert(bovicount_logicanegocio_criar_fabrica(&pastos, &historico, nullptr) == nullptr);

        IFabricaServicos* fabrica = bovicount_logicanegocio_criar_fabrica(&pastos, &historico, &motor);
        assert(dynamic_cast<FabricaServicos*>(fabrica) != nullptr);
        bovicount_logicanegocio_destruir_fabrica(fabrica);
        bovicount_logicanegocio_destruir_fabrica(nullptr);
    }
};

/**
 * @brief Executa o teste unitário da FabricaServicos.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: FABRICA SERVICOS =====" << std::endl;
    TesteFabricaServicos::construtor();
    TesteFabricaServicos::compartilhaDependencias();
    TesteFabricaServicos::objetoNovoACadaChamada();
    TesteFabricaServicos::respeitaSessao();
    TesteFabricaServicos::funcoesDeEntrada();
    std::error_code erro;
    std::filesystem::remove(std::filesystem::temp_directory_path() / "bovicount_test_fabrica_servicos.png", erro);
    std::cout << "  test_unit_fabrica_servicos: OK" << std::endl;
    std::cout << "============================================" << std::endl;
    return 0;
}
