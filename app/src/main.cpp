/**
 * @file main.cpp
 * @brief Composição do BoviCount: monta os objetos e inicia o controlador.
 */
#include "usuario/Sessao.hpp"
#include "usuario/Usuario.hpp"
#include "pasto/RepositorioPastos.hpp"
#include "pasto/ServicoPastos.hpp"
#include "historico/RepositorioHistorico.hpp"
#include "historico/ServicoHistorico.hpp"
#include "historico/RegraTotalAteCapacidade.hpp"
#include "contagem_gado/IMotorConfiguravel.hpp"
#include "contagem_gado/servico_contagem_gado.h"
#include "gui/ConsoleIO.hpp"
#include "gui/ControladorContagem.hpp"
#include "gui/ControladorHistorico.hpp"
#include "gui/ControladorPastos.hpp"
#include "gui/ControladorPrincipal.hpp"
#include "gui/EstadoContagem.hpp"
#include "gui/GeradorImagemPng.hpp"
#include "gui/ViewContagemConsole.hpp"
#include "gui/ViewHistoricoConsole.hpp"
#include "gui/ViewMenuConsole.hpp"
#include "gui/ViewPastosConsole.hpp"

/**
 * @brief Motor de IA simulado: "detecta" a quantidade de animais escolhida.
 *
 * Ainda não há motor real (YOLO/OpenCV).
 */
class MotorSimulado : public contagem_gado::MotorVisao,
                      public contagem_gado::IMotorConfiguravel {
public:
    /** @brief Cria o motor, que começa detectando nenhum animal. */
    MotorSimulado() : animais(0) {}

    /**
     * @brief Define quantos animais as próximas análises detectam.
     * @param quantidade Quantidade de animais.
     */
    void definirQuantidade(int quantidade) override { animais = quantidade; }

    /** @brief Produz uma contagem com a quantidade definida. */
    bool detect(const Imagem& imagem, Contagem& contagem) override {
        Colecao<Retangulo> caixas;
        for (int i = 0; i < animais; ++i) {
            caixas.add(Retangulo(i * 10, i * 10, 10, 10));
        }
        contagem = Contagem(imagem, caixas, 0.5);
        return true;
    }

private:
    int animais; // Quantidade que as próximas análises detectam.
};

/**
 * @brief Monta o programa e atende um usuário por vez até ele pedir para sair.
 * @return 0 ao encerrar pelo menu.
 */
int main() {
    // Vivem durante todo o programa, mesmo quando o usuario e trocado
    ConsoleIO console;
    ViewMenuConsole viewMenu(console);
    ViewPastosConsole viewPastos(console);
    ViewContagemConsole viewContagem(console);
    ViewHistoricoConsole viewHistorico(console, viewPastos);
    MotorSimulado motor;
    GeradorImagemPng gerador;
    EstadoContagem estado;
    RegraTotalAteCapacidade regraTotal;   // regra de salvamento: o servico guarda so um ponteiro

    viewMenu.mostrarBoasVindas();

    ControladorPrincipal::Saida saida = ControladorPrincipal::Saida::TrocarUsuario;
    while (saida == ControladorPrincipal::Saida::TrocarUsuario) {
        const Usuario usuario = viewMenu.lerLogin();
        const Sessao sessao(usuario);

        // servicos e controladores sao refeitos a cada login
        ServicoPastos servicoPastos(sessao, RepositorioPastos::instancia());
        ServicoHistorico servicoHistorico(sessao, RepositorioHistorico::instancia(), RepositorioPastos::instancia());
        servicoHistorico.add(regraTotal);
        contagem_gado::ServicoContagem servicoContagem(sessao, motor);

        ControladorPastos pastos(servicoPastos, viewPastos);
        ControladorContagem contagem(servicoContagem, viewContagem, motor, gerador, estado);
        ControladorHistorico historico(servicoHistorico, servicoPastos, viewHistorico, estado);
        ControladorPrincipal principal(usuario, viewMenu, pastos, contagem, historico);

        saida = principal.executar();
    }
    return 0;
}