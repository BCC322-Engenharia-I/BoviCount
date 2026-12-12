/**
 * @file ObjetoContado.hpp
 * @brief Declaração da classe ObjetoContado, base dos corpos usados com Handle.
 */
#ifndef OBJETOCONTADO_H
#define OBJETOCONTADO_H

class TesteObjetoContado;

/**
 * @class ObjetoContado
 * @brief Base que guarda o contador de referências de um corpo (idioma Counted Object).
 *
 * Um corpo compartilhado por vários Handle precisa saber quantos handles o usam, para ser
 * apagado quando o último deixar de usá-lo. Esta classe guarda essa contagem; quem a atualiza
 * é o Handle, chamando adquirir() e liberar().
 *
 * O contador nasce em 0, porque o corpo ainda não pertence a nenhum handle. É o primeiro
 * Handle que o leva a 1.
 *
 * @note Um corpo não se copia (a cópia é proibida): quem copia é o Handle, que compartilha o
 *       mesmo corpo. Por isso os corpos devem ser imutáveis depois de criados, e não há
 *       copy-on-write: sem escrita compartilhada não há o que separar.
 */
class ObjetoContado {
    friend class TesteObjetoContado;
private:
    int contador; ///< Quantos handles usam este corpo.

public:
    /** @brief Cria o corpo sem nenhuma referência (contador em 0). */
    ObjetoContado() : contador(0) {}

    /** @brief Proibido: um corpo não se copia, quem copia é o Handle. */
    ObjetoContado(const ObjetoContado&) = delete;

    /** @brief Proibido: um corpo não se copia, quem copia é o Handle. */
    ObjetoContado& operator=(const ObjetoContado&) = delete;

    /** @brief Destrutor virtual, para apagar o corpo pela base. */
    virtual ~ObjetoContado() {}

    /** @brief Registra mais um handle usando o corpo (contador + 1). */
    void adquirir() { ++contador; }

    /**
     * @brief Registra um handle a menos usando o corpo (contador - 1).
     * @return @c true se o contador chegou a zero, ou seja, o corpo deve ser apagado.
     */
    bool liberar() { return --contador == 0; }

    /**
     * @brief Informa quantos handles usam o corpo.
     * @return Valor atual do contador.
     */
    int referencias() const { return contador; }
};

#endif // OBJETOCONTADO_H
