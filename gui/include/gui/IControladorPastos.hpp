/**
 * @file IControladorPastos.hpp
 * @brief Declaração da interface IControladorPastos.
 */
#ifndef ICONTROLADOR_PASTOS_HPP
#define ICONTROLADOR_PASTOS_HPP


/**
 * @brief Contrato das ações de pastos disparadas pela interface com o usuário.
 *
 * Interface pura, sem atributos. Cada operação conduz um caso de uso completo:
 * pede as entradas à view, chama o serviço e manda exibir o resultado.
 *
 * @see IViewPastos
 */
class IControladorPastos {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IControladorPastos() = default;

    /** @brief Cadastra um pasto com os dados informados pelo usuário. */
    virtual void cadastrar() = 0;

    /** @brief Consulta os pastos pelo nome informado pelo usuário. */
    virtual void consultar() = 0;

    /** @brief Mostra os pastos e edita o escolhido. */
    virtual void editar() = 0;

    /** @brief Mostra os pastos e remove o escolhido. */
    virtual void remover() = 0;
};

#endif // ICONTROLADOR_PASTOS_HPP