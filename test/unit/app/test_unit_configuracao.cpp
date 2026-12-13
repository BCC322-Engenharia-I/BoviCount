/**
 * @file test_unit_configuracao.cpp
 * @brief Teste unitário da classe Configuracao (Singleton).
 *
 * A classe TesteConfiguracao é @c friend de Configuracao: confere os atributos
 * diretamente e chama o reiniciar() privado entre os casos, porque a instância é
 * global ao processo e cada caso precisa começar da configuração não carregada.
 * Compile com `make compile-test-unit-configuracao` e execute com
 * `make run-test-unit-configuracao`.
 */
#include <cassert>
#include <cstdlib>
#include <iostream>
#include "app/Configuracao.hpp"

namespace {

/**
 * @brief Define (ou, com valor vazio, apaga) a variável de ambiente BOVICOUNT_DB.
 * @param valor Novo valor; @c nullptr apaga a variável.
 */
void definirBanco(const char* valor) {
#ifdef _WIN32
    _putenv_s("BOVICOUNT_DB", valor != nullptr ? valor : "");  // "" apaga a variável no Windows
#else
    if (valor != nullptr) {
        setenv("BOVICOUNT_DB", valor, 1);
    } else {
        unsetenv("BOVICOUNT_DB");
    }
#endif
}

} // namespace

/** @brief Acesso aos membros privados de Configuracao (declarada @c friend em Configuracao). */
class TesteConfiguracao {
public:
    /** @brief Recomeça da configuração não carregada (a instância é única no processo). */
    static Configuracao& nova() {
        Configuracao& c = Configuracao::instancia();
        c.reiniciar();
        assert(!c.carregada);
        return c;
    }

    /** @brief instancia() devolve sempre o mesmo objeto. */
    static void instanciaUnica() {
        Configuracao& a = Configuracao::instancia();
        Configuracao& b = Configuracao::instancia();
        assert(&a == &b);
    }

    /** @brief Sem argumentos: GUI Qt e configuração válida. */
    static void semArgumentosDaQt() {
        Configuracao& c = nova();
        char programa[] = "app";
        char* argv[] = {programa, nullptr};
        assert(c.carregar(1, argv));
        assert(c.carregada && c.valida);
        assert(c.familia == "qt");
        assert(c.familiaGui() == "qt");
    }

    /** @brief --console escolhe a GUI de console. */
    static void consoleDaConsole() {
        Configuracao& c = nova();
        char programa[] = "app";
        char opcao[] = "--console";
        char* argv[] = {programa, opcao, nullptr};
        assert(c.carregar(2, argv));
        assert(c.familia == "console");
        assert(c.familiaGui() == "console");
    }

    /** @brief Argumento desconhecido ou argumentos demais: carregar() devolve falso. */
    static void argumentoInvalido() {
        Configuracao& c = nova();
        char programa[] = "app";
        char outro[] = "--qualquer";
        char* argv[] = {programa, outro, nullptr};
        assert(!c.carregar(2, argv));
        assert(c.carregada && !c.valida);
        assert(c.familia == "qt");

        Configuracao& d = nova();
        char opcao[] = "--console";
        char* argv2[] = {programa, opcao, opcao, nullptr};
        assert(!d.carregar(3, argv2));
    }

    /** @brief Sem BOVICOUNT_DB (ou com ela vazia), o banco é o padrão. */
    static void bancoPadrao() {
        definirBanco(nullptr);
        Configuracao& c = nova();
        char programa[] = "app";
        char* argv[] = {programa, nullptr};
        assert(c.carregar(1, argv));
        assert(c.banco == Configuracao::BANCO_PADRAO);
        assert(c.caminhoDoBanco() == "bovicount.db");
    }

    /** @brief Com BOVICOUNT_DB definida, o banco é o valor dela. */
    static void bancoDaVariavel() {
        definirBanco("outro_banco.db");
        Configuracao& c = nova();
        char programa[] = "app";
        char* argv[] = {programa, nullptr};
        assert(c.carregar(1, argv));
        assert(c.banco == "outro_banco.db");
        assert(c.caminhoDoBanco() == "outro_banco.db");
        definirBanco(nullptr);
    }

    /** @brief Lida uma vez: a segunda chamada de carregar() não lê de novo. */
    static void lidaUmaVez() {
        definirBanco("primeiro.db");
        Configuracao& c = nova();
        char programa[] = "app";
        char opcao[] = "--console";
        char* argv[] = {programa, opcao, nullptr};
        assert(c.carregar(2, argv));

        definirBanco("segundo.db");
        char* semOpcao[] = {programa, nullptr};
        assert(c.carregar(1, semOpcao));        // mesmo resultado da primeira
        assert(c.familia == "console");          // argumentos não relidos
        assert(c.banco == "primeiro.db");        // ambiente não relido
        definirBanco(nullptr);
    }
};

/**
 * @brief Executa o teste unitário de Configuracao.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: CONFIGURACAO =====" << std::endl;
    TesteConfiguracao::instanciaUnica();
    TesteConfiguracao::semArgumentosDaQt();
    TesteConfiguracao::consoleDaConsole();
    TesteConfiguracao::argumentoInvalido();
    TesteConfiguracao::bancoPadrao();
    TesteConfiguracao::bancoDaVariavel();
    TesteConfiguracao::lidaUmaVez();
    std::cout << "  test_unit_configuracao: OK" << std::endl;
    std::cout << "========================================" << std::endl;
    return 0;
}
