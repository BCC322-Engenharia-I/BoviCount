/**
 * @file MotorSimulado.cpp
 * @brief Implementação da classe MotorSimulado.
 */
#include "app/MotorSimulado.hpp"
#include "core/Colecao.hpp"
#include "contagem/Retangulo.hpp"

/** @copydoc MotorSimulado::MotorSimulado() */
MotorSimulado::MotorSimulado() : animais(0) {}

/** @copydoc MotorSimulado::definirQuantidade() */
void MotorSimulado::definirQuantidade(int quantidade) { animais = quantidade; }

/** @copydoc MotorSimulado::detect() */
bool MotorSimulado::detect(const Imagem& imagem, Contagem& contagem) {
    Colecao<Retangulo> caixas;
    for (int i = 0; i < animais; ++i) {
        caixas.add(Retangulo(i * 10, i * 10, 10, 10));
    }
    contagem = Contagem(imagem, caixas, 0.5);
    return true;
}
