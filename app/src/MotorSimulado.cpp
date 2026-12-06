/**
 * @file MotorSimulado.cpp
 * @brief Implementação da classe MotorSimulado.
 */
#include "app/MotorSimulado.hpp"
#include "core/Colecao.hpp"
#include "contagem/Retangulo.hpp"

MotorSimulado::MotorSimulado() : animais(0) {}

void MotorSimulado::definirQuantidade(int quantidade) { animais = quantidade; }

bool MotorSimulado::detect(const Imagem& imagem, Contagem& contagem) {
    Colecao<Retangulo> caixas;
    for (int i = 0; i < animais; ++i) {
        caixas.add(Retangulo(i * 10, i * 10, 10, 10));
    }
    contagem = Contagem(imagem, caixas, 0.5);
    return true;
}
