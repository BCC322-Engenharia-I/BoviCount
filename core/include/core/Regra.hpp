/**
 * @file Regra.hpp
 * @brief Declaração da interface Regra, o ponto de extensão dos serviços.
 */
#ifndef REGRA_H
#define REGRA_H

class TesteRegra;

/**
 * @class Regra
 * @brief Condição própria de uma fazenda, consultada por um serviço.
 *
 * A aplicação cliente herda desta classe, implementa allows() e registra a regra com o
 * add() do serviço. Com várias regras, todas precisam aceitar.
 *
 * | Tipo            | Serviço          | Quando é consultada       |
 * |-----------------|------------------|---------------------------|
 * | DadosPasto      | IServicoPastos   | create() e update()       |
 * | DadosSalvamento | IServicoHistorico| save()                    |
 * | FiltroHistorico | IServicoHistorico| query() e errorRate()     |
 * | Contagem        | IServicoContagem | countByImage()            |
 *
 * @note O serviço guarda só um ponteiro: a regra deve viver mais que ele.
 *
 * @tparam T Tipo dos dados avaliados.
 */
template <class T>
class Regra {
    friend class TesteRegra;
public:
    /** @brief Destrutor virtual, para destruir regras por esta interface. */
    virtual ~Regra() {}

    /**
     * @brief Avalia os dados.
     * @param dados Dados a avaliar.
     * @return @c true se a regra aceita, @c false se recusa.
     */
    virtual bool allows(const T& dados) const = 0;
};

#endif // REGRA_H
