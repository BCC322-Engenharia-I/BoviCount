/**
 * @file test_unit_servico_historico.cpp
 * @brief Teste unitário do ServicoHistorico com dependências injetadas.
 *
 * O repositório de histórico é um dublê escrito neste arquivo
 * (RepositorioHistoricoFalso, que implementa IRepositorioHistorico) e o de
 * pastos é um RepositorioPastos local; nenhum Singleton participa. Isola as
 * regras de negócio do serviço: permissões, validações do save, desfazer o
 * salvamento quando algo falha, filtros da consulta e taxa de erro.
 * Compile com `make compile-test-unit-servico-historico` e execute com
 * `make run-test-unit-servico-historico`.
 */
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "usuario/Usuario.hpp"
#include "usuario/Sessao.hpp"
#include "pasto/RepositorioPastos.hpp"
#include "historico/IRepositorioHistorico.hpp"
#include "historico/ServicoHistorico.hpp"

/**
 * @brief Dublê de IRepositorioHistorico: guarda os registros em um vector e conta as chamadas.
 */
class RepositorioHistoricoFalso : public IRepositorioHistorico {
public:
    /** @brief Um registro junto com a fazenda a que pertence. */
    struct Entrada {
        Registro registro;  ///< Registro guardado.
        int idPropriedade;  ///< Fazenda dona do registro.
    };

    std::vector<Entrada> entradas; ///< Registros guardados.
    int proximoId;                 ///< Número do próximo registro.
    int insercoes;                 ///< Quantas vezes inserir() foi chamado.
    int remocoes;                  ///< Quantas vezes remover() foi chamado.

    /** @brief Cria o dublê vazio. */
    RepositorioHistoricoFalso() : entradas(), proximoId(1), insercoes(0), remocoes(0) {}

    Registro inserir(const DataHora& dataHora, int idOperador, int idPasto,
                     int totalAutomatico, int totalConfirmado,
                     const std::string& caminhoImagem, int idPropriedade) override {
        ++insercoes;
        Entrada e;
        e.registro = Registro(proximoId++, dataHora, idOperador, idPasto,
                              totalAutomatico, totalConfirmado, caminhoImagem);
        e.idPropriedade = idPropriedade;
        entradas.push_back(e);
        return e.registro;
    }

    std::vector<Registro> listar(int idPropriedade) const override {
        std::vector<Registro> r;
        for (std::size_t i = 0; i < entradas.size(); ++i) {
            if (entradas[i].idPropriedade == idPropriedade) r.push_back(entradas[i].registro);
        }
        return r;
    }

    bool remover(int idRegistro) override {
        ++remocoes;
        for (std::size_t i = 0; i < entradas.size(); ++i) {
            if (entradas[i].registro.id() == idRegistro) {
                entradas.erase(entradas.begin() + i);
                return true;
            }
        }
        return false;
    }
};

/** @brief RepositorioPastos de apoio cuja marcação "com contagens" sempre falha. */
class RepositorioPastosQueFalha : public RepositorioPastos {
public:
    /** @brief Simula uma falha ao marcar o pasto. */
    void registrarContagem(int) override { throw std::runtime_error("falha simulada"); }
};

/** @brief Compara dois números reais com tolerância. */
static bool quase(double a, double b) { return std::fabs(a - b) < 1e-9; }

/**
 * @brief Monta o resultado da análise de uma foto.
 * @param caminho Caminho da foto analisada.
 * @param animais Quantidade de marcações.
 * @return Contagem com a foto, @p animais marcações e 1,5 s de análise.
 */
static Contagem criarContagem(const std::string& caminho, int animais) {
    Colecao<Retangulo> caixas;
    for (int i = 0; i < animais; ++i) {
        caixas.add(Retangulo(i, i, 10, 10));
    }
    return Contagem(Imagem(caminho), caixas, 1.5);
}

/** @brief Grava direto no dublê um registro com data conhecida. */
static void semear(RepositorioHistoricoFalso& repo, int fazenda, const Data& data,
                   int operador, int pasto, int calculado, int confirmado) {
    repo.inserir(DataHora(data, 9, 30, 0), operador, pasto, calculado, confirmado,
                 "marcada.jpg", fazenda);
}

/** @brief Filtro de outubro de 2026 (todos os pastos e funcionários). */
static FiltroHistorico outubro() {
    return FiltroHistorico(Data(2026, 10, 1), Data(2026, 10, 31));
}

/** @brief Filtro amplo que inclui a data de hoje. */
static FiltroHistorico tudo() {
    return FiltroHistorico(Data(2000, 1, 1), Data(2999, 12, 31));
}

// ---------- save ----------

/**
 * @brief DADO um pasto da fazenda 1, QUANDO o Funcionário salva 180 calculados e 200 confirmados,
 *        ENTÃO o repositório recebe o registro completo e o pasto fica marcado "com contagens".
 */
static void testeSalvar() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    Pasto fundo = pastos.inserir(DadosPasto("Pasto Fundo", "Norte", 200), 1);
    ServicoHistorico joao(Sessao(Usuario(5, "Funcionário", 1)), historico, pastos);

    const Data antes = DataHora::agora().date();
    Registro r;
    assert(joao.save(criarContagem("foto.jpg", 180), fundo.id(), 200, r));
    const Data depois = DataHora::agora().date();

    assert(r.id() == 1 && r.operatorId() == 5 && r.pastureId() == fundo.id());
    assert(r.automaticTotal() == 180 && r.confirmedTotal() == 200);
    assert(r.imagePath() == "foto.jpg");
    assert(!(r.dateTime().date() < antes) && !(depois < r.dateTime().date()));

    assert(historico.entradas.size() == 1);
    assert(historico.entradas[0].idPropriedade == 1);
    assert(pastos.temContagens(fundo.id()));
}

/** @brief Gestor e Administrador também salvam; total 0 é válido. */
static void testeSalvarOutrosPapeisEZero() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    Pasto fundo = pastos.inserir(DadosPasto("Pasto Fundo", "Norte", 200), 1);
    ServicoHistorico gestor(Sessao(Usuario(1, "Gestor", 1)), historico, pastos);
    ServicoHistorico admin(Sessao(Usuario(2, "Administrador", 1)), historico, pastos);

    Registro a, b;
    assert(gestor.save(criarContagem("a.png", 10), fundo.id(), 10, a));
    assert(admin.save(criarContagem("b.jpeg", 0), fundo.id(), 0, b));
    assert(a.operatorId() == 1 && b.operatorId() == 2 && a.id() != b.id());
    assert(b.automaticTotal() == 0 && b.confirmedTotal() == 0);
}

/**
 * @brief Todas as recusas do save: nada é inserido, o Registro de saída fica vazio e o
 *        pasto não é marcado.
 */
static void testeSalvarRecusas() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    Pasto fundo = pastos.inserir(DadosPasto("Pasto Fundo", "Norte", 200), 1);
    Pasto alheio = pastos.inserir(DadosPasto("Pasto Alheio", "Longe", 80), 2);
    ServicoHistorico joao(Sessao(Usuario(5, "Funcionário", 1)), historico, pastos);
    ServicoHistorico intruso(Sessao(Usuario(7, "Visitante", 1)), historico, pastos);

    Registro r;
    assert(!joao.save(criarContagem("foto.jpg", 10), 999, 10, r));               // pasto inexistente
    assert(!joao.save(criarContagem("foto.jpg", 10), alheio.id(), 10, r));       // outra fazenda
    assert(!joao.save(Contagem(), fundo.id(), 0, r));                            // sem foto
    assert(!joao.save(criarContagem("   ", 10), fundo.id(), 10, r));             // foto só com espaços
    assert(!joao.save(criarContagem("foto.jpg", 10), fundo.id(), -1, r));        // total negativo
    assert(!intruso.save(criarContagem("foto.jpg", 10), fundo.id(), 10, r));     // papel desconhecido

    assert(r.id() == 0);
    assert(historico.insercoes == 0 && historico.entradas.empty());
    assert(!pastos.temContagens(fundo.id()));
}

/**
 * @brief Se marcar o pasto falhar depois de gravar o registro, o registro é desfeito
 *        e o save devolve false (nada fica salvo pela metade).
 */
static void testeSalvarDesfazSeFalhar() {
    RepositorioHistoricoFalso historico;
    RepositorioPastosQueFalha pastos;
    Pasto fundo = pastos.inserir(DadosPasto("Pasto Fundo", "Norte", 200), 1);
    ServicoHistorico joao(Sessao(Usuario(5, "Funcionário", 1)), historico, pastos);

    Registro r;
    assert(!joao.save(criarContagem("foto.jpg", 10), fundo.id(), 10, r));
    assert(r.id() == 0);
    assert(historico.insercoes == 1 && historico.remocoes == 1);
    assert(historico.entradas.empty());
}

// ---------- query ----------

/** @brief Funcionário e papel desconhecido não consultam o histórico. */
static void testeConsultaSemPermissao() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    semear(historico, 1, Data(2026, 10, 6), 5, 1, 185, 185);
    ServicoHistorico func(Sessao(Usuario(5, "Funcionário", 1)), historico, pastos);
    ServicoHistorico intruso(Sessao(Usuario(7, "Visitante", 1)), historico, pastos);

    assert(func.query(outubro()).size() == 0);
    assert(intruso.query(outubro()).size() == 0);
}

/**
 * @brief Filtros: período com primeiro e último dia incluídos, pasto, funcionário,
 *        combinações e isolamento por fazenda.
 */
static void testeConsultaFiltros() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    semear(historico, 1, Data(2026, 10, 1), 5, 1, 185, 185);   // primeiro dia
    semear(historico, 1, Data(2026, 10, 15), 6, 2, 180, 200);
    semear(historico, 1, Data(2026, 10, 31), 5, 2, 100, 100);  // último dia
    semear(historico, 1, Data(2026, 11, 1), 5, 1, 50, 50);     // depois
    semear(historico, 1, Data(2026, 9, 30), 5, 1, 10, 10);     // antes
    semear(historico, 2, Data(2026, 10, 10), 9, 3, 1, 1);      // outra fazenda

    ServicoHistorico gestor(Sessao(Usuario(1, "Gestor", 1)), historico, pastos);
    ServicoHistorico outra(Sessao(Usuario(9, "Gestor", 2)), historico, pastos);

    assert(gestor.query(outubro()).size() == 3);
    assert(gestor.query(FiltroHistorico(Data(2026, 1, 1), Data(2026, 12, 31))).size() == 5);
    assert(gestor.query(FiltroHistorico(Data(2026, 10, 15), Data(2026, 10, 15))).size() == 1);
    assert(gestor.query(FiltroHistorico(Data(2025, 1, 1), Data(2025, 12, 31))).size() == 0);

    assert(gestor.query(FiltroHistorico(Data(2026, 10, 1), Data(2026, 10, 31), 1)).size() == 1);
    assert(gestor.query(FiltroHistorico(Data(2026, 10, 1), Data(2026, 10, 31), 0, 5)).size() == 2);
    assert(gestor.query(FiltroHistorico(Data(2026, 10, 1), Data(2026, 10, 31), 2, 5)).size() == 1);
    assert(gestor.query(FiltroHistorico(Data(2026, 10, 1), Data(2026, 10, 31), 1, 6)).size() == 0);

    assert(outra.query(outubro()).size() == 1);
    assert(outra.query(outubro()).iterator().next().operatorId() == 9);
}

/** @brief A consulta devolve os registros na ordem em que foram salvos. */
static void testeConsultaOrdem() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    semear(historico, 1, Data(2026, 10, 20), 5, 1, 1, 1);
    semear(historico, 1, Data(2026, 10, 5), 5, 1, 2, 2);
    ServicoHistorico gestor(Sessao(Usuario(1, "Gestor", 1)), historico, pastos);

    Iterador<Registro> it = gestor.query(outubro()).iterator();
    assert(it.next().automaticTotal() == 1);
    assert(it.next().automaticTotal() == 2);
    assert(!it.hasNext());
}

// ---------- errorRate ----------

/** @brief 185/185 e 180/200 dão erro médio de 5%. */
static void testeErroPrincipal() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    semear(historico, 1, Data(2026, 10, 6), 5, 1, 185, 185);
    semear(historico, 1, Data(2026, 10, 20), 5, 1, 180, 200);
    ServicoHistorico gestor(Sessao(Usuario(1, "Gestor", 1)), historico, pastos);
    ServicoHistorico admin(Sessao(Usuario(2, "Administrador", 1)), historico, pastos);

    double taxa = -1.0;
    assert(gestor.errorRate(outubro(), taxa));
    assert(quase(taxa, 5.0));
    taxa = -1.0;
    assert(admin.errorRate(outubro(), taxa));
    assert(quase(taxa, 5.0));
}

/** @brief A diferença conta nos dois sentidos: 220/200 e 180/200 dão 10% cada. */
static void testeErroDiferencaAbsoluta() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    semear(historico, 1, Data(2026, 10, 1), 5, 1, 220, 200);
    semear(historico, 1, Data(2026, 10, 2), 5, 1, 180, 200);
    ServicoHistorico gestor(Sessao(Usuario(1, "Gestor", 1)), historico, pastos);

    double taxa = 0.0;
    assert(gestor.errorRate(outubro(), taxa));
    assert(quase(taxa, 10.0));
}

/**
 * @brief Contagens com confirmado 0 ficam fora do cálculo (mas aparecem em query); se só
 *        houver essas, não há o que medir e a taxa não é alterada.
 */
static void testeErroIgnoraConfirmadoZero() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    semear(historico, 1, Data(2026, 10, 1), 5, 1, 3, 0);
    semear(historico, 1, Data(2026, 10, 2), 5, 1, 180, 200);
    ServicoHistorico gestor(Sessao(Usuario(1, "Gestor", 1)), historico, pastos);

    double taxa = 0.0;
    assert(gestor.errorRate(outubro(), taxa));
    assert(quase(taxa, 10.0));
    assert(gestor.query(outubro()).size() == 2);

    RepositorioHistoricoFalso soZeros;
    semear(soZeros, 1, Data(2026, 10, 1), 5, 1, 0, 0);
    ServicoHistorico outro(Sessao(Usuario(1, "Gestor", 1)), soZeros, pastos);
    double intacta = -1.0;
    assert(!outro.errorRate(outubro(), intacta));
    assert(quase(intacta, -1.0));
}

/** @brief Sem contagens, sem permissão ou papel desconhecido: false e a taxa não muda. */
static void testeErroRecusas() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    ServicoHistorico gestor(Sessao(Usuario(1, "Gestor", 1)), historico, pastos);
    ServicoHistorico func(Sessao(Usuario(5, "Funcionário", 1)), historico, pastos);
    ServicoHistorico intruso(Sessao(Usuario(7, "Visitante", 1)), historico, pastos);

    double taxa = -1.0;
    assert(!gestor.errorRate(outubro(), taxa));             // sem contagens
    semear(historico, 1, Data(2026, 10, 1), 5, 1, 185, 185);
    assert(!func.errorRate(outubro(), taxa));               // sem permissão
    assert(!intruso.errorRate(outubro(), taxa));            // papel desconhecido
    assert(quase(taxa, -1.0));
}

/** @brief O erro respeita o mesmo filtro da consulta e só a fazenda do usuário. */
static void testeErroRespeitaFiltroEFazenda() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    semear(historico, 1, Data(2026, 10, 1), 5, 1, 185, 185);   // 0%
    semear(historico, 1, Data(2026, 10, 2), 6, 2, 180, 200);   // 10%
    semear(historico, 2, Data(2026, 10, 3), 9, 3, 50, 100);    // 50%, outra fazenda
    ServicoHistorico gestor(Sessao(Usuario(1, "Gestor", 1)), historico, pastos);

    double taxa = 0.0;
    assert(gestor.errorRate(outubro(), taxa) && quase(taxa, 5.0));
    assert(gestor.errorRate(FiltroHistorico(Data(2026, 10, 1), Data(2026, 10, 31), 2), taxa));
    assert(quase(taxa, 10.0));
    assert(gestor.errorRate(FiltroHistorico(Data(2026, 10, 1), Data(2026, 10, 31), 0, 5), taxa));
    assert(quase(taxa, 0.0));
    assert(!gestor.errorRate(FiltroHistorico(Data(2026, 10, 1), Data(2026, 10, 31), 0, 9), taxa));
}

/** @brief O serviço funciona pela interface IServicoHistorico, usando só os repositórios injetados. */
static void testePolimorfismoEInjecao() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    Pasto fundo = pastos.inserir(DadosPasto("Pasto Fundo", "Norte", 200), 1);
    ServicoHistorico concreto(Sessao(Usuario(1, "Gestor", 1)), historico, pastos);
    IServicoHistorico& servico = concreto;

    Registro r;
    assert(servico.save(criarContagem("a.jpg", 180), fundo.id(), 200, r));
    assert(historico.entradas.size() == 1);
    assert(servico.query(tudo()).size() == 1);
    double taxa = 0.0;
    assert(servico.errorRate(tudo(), taxa) && quase(taxa, 10.0));

    Consulta<Registro, FiltroHistorico>& consulta = concreto;
    assert(consulta.query(tudo()).size() == 1);
}

/** @brief Regra de apoio: o período não pode passar de um ano civil para outro. */
class RegraMesmoAno : public Regra<FiltroHistorico> {
public:
    mutable int consultas = 0; ///< Quantas vezes foi consultada.

    bool allows(const FiltroHistorico& filtro) const override {
        ++consultas;
        return filtro.start().year() == filtro.end().year();
    }
};

/** @brief Regra de consulta que aceita: query e errorRate respondem normalmente. */
static void testeRegraConsultaAceita() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    semear(historico, 1, Data(2026, 10, 6), 5, 1, 180, 200);
    ServicoHistorico gestor(Sessao(Usuario(1, "Gestor", 1)), historico, pastos);
    RegraMesmoAno regra;
    gestor.add(regra);

    double taxa = 0.0;
    assert(gestor.query(outubro()).size() == 1);
    assert(gestor.errorRate(outubro(), taxa) && quase(taxa, 10.0));
    assert(regra.consultas == 2);
}

/** @brief Regra que recusa: lista vazia, errorRate false e taxa intacta. */
static void testeRegraConsultaRecusa() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    semear(historico, 1, Data(2026, 10, 6), 5, 1, 180, 200);
    ServicoHistorico concreto(Sessao(Usuario(1, "Gestor", 1)), historico, pastos);
    IServicoHistorico& gestor = concreto;
    RegraMesmoAno regra;
    gestor.add(regra);

    double taxa = -1.0;
    assert(gestor.query(tudo()).size() == 0);
    assert(!gestor.errorRate(tudo(), taxa));
    assert(quase(taxa, -1.0));
}

/** @brief Sem permissão, a regra de consulta nem é perguntada. */
static void testeRegraConsultaSemPermissao() {
    RepositorioHistoricoFalso historico;
    RepositorioPastos pastos;
    ServicoHistorico func(Sessao(Usuario(5, "Funcionário", 1)), historico, pastos);
    RegraMesmoAno regra;
    func.add(regra);

    double taxa = -1.0;
    assert(func.query(outubro()).size() == 0);
    assert(!func.errorRate(outubro(), taxa));
    assert(regra.consultas == 0);
}

/**
 * @brief Executa o teste unitário de ServicoHistorico.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: SERVICO HISTORICO =====" << std::endl;
    testeSalvar();
    testeSalvarOutrosPapeisEZero();
    testeSalvarRecusas();
    testeSalvarDesfazSeFalhar();
    testeConsultaSemPermissao();
    testeConsultaFiltros();
    testeConsultaOrdem();
    testeErroPrincipal();
    testeErroDiferencaAbsoluta();
    testeErroIgnoraConfirmadoZero();
    testeErroRecusas();
    testeErroRespeitaFiltroEFazenda();
    testePolimorfismoEInjecao();
    testeRegraConsultaAceita();
    testeRegraConsultaRecusa();
    testeRegraConsultaSemPermissao();
    std::cout << "  test_unit_servico_historico: OK" << std::endl;
    std::cout << "=============================================" << std::endl;
    return 0;
}
