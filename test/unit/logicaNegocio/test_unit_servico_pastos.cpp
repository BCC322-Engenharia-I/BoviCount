/**
 * @file test_unit_servico_pastos.cpp
 * @brief Teste unitário do ServicoPastos com dependências injetadas.
 *
 * Cada teste cria o seu próprio RepositorioPastos local e o
 * injeta no serviço pelo construtor. Isola as regras de negócio do serviço:
 * permissões por papel, dados completos, nome único na fazenda, pasto com
 * contagem não removível, isolamento entre fazendas e regras próprias.
 * Compile com `make compile-test-unit-servico-pastos` e execute com
 * `make run-test-unit-servico-pastos`.
 */
#include <cassert>
#include <iostream>
#include "usuario/Usuario.hpp"
#include "usuario/Sessao.hpp"
#include "pasto/RepositorioPastos.hpp"
#include "pasto/ServicoPastos.hpp"

/** @brief Regra de apoio: capacidade máxima de 500 animais. */
class RegraCapacidadeMaxima : public Regra<DadosPasto> {
public:
    /**
     * @brief Aceita dados cuja capacidade não passe de 500.
     * @param d Dados do pasto a avaliar.
     * @return @c true se a capacidade é menor ou igual a 500.
     */
    bool allows(const DadosPasto& d) const override { return d.capacity() <= 500; }
};

/**
 * @brief DADO um repositório injetado, QUANDO cada papel tenta cadastrar,
 *        ENTÃO só Gestor e Administrador conseguem; os demais são recusados sem criar nada.
 */
static void testeCriarPorPapel() {
    RepositorioPastos repo;
    ServicoPastos gestor(Sessao(Usuario(1, "Gestor", 1)), repo);
    ServicoPastos admin(Sessao(Usuario(2, "Administrador", 1)), repo);
    ServicoPastos func(Sessao(Usuario(5, "Funcionário", 1)), repo);
    ServicoPastos intruso(Sessao(Usuario(7, "Visitante", 1)), repo);

    Pasto a, b, c, d;
    assert(gestor.create(DadosPasto("A", "Sede", 10), a));
    assert(a.id() == 1 && a.propertyId() == 1 && a.name() == "A");
    assert(admin.create(DadosPasto("B", "Sede", 10), b));
    assert(b.id() == 2);

    assert(!func.create(DadosPasto("C", "Sede", 10), c));
    assert(c.id() == 0);
    assert(!intruso.create(DadosPasto("D", "Sede", 10), d));
    assert(d.id() == 0);

    assert(repo.listar(1).size() == 2);
}

/**
 * @brief Nome ou localização vazios (ou só espaços) e capacidade zero ou negativa são recusados.
 */
static void testeDadosInvalidos() {
    RepositorioPastos repo;
    ServicoPastos gestor(Sessao(Usuario(1, "Gestor", 1)), repo);
    Pasto p;

    assert(!gestor.create(DadosPasto("", "Sede", 10), p));
    assert(!gestor.create(DadosPasto("   ", "Sede", 10), p));
    assert(!gestor.create(DadosPasto("X", "", 10), p));
    assert(!gestor.create(DadosPasto("X", " \t", 10), p));
    assert(!gestor.create(DadosPasto("X", "Sede", 0), p));
    assert(!gestor.create(DadosPasto("X", "Sede", -5), p));
    assert(p.id() == 0);
    assert(repo.listar(1).empty());

    assert(gestor.create(DadosPasto("X", "Sede", 1), p));   // limite: capacidade 1 vale
}

/**
 * @brief O nome é único só dentro da fazenda (e diferencia maiúsculas de minúsculas).
 */
static void testeNomeUnicoPorFazenda() {
    RepositorioPastos repo;
    ServicoPastos fazenda1(Sessao(Usuario(1, "Gestor", 1)), repo);
    ServicoPastos fazenda2(Sessao(Usuario(9, "Gestor", 2)), repo);

    Pasto a, repetido, outra, minusculo;
    assert(fazenda1.create(DadosPasto("Pasto Fundo", "Norte", 100), a));
    assert(!fazenda1.create(DadosPasto("Pasto Fundo", "Outro", 50), repetido));
    assert(repetido.id() == 0);
    assert(fazenda2.create(DadosPasto("Pasto Fundo", "Sul", 100), outra));
    assert(outra.propertyId() == 2 && outra.id() != a.id());
    assert(fazenda1.create(DadosPasto("pasto fundo", "Norte", 100), minusculo));
}

/**
 * @brief Edição: o próprio nome não conta como repetido; dados inválidos, nome de outro
 *        pasto, pasto inexistente, outra fazenda e Funcionário são recusados.
 */
static void testeEdicao() {
    RepositorioPastos repo;
    ServicoPastos gestor(Sessao(Usuario(1, "Gestor", 1)), repo);
    ServicoPastos func(Sessao(Usuario(5, "Funcionário", 1)), repo);
    ServicoPastos alheio(Sessao(Usuario(9, "Gestor", 2)), repo);

    Pasto fundo, brejo;
    assert(gestor.create(DadosPasto("Fundo", "Norte", 200), fundo));
    assert(gestor.create(DadosPasto("Brejo", "Sul", 120), brejo));

    assert(gestor.update(fundo.id(), DadosPasto("Fundo", "Norte", 250)));
    Pasto lido;
    assert(repo.buscar(fundo.id(), lido));
    assert(lido.capacity() == 250 && lido.propertyId() == 1);

    assert(!gestor.update(fundo.id(), DadosPasto("Fundo", "Norte", 0)));
    assert(!gestor.update(fundo.id(), DadosPasto("Brejo", "Norte", 250)));
    assert(!gestor.update(fundo.id(), DadosPasto("", "Norte", 250)));
    assert(!gestor.update(fundo.id(), DadosPasto("Fundo", "", 250)));
    assert(!gestor.update(999, DadosPasto("Qualquer", "Lugar", 10)));
    assert(!alheio.update(fundo.id(), DadosPasto("Fundo", "Norte", 999)));
    assert(!func.update(fundo.id(), DadosPasto("Fundo", "Norte", 999)));

    assert(repo.buscar(fundo.id(), lido));
    assert(lido.capacity() == 250);   // nenhuma recusa alterou o pasto
}

/**
 * @brief Remoção: pasto com contagem salva não é removido; sem contagem é; inexistente,
 *        de outra fazenda e Funcionário são recusados.
 */
static void testeRemocao() {
    RepositorioPastos repo;
    ServicoPastos gestor(Sessao(Usuario(1, "Gestor", 1)), repo);
    ServicoPastos admin(Sessao(Usuario(2, "Administrador", 1)), repo);
    ServicoPastos func(Sessao(Usuario(5, "Funcionário", 1)), repo);
    ServicoPastos alheio(Sessao(Usuario(9, "Gestor", 2)), repo);

    Pasto fundo, brejo, capim;
    assert(gestor.create(DadosPasto("Fundo", "Norte", 200), fundo));
    assert(gestor.create(DadosPasto("Brejo", "Sul", 120), brejo));
    assert(gestor.create(DadosPasto("Capim", "Leste", 80), capim));
    repo.registrarContagem(fundo.id());   // simula uma contagem salva

    assert(!gestor.remove(fundo.id()));
    assert(repo.listar(1).size() == 3);

    assert(!func.remove(brejo.id()));
    assert(!alheio.remove(brejo.id()));
    assert(!gestor.remove(999));

    assert(gestor.remove(brejo.id()));
    assert(!gestor.remove(brejo.id()));   // já removido
    assert(admin.remove(capim.id()));
    assert(repo.listar(1).size() == 1);
}

/**
 * @brief Consulta: filtro vazio devolve todos da fazenda, a busca é parcial e sem diferenciar
 *        maiúsculas, o Funcionário consulta e um papel desconhecido recebe lista vazia.
 */
static void testeConsulta() {
    RepositorioPastos repo;
    ServicoPastos gestor(Sessao(Usuario(1, "Gestor", 1)), repo);
    ServicoPastos func(Sessao(Usuario(5, "Funcionário", 1)), repo);
    ServicoPastos intruso(Sessao(Usuario(7, "Visitante", 1)), repo);
    ServicoPastos alheio(Sessao(Usuario(9, "Gestor", 2)), repo);

    Pasto p;
    assert(gestor.create(DadosPasto("Pasto Fundo", "Norte", 200), p));
    assert(gestor.create(DadosPasto("Pasto Brejo", "Sul", 120), p));
    assert(alheio.create(DadosPasto("Pasto Alheio", "Longe", 80), p));

    assert(gestor.query(FiltroPasto()).size() == 2);
    assert(alheio.query(FiltroPasto()).size() == 1);
    assert(func.query(FiltroPasto()).size() == 2);
    assert(gestor.query(FiltroPasto("brejo")).size() == 1);
    assert(gestor.query(FiltroPasto("PASTO")).size() == 2);
    assert(gestor.query(FiltroPasto("Inexistente")).size() == 0);
    assert(intruso.query(FiltroPasto()).size() == 0);

    Colecao<Pasto> achados = gestor.query(FiltroPasto("Fundo"));
    Iterador<Pasto> it = achados.iterator();
    assert(it.hasNext() && it.next().name() == "Pasto Fundo");
    assert(!it.hasNext());
}

/**
 * @brief Regra própria injetada com add(): vale no cadastro e na edição.
 */
static void testeRegraDaFazenda() {
    RepositorioPastos repo;
    ServicoPastos gestor(Sessao(Usuario(1, "Gestor", 1)), repo);
    RegraCapacidadeMaxima regra;
    gestor.add(regra);

    Pasto grande, limite;
    assert(!gestor.create(DadosPasto("Grande", "Sede", 501), grande));
    assert(grande.id() == 0);
    assert(gestor.create(DadosPasto("Limite", "Sede", 500), limite));
    assert(!gestor.update(limite.id(), DadosPasto("Limite", "Sede", 501)));
}

/**
 * @brief O serviço usa o repositório injetado: dois repositórios locais não se
 *        misturam, e o cadastro feito por um serviço não aparece no repositório do outro.
 */
static void testeUsaRepositorioInjetado() {
    RepositorioPastos repoA;
    RepositorioPastos repoB;
    ServicoPastos servicoA(Sessao(Usuario(1, "Gestor", 1)), repoA);
    ServicoPastos servicoB(Sessao(Usuario(1, "Gestor", 1)), repoB);

    Pasto p;
    assert(servicoA.create(DadosPasto("Pasto Fundo", "Norte", 100), p));
    assert(repoA.listar(1).size() == 1);
    assert(repoB.listar(1).empty());
    assert(servicoB.query(FiltroPasto()).size() == 0);
    assert(servicoB.create(DadosPasto("Pasto Fundo", "Norte", 100), p));   // nome livre em B
    assert(repoA.listar(1).size() == 1);                                    // B não gravou em A
    assert(repoB.listar(1).size() == 1);
}

/**
 * @brief O serviço funciona pela interface IServicoPastos.
 */
static void testePolimorfismo() {
    RepositorioPastos repo;
    ServicoPastos concreto(Sessao(Usuario(1, "Gestor", 1)), repo);
    IServicoPastos& servico = concreto;

    Pasto p;
    assert(servico.create(DadosPasto("Pasto Fundo", "Norte", 100), p));
    assert(servico.query(FiltroPasto("fundo")).size() == 1);
    assert(servico.update(p.id(), DadosPasto("Pasto Fundo", "Norte", 150)));
    assert(servico.remove(p.id()));

    Consulta<Pasto, FiltroPasto>& consulta = concreto;
    assert(consulta.query(FiltroPasto()).size() == 0);
}

/**
 * @brief Executa o teste unitário de ServicoPastos.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: SERVICO PASTOS =====" << std::endl;
    testeCriarPorPapel();
    testeDadosInvalidos();
    testeNomeUnicoPorFazenda();
    testeEdicao();
    testeRemocao();
    testeConsulta();
    testeRegraDaFazenda();
    testeUsaRepositorioInjetado();
    testePolimorfismo();
    std::cout << "  test_unit_servico_pastos: OK" << std::endl;
    std::cout << "==========================================" << std::endl;
    return 0;
}
