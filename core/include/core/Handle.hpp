/**
 * @file Handle.hpp
 * @brief Declaração do template Handle, o lado "handle" do idioma Handle-Body.
 */
#ifndef HANDLE_H
#define HANDLE_H

#include <type_traits>
#include "core/ObjetoContado.hpp"

class TesteHandle;

/**
 * @class Handle
 * @brief Referência de valor para um corpo compartilhado e contado (idioma Handle-Body).
 *
 * O Handle é o que o código cliente guarda, copia e passa adiante. O corpo, uma classe que
 * herda de ObjetoContado, fica por trás e guarda os dados. Copiar um Handle não copia o
 * corpo: os dois handles passam a compartilhá-lo, e só o contador de referências sobe. O corpo
 * é apagado quando o último handle que o usa é destruído.
 *
 * Com isso, o cabeçalho de uma classe que é handle só precisa de um ponteiro, e a
 * representação (o corpo) pode ficar escondida no .cpp.
 *
 * @par Por que não há copy-on-write
 * Os corpos são imutáveis: depois de criados, ninguém os altera. Compartilhar um corpo
 * imutável é seguro e não exige separar uma cópia na escrita.
 *
 * @note Template só de cabeçalho, por isso não usa macro de exportação.
 * @note O Handle assume a posse do ponteiro recebido, que deve vir de @c new e não pode ser
 *       nulo. Quem o criou não deve apagá-lo.
 *
 * @tparam Corpo Classe do corpo; deve derivar de ObjetoContado.
 */
template <class Corpo>
class Handle {
    friend class TesteHandle;
private:
    Corpo* corpo; ///< Corpo compartilhado (nunca nulo).

public:
    /**
     * @brief Cria um handle para um corpo novo, assumindo a posse dele.
     * @param corpo Corpo alocado com @c new, ainda sem outros handles.
     */
    explicit Handle(Corpo* corpo) : corpo(corpo) {
        // Dentro do construtor (e não no escopo da classe) para que Corpo possa estar
        // incompleto onde só se declara um Handle<Corpo>.
        static_assert(std::is_base_of<ObjetoContado, Corpo>::value,
                      "Handle<Corpo>: Corpo deve derivar de ObjetoContado");
        this->corpo->adquirir();
    }

    /** @brief Construtor de cópia: compartilha o corpo e incrementa o contador. */
    Handle(const Handle& outro) : corpo(outro.corpo) { corpo->adquirir(); }

    /**
     * @brief Atribuição: passa a compartilhar o corpo de @p outro.
     *
     * Adquire o corpo novo antes de liberar o antigo, o que trata a autoatribuição sem
     * teste especial.
     *
     * @param outro Handle cujo corpo será compartilhado.
     * @return Este handle.
     */
    Handle& operator=(const Handle& outro) {
        outro.corpo->adquirir();
        if (corpo->liberar()) delete corpo;
        corpo = outro.corpo;
        return *this;
    }

    /** @brief Destrutor: decrementa o contador e apaga o corpo se este era o último handle. */
    ~Handle() {
        if (corpo->liberar()) delete corpo;
    }

    /**
     * @brief Acessa os membros do corpo.
     * @return Ponteiro constante para o corpo.
     */
    const Corpo* operator->() const { return corpo; }

    /**
     * @brief Acessa o corpo.
     * @return Referência constante ao corpo.
     */
    const Corpo& operator*() const { return *corpo; }
};

#endif // HANDLE_H
