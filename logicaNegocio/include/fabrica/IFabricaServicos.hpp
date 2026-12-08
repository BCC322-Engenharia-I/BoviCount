/**
 * @file IFabricaServicos.hpp
 * @brief Declaração da interface IFabricaServicos.
 */
#ifndef IFABRICA_SERVICOS_HPP
#define IFABRICA_SERVICOS_HPP

#include <memory>
#include "contagem_gado/IServicoContagem.hpp"
#include "historico/IServicoHistorico.hpp"
#include "pasto/IServicoPastos.hpp"
#include "usuario/Sessao.hpp"

/**
 * @class IFabricaServicos
 * @brief Contrato da fábrica da camada de lógica de negócio (Abstract Factory).
 *
 * Cada chamada devolve um serviço novo, ligado à sessão informada e sem nenhuma regra
 * registrada. Os serviços não devem viver mais que a fábrica nem que os objetos
 * injetados nela.
 *
 * @see FabricaServicos
 */
class IFabricaServicos {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IFabricaServicos() = default;

    /**
     * @brief Cria um serviço de pastos.
     * @param sessao Quem vai usar o serviço.
     * @return Serviço novo; o chamador é o dono dele.
     */
    virtual std::unique_ptr<IServicoPastos> criarServicoPastos(const Sessao& sessao) = 0;

    /**
     * @brief Cria um serviço de histórico.
     * @param sessao Quem vai usar o serviço.
     * @return Serviço novo; o chamador é o dono dele.
     */
    virtual std::unique_ptr<IServicoHistorico> criarServicoHistorico(const Sessao& sessao) = 0;

    /**
     * @brief Cria um serviço de contagem.
     * @param sessao Quem vai usar o serviço.
     * @return Serviço novo; o chamador é o dono dele.
     */
    virtual std::unique_ptr<contagem_gado::IServicoContagem>
        criarServicoContagem(const Sessao& sessao) = 0;
};

#endif // IFABRICA_SERVICOS_HPP
