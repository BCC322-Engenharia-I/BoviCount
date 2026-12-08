/**
 * @file Iterador.hpp
 * @brief Declaração da classe Iterador.
 */
#ifndef ITERADOR_H
#define ITERADOR_H

#include <cstddef>
#include <vector>

class TesteIterador;

/**
 * @class Iterador
 * @brief Percorre uma lista de resultados, um item de cada vez.
 *
 * Guarda uma cópia dos itens, então continua válido mesmo que a Colecao de origem
 * deixe de existir.
 *
 * @tparam T Tipo dos itens.
 */
template <class T>
class Iterador {
private:
    friend class TesteIterador;
    std::vector<T> itens; ///< Cópia dos itens percorridos.
    std::size_t posicao;  ///< Índice do próximo item.

public:
    /** @brief Proibido: sem lista não há o que percorrer. */
    Iterador() = delete;

    /**
     * @brief Cria um iterador no início da lista.
     * @param itens Lista a copiar.
     */
    explicit Iterador(const std::vector<T>& itens) : itens(itens), posicao(0) {}

    /** @brief Construtor de cópia: copia a lista e a posição. */
    Iterador(const Iterador&) = default;

    /** @brief Atribuição por cópia: copia a lista e a posição. */
    Iterador& operator=(const Iterador&) = default;

    /** @brief Destrutor. */
    ~Iterador() = default;

    /**
     * @brief Informa se ainda há item para ver.
     * @return @c true se next() pode ser chamado.
     */
    bool hasNext() const { return posicao < itens.size(); }

    /**
     * @brief Devolve o próximo item e avança. Chamar somente se hasNext() for true.
     * @return Referência ao item, válida enquanto o iterador existir.
     */
    const T& next() { return itens[posicao++]; }
};

#endif // ITERADOR_H
