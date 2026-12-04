/**
 * @file MotorSimulado.hpp
 * @brief Declaração da classe MotorSimulado.
 */
#ifndef MOTOR_SIMULADO_HPP
#define MOTOR_SIMULADO_HPP

#include "contagem/Contagem.hpp"
#include "contagem/Imagem.hpp"
#include "contagem_gado/IMotorConfiguravel.hpp"
#include "contagem_gado/contagem_gado.h"

/**
 * @brief Motor de IA simulado: "detecta" a quantidade de animais escolhida.
 *
 * Ainda não há motor real (YOLO/OpenCV). Implementa MotorVisao, usada pelo ServicoContagem,
 * e IMotorConfiguravel, usada pelo controlador de contagem para escolher o resultado.
 * É montado pelo main e injetado nos dois.
 *
 * @see contagem_gado::MotorVisao
 * @see contagem_gado::IMotorConfiguravel
 */
class MotorSimulado : public contagem_gado::MotorVisao,
                      public contagem_gado::IMotorConfiguravel {
private:
    int animais; ///< Quantidade de animais que as próximas análises detectam.

public:
    /** @brief Cria o motor, que começa detectando nenhum animal. */
    MotorSimulado();

    /** @brief Cópia proibida: o motor é compartilhado por referência entre o serviço e o controlador. */
    MotorSimulado(const MotorSimulado&) = delete;

    /** @brief Atribuição proibida: o motor é compartilhado por referência entre o serviço e o controlador. */
    MotorSimulado& operator=(const MotorSimulado&) = delete;

    /** @brief Destrutor. */
    ~MotorSimulado() override = default;

    /**
     * @brief Define quantos animais as próximas análises detectam.
     * @param quantidade Quantidade de animais.
     */
    void definirQuantidade(int quantidade) override;

    /**
     * @brief Produz uma contagem com a quantidade definida.
     * @param imagem   Imagem a ser analisada (só o caminho é usado).
     * @param contagem Recebe a contagem, com uma marcação para cada animal.
     * @return Sempre @c true.
     */
    bool detect(const Imagem& imagem, Contagem& contagem) override;
};

#endif // MOTOR_SIMULADO_HPP
