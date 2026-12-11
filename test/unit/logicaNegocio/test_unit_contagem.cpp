/**
 * @file test_unit_contagem.cpp
 * @brief Teste unitário da classe Contagem.
 *
 * Usa apenas Contagem e os tipos de que ela é composta (Imagem, Retangulo e
 * Colecao): nenhum serviço ou motor de visão participa. A classe TesteContagem
 * é @c friend de Contagem e confere o corpo compartilhado diretamente.
 * Compile com `make compile-test-unit-contagem` e execute com `make run-test-unit-contagem`.
 */
#include <cassert>
#include <iostream>
#include "contagem/Contagem.hpp"
#include "contagem/CorpoContagem.hpp"

/** @brief Acesso ao handle privado de Contagem (declarada @c friend em Contagem). */
class TesteContagem {
public:
    /** @brief Monta uma coleção com @p n marcações distintas (a i-ésima fica em x = i). */
    static Colecao<Retangulo> caixas(int n) {
        Colecao<Retangulo> c;
        for (int i = 0; i < n; ++i) {
            c.add(Retangulo(i, i * 2, 10, 10));
        }
        return c;
    }

    /** @brief Uma Contagem padrão tem corpo próprio sem foto, sem marcações e tempo 0. */
    static void construtorPadrao() {
        Contagem c;
        assert(c.corpo->foto.path().empty());
        assert(c.corpo->marcacoes.size() == 0);
        assert(c.corpo->segundos == 0.0);
        assert(c.corpo->referencias() == 1);
        assert(c.total() == 0);
    }

    /** @brief O construtor guarda a foto, as marcações e o tempo da análise no corpo. */
    static void construtorComResultado() {
        Contagem c(Imagem("foto.jpg"), caixas(3), 1.5);
        assert(c.corpo->foto.path() == "foto.jpg");
        assert(c.corpo->marcacoes.size() == 3);
        assert(c.corpo->segundos == 1.5);
        assert(c.corpo->referencias() == 1);
    }

    /** @brief O total é o número de marcações; foto sem animais continua sendo uma Contagem válida. */
    static void total() {
        assert(Contagem(Imagem("foto.jpg"), caixas(185), 2.0).total() == 185);
        Contagem vazia(Imagem("foto.jpg"), caixas(0), 0.3);
        assert(vazia.total() == 0);
        assert(!vazia.corpo->foto.path().empty()); // tem foto: não é o mesmo que Contagem()
    }

    /** @brief Os getters devolvem tempo, foto e marcações na mesma ordem em que foram dadas. */
    static void getters() {
        Contagem c(Imagem("foto.jpg"), caixas(3), 1.5);
        assert(c.processingSeconds() == 1.5);
        assert(c.image().path() == "foto.jpg");

        Colecao<Retangulo> marcas = c.boxes();
        assert(marcas.size() == 3);
        Iterador<Retangulo> it = marcas.iterator();
        for (int i = 0; i < 3; ++i) {
            assert(it.hasNext());
            const Retangulo& r = it.next();
            assert(r.x() == i && r.y() == i * 2);
        }
        assert(!it.hasNext());
    }

    /** @brief A cópia compartilha exatamente o mesmo corpo e incrementa o contador. */
    static void construtorDeCopia() {
        Contagem original(Imagem("foto.jpg"), caixas(3), 1.5);
        Contagem copia(original);

        assert(copia.corpo->foto.path() == "foto.jpg");
        assert(copia.corpo->marcacoes.size() == 3);
        assert(copia.corpo->segundos == 1.5);
        assert(&*original.corpo == &*copia.corpo);
        assert(original.corpo->referencias() == 2);
        assert(copia.corpo->referencias() == 2);
        assert(copia.total() == 3);
    }

    /**
     * @brief A atribuição troca o corpo, compartilha o novo e libera a referência ao antigo.
     *
     * O handle observador mantém o corpo antigo vivo para que o teste possa
     * conferir que seu contador caiu de 2 para 1 após a atribuição.
     */
    static void atribuicaoEntreCorposDiferentes() {
        Contagem origem(Imagem("origem.jpg"), caixas(3), 1.5);
        Contagem destino(Imagem("destino.jpg"), caixas(1), 0.5);
        Contagem observador(destino);

        const CorpoContagem* corpoAntigo = &*observador.corpo;
        assert(destino.corpo->referencias() == 2);

        destino = origem;

        assert(&*destino.corpo == &*origem.corpo);
        assert(origem.corpo->referencias() == 2);
        assert(destino.corpo->referencias() == 2);
        assert(&*observador.corpo == corpoAntigo);
        assert(observador.corpo->referencias() == 1);
        assert(destino.image().path() == "origem.jpg");
        assert(destino.total() == 3);
        assert(destino.processingSeconds() == 1.5);
    }

    /** @brief A autoatribuição mantém o contador e os dados do corpo. */
    static void autoatribuicao() {
        Contagem a(Imagem("foto.jpg"), caixas(2), 0.8);
        Contagem& mesma = a;
        const CorpoContagem* corpoOriginal = &*a.corpo;

        a = mesma;

        assert(&*a.corpo == corpoOriginal);
        assert(a.corpo->referencias() == 1);
        assert(a.image().path() == "foto.jpg");
        assert(a.total() == 2);
        assert(a.processingSeconds() == 0.8);
    }

    /** @brief Destruir uma cópia reduz o contador, mas mantém o corpo original válido. */
    static void destruicaoDeUmaCopia() {
        Contagem original(Imagem("foto.jpg"), caixas(3), 1.5);
        {
            Contagem copia(original);
            assert(original.corpo->referencias() == 2);
            assert(copia.corpo->referencias() == 2);
        }

        assert(original.corpo->referencias() == 1);
        assert(original.total() == 3);
        assert(original.image().path() == "foto.jpg");
        assert(original.processingSeconds() == 1.5);
    }
};

/**
 * @brief Executa o teste unitário de Contagem.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: CONTAGEM =====" << std::endl;
    TesteContagem::construtorPadrao();
    TesteContagem::construtorComResultado();
    TesteContagem::total();
    TesteContagem::getters();
    TesteContagem::construtorDeCopia();
    TesteContagem::atribuicaoEntreCorposDiferentes();
    TesteContagem::autoatribuicao();
    TesteContagem::destruicaoDeUmaCopia();
    std::cout << "  test_unit_contagem: OK" << std::endl;
    std::cout << "====================================" << std::endl;
    return 0;
}
