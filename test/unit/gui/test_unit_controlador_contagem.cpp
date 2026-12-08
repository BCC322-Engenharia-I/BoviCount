/**
 * @file test_unit_controlador_contagem.cpp
 * @brief Teste unitário do ControladorContagem com todas as dependências simuladas.
 *
 * Serviço, view, motor e gerador são dublês que anotam as chamadas em um mesmo
 * diário. O EstadoContagem é o real, pois só guarda dados.
 * Compile com `make compile-test-unit-controlador-contagem` e execute com
 * `make run-test-unit-controlador-contagem`.
 */
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "gui/ControladorContagem.hpp"

/** @brief Sequência de chamadas feitas aos dublês. */
typedef std::vector<std::string> Diario;

/** @brief Dublê de IServicoContagem: aceita ou recusa, conforme configurado. */
class ServicoContagemFalso : public contagem_gado::IServicoContagem {
public:
    Diario& diario;      ///< Onde as chamadas são anotadas.
    bool aceita;         ///< Resposta de countByImage.
    std::string caminho; ///< Último caminho recebido.

    /** @brief Cria o dublê que aceita. */
    explicit ServicoContagemFalso(Diario& diario) : diario(diario), aceita(true), caminho() {}

    void add(const Regra<Contagem>&) override { diario.push_back("add"); }

    bool countByImage(const Imagem& imagem, Contagem& contagem) override {
        diario.push_back("countByImage");
        caminho = imagem.path();
        if (aceita) {
            Colecao<Retangulo> caixas;
            caixas.add(Retangulo(0, 0, 10, 10));
            caixas.add(Retangulo(5, 5, 10, 10));
            contagem = Contagem(imagem, caixas, 0.5);
        }
        return aceita;
    }
};

/** @brief Dublê de IViewContagem: responde com valores fixos e guarda o que foi exibido. */
class ViewContagemFalsa : public IViewContagem {
public:
    Diario& diario;      ///< Onde as chamadas são anotadas.
    bool resultado;      ///< Último resultado exibido.
    int totalMostrado;   ///< Total da última contagem exibida.
    std::string criada;  ///< Dados da última imagem informada como criada.

    /** @brief Cria a view simulada. */
    explicit ViewContagemFalsa(Diario& diario)
        : diario(diario), resultado(false), totalMostrado(-1), criada() {}

    std::string lerCaminhoImagem() override {
        diario.push_back("lerCaminhoImagem");
        return "foto.png";
    }
    int lerQuantidadeAnimais() override {
        diario.push_back("lerQuantidadeAnimais");
        return 185;
    }
    void mostrarResultado(bool ok) override {
        diario.push_back("mostrarResultado");
        resultado = ok;
    }
    void mostrarContagem(const Contagem& contagem) override {
        diario.push_back("mostrarContagem");
        totalMostrado = contagem.total();
    }
    std::string lerNomeArquivo() override {
        diario.push_back("lerNomeArquivo");
        return "teste.png";
    }
    int lerLargura() override {
        diario.push_back("lerLargura");
        return 800;
    }
    int lerAltura() override {
        diario.push_back("lerAltura");
        return 600;
    }
    void mostrarImagemCriada(const std::string& nome, int largura, int altura) override {
        diario.push_back("mostrarImagemCriada");
        criada = nome + " " + std::to_string(largura) + "x" + std::to_string(altura);
    }
    void mostrarFalhaCriacao() override { diario.push_back("mostrarFalhaCriacao"); }
};

/** @brief Dublê de IMotorConfiguravel: guarda a quantidade definida. */
class MotorConfiguravelFalso : public contagem_gado::IMotorConfiguravel {
public:
    Diario& diario; ///< Onde as chamadas são anotadas.
    int animais;    ///< Última quantidade definida.

    /** @brief Cria o dublê. */
    explicit MotorConfiguravelFalso(Diario& diario) : diario(diario), animais(-1) {}

    void definirQuantidade(int quantidade) override {
        diario.push_back("definirQuantidade");
        animais = quantidade;
    }
};

/** @brief Dublê de IGeradorImagem: não grava nada em disco. */
class GeradorImagemFalso : public IGeradorImagem {
public:
    Diario& diario;      ///< Onde as chamadas são anotadas.
    bool aceita;         ///< Resposta de gerar.
    std::string pedido;  ///< Últimos dados recebidos.

    /** @brief Cria o dublê que aceita. */
    explicit GeradorImagemFalso(Diario& diario) : diario(diario), aceita(true), pedido() {}

    bool gerar(const std::string& caminho, int largura, int altura) override {
        diario.push_back("gerar");
        pedido = caminho + " " + std::to_string(largura) + "x" + std::to_string(altura);
        return aceita;
    }
};

/** @brief Reúne o controlador e os seus dublês, para cada teste começar do zero. */
struct Cenario {
    Diario diario;                 ///< Chamadas anotadas.
    ServicoContagemFalso servico;  ///< Serviço simulado.
    ViewContagemFalsa view;        ///< View simulada.
    MotorConfiguravelFalso motor;  ///< Motor simulado.
    GeradorImagemFalso gerador;    ///< Gerador simulado.
    EstadoContagem estado;         ///< Estado real.
    ControladorContagem controlador; ///< Objeto testado.

    /** @brief Monta o controlador ligado aos dublês. */
    Cenario()
        : diario(), servico(diario), view(diario), motor(diario), gerador(diario), estado(),
          controlador(servico, view, motor, gerador, estado) {}
};

/** @brief Testes do ControladorContagem (declarada @c friend em ControladorContagem). */
class TesteControladorContagem {
public:
    /** @brief O construtor guarda as dependências injetadas, sem chamá-las. */
    static void construtor() {
        Cenario c;
        assert(&c.controlador.servico == &c.servico);
        assert(&c.controlador.view == &c.view);
        assert(&c.controlador.motor == &c.motor);
        assert(&c.controlador.gerador == &c.gerador);
        assert(&c.controlador.estado == &c.estado);
        assert(c.diario.empty());
    }

    /** @brief Análise aceita: configura o motor antes de contar, guarda e mostra o resultado. */
    static void contarAceito() {
        Cenario c;
        c.controlador.contar();

        assert((c.diario == Diario{"lerCaminhoImagem", "lerQuantidadeAnimais", "definirQuantidade",
                                   "countByImage", "mostrarResultado", "mostrarContagem"}));
        assert(c.motor.animais == 185);
        assert(c.servico.caminho == "foto.png");
        assert(c.view.resultado);
        assert(c.view.totalMostrado == 2);
        assert(c.estado.existe() && c.estado.ultima().total() == 2);
    }

    /** @brief Análise recusada sem contagem anterior: o estado continua vazio. */
    static void contarRecusado() {
        Cenario c;
        c.servico.aceita = false;
        c.controlador.contar();

        assert((c.diario == Diario{"lerCaminhoImagem", "lerQuantidadeAnimais", "definirQuantidade",
                                   "countByImage", "mostrarResultado"}));
        assert(!c.view.resultado);
        assert(!c.estado.existe());
    }

    /** @brief Uma recusa não altera a contagem válida guardada antes. */
    static void recusaPreservaContagemAnterior() {
        Cenario c;
        c.controlador.contar();
        c.servico.aceita = false;
        c.controlador.contar();

        assert(c.estado.existe() && c.estado.ultima().total() == 2);
    }

    /** @brief Imagem criada: repassa os dados ao gerador e informa o sucesso. */
    static void criarImagemAceita() {
        Cenario c;
        c.controlador.criarImagem();

        assert((c.diario == Diario{"lerNomeArquivo", "lerLargura", "lerAltura",
                                   "gerar", "mostrarImagemCriada"}));
        assert(c.gerador.pedido == "teste.png 800x600");
        assert(c.view.criada == "teste.png 800x600");
    }

    /** @brief Falha do gerador: a view é avisada. */
    static void criarImagemFalha() {
        Cenario c;
        c.gerador.aceita = false;
        c.controlador.criarImagem();

        assert((c.diario == Diario{"lerNomeArquivo", "lerLargura", "lerAltura",
                                   "gerar", "mostrarFalhaCriacao"}));
        assert(c.view.criada.empty());
    }
};

/**
 * @brief Executa o teste unitário de ControladorContagem.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: CONTROLADOR CONTAGEM =====" << std::endl;
    TesteControladorContagem::construtor();
    TesteControladorContagem::contarAceito();
    TesteControladorContagem::contarRecusado();
    TesteControladorContagem::recusaPreservaContagemAnterior();
    TesteControladorContagem::criarImagemAceita();
    TesteControladorContagem::criarImagemFalha();
    std::cout << "  test_unit_controlador_contagem: OK" << std::endl;
    std::cout << "================================================" << std::endl;
    return 0;
}