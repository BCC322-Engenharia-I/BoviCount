/**
 * @file RegraComposta.hpp
 * @brief Declaração do template RegraComposta, o composto do padrão Composite sobre Regra.
 */
#ifndef REGRA_COMPOSTA_H
#define REGRA_COMPOSTA_H

#include <cstddef>
#include <vector>
#include "core/Regra.hpp"

class TesteRegraComposta;

/**
 * @class RegraComposta
 * @brief Grupo de regras tratado como uma regra só (padrão Composite).
 *
 * É ao mesmo tempo uma Regra<T> (o componente) e um contêiner de Regra<T> (as filhas). As
 * filhas podem ser regras simples (as folhas) ou outros compostos. allows() só aceita se
 * todas as filhas aceitarem, e para na primeira que recusa.
 *
 * Como o composto é uma Regra<T>, um serviço o registra com o mesmo add() de uma regra
 * simples e não precisa saber que é um grupo:
 *
 * @code
 * RegraCapacidadeMaximaPasto capacidade;
 * RegraNomeMinimoPasto nome;
 * RegraComposta<DadosPasto> regrasDePasto;
 * regrasDePasto.add(capacidade);
 * regrasDePasto.add(nome);
 * servicoPastos.add(regrasDePasto);  // um único add() para o grupo
 * @endcode
 *
 * Um composto vazio aceita tudo, porque nenhuma filha recusa.
 *
 * @note Como os serviços, o composto guarda só ponteiros para as filhas e não é dono delas:
 *       as filhas devem viver mais que o composto. A cópia é rasa: o composto copiado aponta
 *       para as mesmas filhas.
 * @note Template só de cabeçalho, por isso não usa macro de exportação.
 *
 * @tparam T Tipo dos dados avaliados.
 * @see Regra
 */
template <class T>
class RegraComposta : public Regra<T> {
    friend class TesteRegraComposta;
private:
    std::vector<const Regra<T>*> filhas; ///< Regras do grupo, na ordem do add() (não é dono).

public:
    /** @brief Cria um composto vazio, que aceita tudo. */
    RegraComposta() : filhas() {}

    /** @brief Construtor de cópia: o novo composto aponta para as mesmas filhas. */
    RegraComposta(const RegraComposta&) = default;

    /**
     * @brief Atribuição por cópia: passa a apontar para as mesmas filhas de @p outro.
     * @return Este composto.
     */
    RegraComposta& operator=(const RegraComposta&) = default;

    /** @brief Destrutor: não destrói as filhas, que não são do composto. */
    ~RegraComposta() override = default;

    /**
     * @brief Acrescenta uma regra ao grupo.
     *
     * Acrescentar o próprio composto é ignorado, porque allows() chamaria a si mesmo sem
     * fim. Ciclos mais longos (A dentro de B e B dentro de A) não são detectados e não devem
     * ser montados.
     *
     * @param regra Regra simples ou outro composto; deve viver mais que este composto.
     */
    void add(const Regra<T>& regra) {
        if (&regra != this) filhas.push_back(&regra);
    }

    /**
     * @brief Avalia os dados com todas as filhas.
     * @param dados Dados a avaliar.
     * @return @c true se todas as filhas aceitam (ou se não há filhas); @c false na primeira
     *         que recusa.
     */
    bool allows(const T& dados) const override {
        for (std::size_t i = 0; i < filhas.size(); ++i) {
            if (!filhas[i]->allows(dados)) return false;
        }
        return true;
    }
};

#endif // REGRA_COMPOSTA_H
