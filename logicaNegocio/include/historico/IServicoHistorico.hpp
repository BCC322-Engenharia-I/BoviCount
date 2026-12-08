/**
 * @file IServicoHistorico.hpp
 * @brief Declaração da interface IServicoHistorico.
 */
#ifndef ISERVICO_HISTORICO_HPP
#define ISERVICO_HISTORICO_HPP


#include "core/Colecao.hpp"
#include "core/Consulta.hpp"
#include "contagem/Contagem.hpp"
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
     * @return Contagens encontradas; vazia se não houver ou sem permissão.
     */
    virtual Colecao<Registro> query(const FiltroHistorico& filtro) = 0;

    /**
     * @brief Calcula o erro médio (em %) da contagem automática para o filtro.
     * @param filtro Período e, se quiser, pasto e funcionário.
     * @param taxa   Recebe a diferença média, em %; só é alterado quando o retorno é true.
     * @return @c true se calculou, @c false se sem permissão ou sem contagem utilizável.
     */
    virtual bool errorRate(const FiltroHistorico& filtro, double& taxa) = 0;
};

#endif // ISERVICO_HISTORICO_HPP
