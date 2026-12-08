/**
 * @file Colecao.hpp
 * @brief Declaração da classe Colecao.
 */
#ifndef COLECAO_H
#define COLECAO_H

#include <vector>
#include "core/Iterador.hpp"

class TesteColecao;

/**
 * @class Colecao
 * @brief Lista de resultados de uma consulta (pastos, contagens salvas etc.).
 * @tparam T Tipo dos itens.
 */
template <class T>
class Colecao {
private:
    friend class TesteColecao;
    std::vector<T> itens; ///< Itens da lista.

public:
    /** @brief Cria uma lista vazia. */
    Colecao() : itens() {}

    /** @brief Construtor de cópia: copia os itens. */
    Colecao(const Colecao&) = default;

    /** @brief Atribuição por cópia: copia os itens. */
    Colecao& operator=(const Colecao&) = default;

    /** @brief Destrutor. */
    ~Colecao() = default;

    /**
     * @brief Acrescenta um item ao fim da lista.
     * @param item Item a copiar.
     */
    void add(const T& item) { itens.push_back(item); }

    /**
     * @brief Permite percorrer a lista.
     * @return Iterador sobre uma cópia dos itens atuais.
     */
    Iterador<T> iterator() const { return Iterador<T>(itens); }

    /**
     * @brief Quantidade de itens.
     * @return Número de itens (0 = lista vazia).
     */
    int size() const { return static_cast<int>(itens.size()); }
};

#endif // COLECAO_H
