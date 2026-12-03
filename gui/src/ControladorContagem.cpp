/**
 * @file ControladorContagem.cpp
 * @brief Implementação da classe ControladorContagem.
 */
#include "gui/ControladorContagem.hpp"

ControladorContagem::ControladorContagem(contagem_gado::IServicoContagem& servico,
                                         IViewContagem& view,
                                         contagem_gado::IMotorConfiguravel& motor,
                                         IGeradorImagem& gerador,
                                         EstadoContagem& estado)
    : servico(servico), view(view), motor(motor), gerador(gerador), estado(estado) {}

void ControladorContagem::contar() {
    const std::string caminho = view.lerCaminhoImagem();
    motor.definirQuantidade(view.lerQuantidadeAnimais());

    Contagem resultado;
    const bool ok = servico.countByImage(Imagem(caminho), resultado);
    view.mostrarResultado(ok);

    if (ok) {
        estado.guardar(resultado);
        view.mostrarContagem(resultado);
    }
}

void ControladorContagem::criarImagem() {
    const std::string nome = view.lerNomeArquivo();
    const int largura = view.lerLargura();
    const int altura = view.lerAltura();

    if (gerador.gerar(nome, largura, altura)) {
        view.mostrarImagemCriada(nome, largura, altura);
    } else {
        view.mostrarFalhaCriacao();
    }
}