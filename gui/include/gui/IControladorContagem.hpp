/**
 * @file IControladorContagem.hpp
 * @brief Declaração da interface IControladorContagem.
 */
#ifndef ICONTROLADOR_CONTAGEM_HPP
#define ICONTROLADOR_CONTAGEM_HPP


/**
 * @brief Contrato das ações de contagem disparadas pela interface com o usuário.
 *
 * Interface pura, sem atributos.
 *
 * @see IViewContagem
 */
class IControladorContagem {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IControladorContagem() = default;

    /** @brief Conta os animais da foto escolhida pelo usuário, sem salvar. */
    virtual void contar() = 0;

    /** @brief Cria uma imagem de teste com o nome e as dimensões informados. */
    virtual void criarImagem() = 0;
};

#endif // ICONTROLADOR_CONTAGEM_HPP