/**
 * @file IMotorConfiguravel.hpp
 * @brief Declaração da interface IMotorConfiguravel.
 */
#ifndef IMOTOR_CONFIGURAVEL_HPP
#define IMOTOR_CONFIGURAVEL_HPP


namespace contagem_gado {

/**
 * @class IMotorConfiguravel
 * @brief Contrato de um motor simulado, cuja quantidade detectada pode ser escolhida.
 *
 * Fica separada de MotorVisao porque um motor real não permite escolher o
 * resultado. O motor simulado implementa as duas interfaces.
 *
 * @see MotorVisao
 */
class IMotorConfiguravel {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IMotorConfiguravel() = default;

    /**
     * @brief Define quantos animais as próximas análises devem detectar.
     * @param animais Quantidade de animais.
     */
    virtual void definirQuantidade(int animais) = 0;
};

} // namespace contagem_gado

#endif // IMOTOR_CONFIGURAVEL_HPP