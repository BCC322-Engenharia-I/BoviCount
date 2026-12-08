/**
 * @file IControladorHistorico.hpp
 * @brief Declaração da interface IControladorHistorico.
 */
#ifndef ICONTROLADOR_HISTORICO_HPP
#define ICONTROLADOR_HISTORICO_HPP


/**
 * @brief Contrato das ações de histórico disparadas pela interface com o usuário.
 *
 * Interface pura, sem atributos.
 *
 * @see IViewHistorico
 */
class IControladorHistorico {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IControladorHistorico() = default;

    /** @brief Salva a última contagem, após o usuário escolher o pasto e confirmar. */
    virtual void salvar() = 0;

    /** @brief Consulta as contagens salvas conforme o filtro informado. */
    virtual void consultar() = 0;

    /** @brief Calcula o erro médio da contagem conforme o filtro informado. */
    virtual void calcularErro() = 0;
};

#endif // ICONTROLADOR_HISTORICO_HPP