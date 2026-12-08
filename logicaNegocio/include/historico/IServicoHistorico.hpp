/**
 * @file IServicoHistorico.hpp
 * @brief Declaração da interface IServicoHistorico.
 */
#ifndef ISERVICO_HISTORICO_HPP
#define ISERVICO_HISTORICO_HPP


#include "core/Colecao.hpp"
#include "core/Consulta.hpp"
#include "core/Regra.hpp"
#include "contagem/Contagem.hpp"
#include "historico/DadosSalvamento.hpp"
#include "historico/FiltroHistorico.hpp"
#include "historico/Registro.hpp"

/**
 * @class IServicoHistorico
 * @brief Contrato do serviço de histórico de contagens (salvar, consultar e medir o erro).
 *
 * Interface pura: sem atributos nem construtores. Também é uma Consulta: as
 * contagens salvas são buscadas com query(filtro).
 *
 * @see ServicoHistorico
 */
class IServicoHistorico : public Consulta<Registro, FiltroHistorico> {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IServicoHistorico() = default;

    /**
     * @brief Salva uma contagem confirmada no histórico.
     * @param contagem        Resultado da análise da foto.
     * @param idPasto         Pasto em que a contagem foi feita.
     * @param totalConfirmado Total confirmado (ou corrigido) pelo usuário; não pode ser negativo.
     * @param registro        Recebe a contagem salva; só é alterado quando o retorno é true.
     * @return @c true se salvou, @c false se recusou.
     */
    virtual bool save(const Contagem& contagem, int idPasto,
                      int totalConfirmado, Registro& registro) = 0;

    /**
     * @brief Consulta as contagens salvas da fazenda do usuário.
     * @param filtro Período e, se quiser, pasto e funcionário.
     * @return Contagens encontradas; vazia se não houver, sem permissão ou se uma regra recusar.
     */
    virtual Colecao<Registro> query(const FiltroHistorico& filtro) = 0;

    /**
     * @brief Calcula o erro médio (em %) da contagem automática para o filtro.
     * @param filtro Período e, se quiser, pasto e funcionário.
     * @param taxa   Recebe a diferença média, em %; só é alterado quando o retorno é true.
     * @return @c true se calculou, @c false se sem permissão, se uma regra recusar o filtro
     *         ou sem contagem utilizável.
     */
    virtual bool errorRate(const FiltroHistorico& filtro, double& taxa) = 0;

    /**
     * @brief Liga ao salvamento uma regra própria da fazenda.
     * @param regra Regra consultada por save(); não é copiada e deve viver mais que o serviço.
     */
    virtual void add(const Regra<DadosSalvamento>& regra) = 0;

    /**
     * @brief Liga à consulta uma regra própria da fazenda.
     * @param regra Regra consultada por query() e errorRate(); não é copiada e deve viver
     *              mais que o serviço.
     */
    virtual void add(const Regra<FiltroHistorico>& regra) = 0;
};

#endif // ISERVICO_HISTORICO_HPP
