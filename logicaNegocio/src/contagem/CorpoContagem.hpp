/**
 * @file CorpoContagem.hpp
 * @brief Definição interna do corpo compartilhado de Contagem.
 */
#ifndef CORPO_CONTAGEM_HPP
#define CORPO_CONTAGEM_HPP

#include "core/Colecao.hpp"
#include "core/ObjetoContado.hpp"
#include "contagem/Imagem.hpp"
#include "contagem/Retangulo.hpp"

/**
 * @class CorpoContagem
 * @brief Dados imutáveis mantidos pelo handle Contagem.
 *
 * Esta classe é um detalhe interno da implementação de Contagem e não faz parte
 * da API exportada de logicaNegocio. Ela reúne a foto, as marcações e o tempo
 * gasto na análise. Seus membros são constantes para que várias Contagens
 * possam compartilhar o mesmo corpo com segurança.
 *
 * O corpo deriva de ObjetoContado para que Handle<CorpoContagem> controle seu
 * tempo de vida. Como o corpo é imutável, não é necessário copy-on-write.
 *
 * @note O cabeçalho é interno: fica em @c logicaNegocio/src/contagem/, fora da pasta de
 *       cabeçalhos públicos, e a classe não leva BOVICOUNT_LOGICA_API. Só o Contagem.cpp
 *       o inclui, além do teste unitário de Contagem, que inspeciona o estado interno.
 */
class CorpoContagem : public ObjetoContado {
public:
    const Imagem foto;                  ///< Foto analisada.
    const Colecao<Retangulo> marcacoes; ///< Uma marcação por animal.
    const double segundos;              ///< Tempo da análise, em segundos.

    /** @brief Cria um corpo vazio: sem foto, sem marcações e tempo 0. */
    CorpoContagem() : foto(), marcacoes(), segundos(0.0) {}

    /**
     * @brief Cria um corpo com o resultado de uma análise.
     * @param imagem Foto que foi analisada.
     * @param caixas Marcações encontradas na foto.
     * @param tempo Tempo gasto na análise, em segundos.
     */
    CorpoContagem(const Imagem& imagem, const Colecao<Retangulo>& caixas, double tempo)
        : foto(imagem), marcacoes(caixas), segundos(tempo) {}

    /** @brief Proibido: um corpo não se copia, quem copia é o handle Contagem. */
    CorpoContagem(const CorpoContagem&) = delete;

    /** @brief Proibido: um corpo não se copia, quem copia é o handle Contagem. */
    CorpoContagem& operator=(const CorpoContagem&) = delete;

    /** @brief Destrutor: apagado pelo Handle quando a última Contagem deixa de usá-lo. */
    ~CorpoContagem() override = default;
};

#endif // CORPO_CONTAGEM_HPP
