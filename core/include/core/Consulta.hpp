/**
 * @file Consulta.hpp
 * @brief Declaração da interface Consulta.
 */
#ifndef CONSULTA_H
#define CONSULTA_H

#include "core/Colecao.hpp"

/**
 * @class Consulta
 * @brief Modelo comum a toda busca do sistema: sempre query(filtro).
 * @tparam T Tipo dos resultados.
 * @tparam F Tipo do filtro.
 */
template <class T, class F>
class Consulta {
public:
    /** @brief Destrutor virtual. */
    virtual ~Consulta() {}

    /**
     * @brief Busca os itens que atendem ao filtro.
     * @param filtro O que buscar.
     * @return Resultados; vazia se nada for encontrado ou se a busca for recusada.
     */
    virtual Colecao<T> query(const F& filtro) = 0;
};

#endif // CONSULTA_H
