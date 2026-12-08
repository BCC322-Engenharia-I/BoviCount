/**
 * @file FabricaServicos.hpp
 * @brief Declaração da classe FabricaServicos.
 */
#ifndef FABRICA_SERVICOS_HPP
#define FABRICA_SERVICOS_HPP

#include "core/Exportacao.hpp"
#include "contagem_gado/contagem_gado.h"
#include "fabrica/IFabricaServicos.hpp"
#include "historico/IRepositorioHistorico.hpp"
#include "pasto/IRepositorioPastos.hpp"

/**
 * @class FabricaServicos
 * @brief Monta os serviços sobre os repositórios e o motor injetados.
 *
 * Conhece só as interfaces: quem compõe o programa escolhe as implementações. Todos os
 * serviços criados compartilham os mesmos repositórios e o mesmo motor.
 *
 * @note Não é copiável. Não é dona dos objetos injetados.
 */
class BOVICOUNT_LOGICA_API FabricaServicos : public IFabricaServicos {
private:
    friend class TesteFabricaServicos; ///< Acesso do teste unitário (test_unit_fabrica_servicos.cpp).

    IRepositorioPastos& repositorioPastos;       ///< Repositório de pastos injetado.
    IRepositorioHistorico& repositorioHistorico; ///< Repositório do histórico injetado.
    contagem_gado::MotorVisao& motor;            ///< Motor de visão injetado.

public:
    /**
     * @brief Cria a fábrica. Os três objetos devem viver mais que ela e que os serviços criados.
     * @param repositorioPastos    Onde os pastos ficam guardados.
     * @param repositorioHistorico Onde as contagens ficam guardadas.
     * @param motor                Motor de visão usado na contagem.
     */
    FabricaServicos(IRepositorioPastos& repositorioPastos,
                    IRepositorioHistorico& repositorioHistorico,
                    contagem_gado::MotorVisao& motor);

    /** @brief Cópia proibida: a fábrica está ligada aos objetos injetados. */
    FabricaServicos(const FabricaServicos&) = delete;

    /** @brief Atribuição proibida: a fábrica está ligada aos objetos injetados. */
    FabricaServicos& operator=(const FabricaServicos&) = delete;

    /** @brief Destrutor. */
    ~FabricaServicos() override = default;

    /**
     * @brief Cria um ServicoPastos.
     * @param sessao Quem vai usar o serviço.
     * @return Serviço novo.
     */
    std::unique_ptr<IServicoPastos> criarServicoPastos(const Sessao& sessao) override;

    /**
     * @brief Cria um ServicoHistorico.
     * @param sessao Quem vai usar o serviço.
     * @return Serviço novo.
     */
    std::unique_ptr<IServicoHistorico> criarServicoHistorico(const Sessao& sessao) override;

    /**
     * @brief Cria um ServicoContagem.
     * @param sessao Quem vai usar o serviço.
     * @return Serviço novo.
     */
    std::unique_ptr<contagem_gado::IServicoContagem>
        criarServicoContagem(const Sessao& sessao) override;
};

#endif // FABRICA_SERVICOS_HPP
