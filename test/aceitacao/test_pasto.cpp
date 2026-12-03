/**
 * @file test_pasto.cpp
 * @brief Testes de aceitação do módulo de pastos (ServicoPastos).
 *
 * Cada função @c teste* cobre um cenário de cadastro, consulta, edição ou
 * remoção e usa @c assert: a falha de qualquer verificação aborta o programa.
 * O programa imprime "test_pasto: OK" ao final se todos os cenários passarem.
 */
#include <cassert>
#include <iostream>
#include "usuario/Usuario.hpp"
#include "usuario/Sessao.hpp"
#include "pasto/ServicoPastos.hpp"
#include "pasto/RepositorioPastos.hpp"

/**
 * @brief Regra de exemplo de uma fazenda: capacidade máxima de 500 animais.
 *
 * Usada em testeRegraDaFazenda() para verificar que regras próprias valem
 * no cadastro e na edição.
 */
class RegraCapacidadeMaxima : public Regra<DadosPasto> {
public:
    /**
     * @brief Aceita dados cuja capacidade não passe de 500.
     * @param d Dados do pasto a avaliar.
     * @return @c true se a capacidade é menor ou igual a 500.
     */
    bool allows(const DadosPasto& d) const { return d.capacity() <= 500; }
};

/** @brief Esvazia o repositório compartilhado, isolando um teste do outro. */
static void limpar() {
    RepositorioPastos::instancia().limpar();
}

// ---------- Cadastrar ----------

// Cenario 1: Gestor cadastra "Pasto Fundo".
/**
 * @brief Cenário 1: o Gestor cadastra "Pasto Fundo".
 *
 * Verifica id gerado, dados gravados, fazenda do pasto e que ele aparece na consulta.
 */
static void testeCadastroGestor() {
    limpar();
    ServicoPastos pastos(Sessao(Usuario(1, "Gestor", 1)), RepositorioPastos::instancia());

    Pasto fundo;
    assert(pastos.create(DadosPasto("Pasto Fundo", "Divisa Norte", 200), fundo));
    assert(fundo.id() != 0);
    assert(fundo.name() == "Pasto Fundo");
    assert(fundo.location() == "Divisa Norte");
    assert(fundo.capacity() == 200);
    assert(fundo.propertyId() == 1);

    Colecao<Pasto> lista = pastos.query(FiltroPasto());
    assert(lista.size() == 1);
}

/** @brief O Administrador também pode cadastrar pastos. */
static void testeCadastroAdministrador() {
    limpar();
    ServicoPastos pastos(Sessao(Usuario(2, "Administrador", 1)), RepositorioPastos::instancia());

    Pasto p;
    assert(pastos.create(DadosPasto("Pasto A", "Sede", 50), p));
}

// Cenario 2: nome repetido e capacidade 0 sao recusados.
/**
 * @brief Cenário 2: recusas no cadastro.
 *
 * Nome repetido, capacidade zero ou negativa, nome só com espaços e
 * localização vazia são recusados, sem criar nada nem alterar o pasto de saída.
 */
static void testeCadastroRecusas() {
    limpar();
    ServicoPastos pastos(Sessao(Usuario(1, "Gestor", 1)), RepositorioPastos::instancia());

    Pasto fundo;
    assert(pastos.create(DadosPasto("Pasto Fundo", "Divisa Norte", 200), fundo));

    Pasto repetido;
    assert(!pastos.create(DadosPasto("Pasto Fundo", "Outro Lugar", 100), repetido));
    assert(repetido.id() == 0);

    Pasto zero;
    assert(!pastos.create(DadosPasto("Pasto Zero", "Sede", 0), zero));
    assert(zero.id() == 0);

    Pasto negativo;
    assert(!pastos.create(DadosPasto("Pasto Neg", "Sede", -5), negativo));

    Pasto semNome;
    assert(!pastos.create(DadosPasto("   ", "Sede", 10), semNome));

    Pasto semLocal;
    assert(!pastos.create(DadosPasto("Pasto X", "", 10), semLocal));

    assert(pastos.query(FiltroPasto()).size() == 1);  // nada novo foi criado
}

// O nome so precisa ser unico dentro da fazenda.
/** @brief O nome só precisa ser único dentro da fazenda: duas fazendas podem repetir nomes. */
static void testeNomeEmOutraFazenda() {
    limpar();
    ServicoPastos fazenda1(Sessao(Usuario(1, "Gestor", 1)), RepositorioPastos::instancia());
    ServicoPastos fazenda2(Sessao(Usuario(9, "Gestor", 2)), RepositorioPastos::instancia());

    Pasto a, b;
    assert(fazenda1.create(DadosPasto("Pasto Fundo", "Norte", 100), a));
    assert(fazenda2.create(DadosPasto("Pasto Fundo", "Sul", 100), b));
    assert(a.id() != b.id());
    assert(b.propertyId() == 2);
}

// Regra propria da fazenda (secao 2.4), valendo no cadastro e na edicao.
/**
 * @brief Regra própria da fazenda (seção 2.4), valendo no cadastro e na edição.
 *
 * Usa RegraCapacidadeMaxima (limite de 500).
 */
static void testeRegraDaFazenda() {
    limpar();
    ServicoPastos pastos(Sessao(Usuario(1, "Gestor", 1)), RepositorioPastos::instancia());
    RegraCapacidadeMaxima regra;
    pastos.add(regra);

    Pasto grande;
    assert(!pastos.create(DadosPasto("Pasto Grande", "Sede", 501), grande));
    assert(grande.id() == 0);

    Pasto limite;
    assert(pastos.create(DadosPasto("Pasto Limite", "Sede", 500), limite));
    assert(!pastos.update(limite.id(), DadosPasto("Pasto Limite", "Sede", 501)));
}

// ---------- Consultar ----------

/**
 * @brief Consulta de pastos.
 *
 * Filtro vazio devolve todos os pastos da fazenda (nunca os de outra);
 * a busca por nome é parcial e sem diferenciar maiúsculas; nada
 * encontrado resulta em lista vazia.
 */
static void testeConsulta() {
    limpar();
    ServicoPastos gestor(Sessao(Usuario(1, "Gestor", 1)), RepositorioPastos::instancia());
    ServicoPastos outraFazenda(Sessao(Usuario(9, "Gestor", 2)), RepositorioPastos::instancia());

    Pasto a, b, c;
    assert(gestor.create(DadosPasto("Pasto Fundo", "Divisa Norte", 200), a));
    assert(gestor.create(DadosPasto("Pasto Brejo", "Rio Sul", 120), b));
    assert(outraFazenda.create(DadosPasto("Pasto Alheio", "Longe", 80), c));

    // filtro vazio = todos os pastos da fazenda (nunca os de outra fazenda)
    assert(gestor.query(FiltroPasto()).size() == 2);
    assert(outraFazenda.query(FiltroPasto()).size() == 1);

    // busca pelo nome
    Colecao<Pasto> achados = gestor.query(FiltroPasto("Pasto Fundo"));
    assert(achados.size() == 1);
    Iterador<Pasto> it = achados.iterator();
    assert(it.hasNext());
    assert(it.next().id() == a.id());
    assert(!it.hasNext());

    // busca parcial e sem diferenciar maiusculas
    assert(gestor.query(FiltroPasto("brejo")).size() == 1);

    // nada encontrado = lista vazia
    assert(gestor.query(FiltroPasto("Inexistente")).size() == 0);
}

// Cenario 5: Funcionario nao cadastra, mas consulta normalmente.
/**
 * @brief Cenário 5: o Funcionário não cadastra, edita nem remove, mas consulta normalmente.
 */
static void testeFuncionario() {
    limpar();
    ServicoPastos gestor(Sessao(Usuario(1, "Gestor", 1)), RepositorioPastos::instancia());
    ServicoPastos funcionario(Sessao(Usuario(5, "Funcionário", 1)), RepositorioPastos::instancia());

    Pasto fundo;
    assert(gestor.create(DadosPasto("Pasto Fundo", "Divisa Norte", 200), fundo));

    Pasto novo;
    assert(!funcionario.create(DadosPasto("Pasto Novo", "Sede", 100), novo));
    assert(novo.id() == 0);

    assert(funcionario.query(FiltroPasto()).size() == 1);
    assert(funcionario.query(FiltroPasto("Pasto Fundo")).size() == 1);

    assert(!funcionario.update(fundo.id(), DadosPasto("Pasto Fundo", "Divisa Norte", 300)));
    assert(!funcionario.remove(fundo.id()));
    assert(gestor.query(FiltroPasto()).size() == 1);
}

// ---------- Editar ----------

// Cenarios 3 e do passo 5 da execucao: altera capacidade; capacidade 0 e recusada.
/**
 * @brief Cenário 3 e passo 5 da execução: edição de pastos.
 *
 * Altera a capacidade; capacidade 0, nome de outro pasto, campos vazios e
 * pasto inexistente são recusados. O nome do próprio pasto não conta como repetido.
 */
static void testeEdicao() {
    limpar();
    ServicoPastos pastos(Sessao(Usuario(1, "Gestor", 1)), RepositorioPastos::instancia());

    Pasto fundo, brejo;
    assert(pastos.create(DadosPasto("Pasto Fundo", "Divisa Norte", 200), fundo));
    assert(pastos.create(DadosPasto("Pasto Brejo", "Rio Sul", 120), brejo));

    // o nome do proprio pasto nao conta como repetido
    assert(pastos.update(fundo.id(), DadosPasto("Pasto Fundo", "Divisa Norte", 250)));
    Iterador<Pasto> it = pastos.query(FiltroPasto("Pasto Fundo")).iterator();
    assert(it.next().capacity() == 250);

    // capacidade 0 e recusada e o pasto continua com 250
    assert(!pastos.update(fundo.id(), DadosPasto("Pasto Fundo", "Divisa Norte", 0)));
    Iterador<Pasto> it2 = pastos.query(FiltroPasto("Pasto Fundo")).iterator();
    assert(it2.next().capacity() == 250);

    // nome de outro pasto da fazenda e recusado
    assert(!pastos.update(fundo.id(), DadosPasto("Pasto Brejo", "Divisa Norte", 250)));

    // campos vazios sao recusados
    assert(!pastos.update(fundo.id(), DadosPasto("", "Divisa Norte", 250)));
    assert(!pastos.update(fundo.id(), DadosPasto("Pasto Fundo", "", 250)));

    // pasto inexistente
    assert(!pastos.update(999, DadosPasto("Qualquer", "Lugar", 10)));
}

/** @brief Um Gestor não edita nem remove pastos de outra fazenda. */
static void testeEdicaoOutraFazenda() {
    limpar();
    ServicoPastos fazenda1(Sessao(Usuario(1, "Gestor", 1)), RepositorioPastos::instancia());
    ServicoPastos fazenda2(Sessao(Usuario(9, "Gestor", 2)), RepositorioPastos::instancia());

    Pasto p;
    assert(fazenda1.create(DadosPasto("Pasto Fundo", "Norte", 200), p));
    assert(!fazenda2.update(p.id(), DadosPasto("Pasto Fundo", "Norte", 999)));
    assert(!fazenda2.remove(p.id()));
}

// ---------- Remover ----------

// Cenario 4: pasto com contagem salva nao pode ser removido.
/**
 * @brief Cenário 4: remoção de pastos.
 *
 * Pasto com contagem salva não pode ser removido; pasto sem contagens
 * pode; pasto inexistente (ou já removido) é recusado.
 */
static void testeRemocao() {
    limpar();
    ServicoPastos pastos(Sessao(Usuario(1, "Gestor", 1)), RepositorioPastos::instancia());

    Pasto fundo, brejo;
    assert(pastos.create(DadosPasto("Pasto Fundo", "Divisa Norte", 200), fundo));
    assert(pastos.create(DadosPasto("Pasto Brejo", "Rio Sul", 120), brejo));

    // simula uma contagem salva no Pasto Fundo
    RepositorioPastos::instancia().registrarContagem(fundo.id());

    assert(!pastos.remove(fundo.id()));
    assert(pastos.query(FiltroPasto("Pasto Fundo")).size() == 1);

    // pasto sem contagens pode ser removido
    assert(pastos.remove(brejo.id()));
    assert(pastos.query(FiltroPasto("Pasto Brejo")).size() == 0);

    // pasto inexistente
    assert(!pastos.remove(999));
    assert(!pastos.remove(brejo.id()));
}

/**
 * @brief Executa todos os cenários de teste.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE DE PASTO =====" << std::endl;
    testeCadastroGestor();
    testeCadastroAdministrador();
    testeCadastroRecusas();
    testeNomeEmOutraFazenda();
    testeRegraDaFazenda();
    testeConsulta();
    testeFuncionario();
    testeEdicao();
    testeEdicaoOutraFazenda();
    testeRemocao();
    std::cout << "  test_pasto: OK" << std::endl;
    std::cout << "==========================" << std::endl;
    return 0;
}