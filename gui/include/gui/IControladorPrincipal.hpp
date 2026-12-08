/**
 * @file IControladorPrincipal.hpp
 * @brief Declaração da interface IControladorPrincipal.
 */
#ifndef ICONTROLADOR_PRINCIPAL_HPP
#define ICONTROLADOR_PRINCIPAL_HPP


/**
 * @brief Contrato do controlador que conduz o menu principal de um usuário logado.
 *
 * Interface pura, sem atributos. Vale para uma sessão: executar() atende o menu
 * até o usuário pedir para trocar de usuário ou sair, e o motivo do término
 * informa a quem montou os objetos se deve fazer um novo login.
 *
 * @see ControladorPrincipal
 * @see IFabricaGui
 */
class IControladorPrincipal {
public:
    /** @brief Por que o menu terminou. */
    enum class Saida {
        TrocarUsuario, ///< O usuário pediu um novo login.
        Encerrar       ///< O usuário pediu para sair do programa.
    };

    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IControladorPrincipal() = default;

    /**
     * @brief Mostra o menu e atende as opções até o usuário trocar ou sair.
     * @return Motivo do término.
     */
    virtual Saida executar() = 0;
};

#endif // ICONTROLADOR_PRINCIPAL_HPP
