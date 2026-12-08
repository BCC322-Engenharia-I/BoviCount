/**
 * @file EstadoContagem.hpp
 * @brief Declaração da classe EstadoContagem.
 */
#ifndef ESTADO_CONTAGEM_HPP
#define ESTADO_CONTAGEM_HPP


#include "core/Exportacao.hpp"
#include "contagem/Contagem.hpp"

/**
 * @brief Guarda a última contagem analisada, que ainda pode ser salva.
 *
 * É compartilhado entre o controlador de contagem (que guarda) e o de
 * histórico (que salva), sem que um precise conhecer o outro. Só guarda dados:
 * não valida nem decide nada.
 *
 * @see Contagem
 */
class BOVICOUNT_GUI_API EstadoContagem {
public:
    /** @brief Cria o estado sem nenhuma contagem. */
    EstadoContagem();

    /** @brief Construtor de cópia: copia a contagem guardada, se houver. */
    EstadoContagem(const EstadoContagem&) = default;

    /** @brief Atribuição por cópia: copia a contagem guardada, se houver. */
    EstadoContagem& operator=(const EstadoContagem&) = default;

    /** @brief Destrutor. */
    ~EstadoContagem() = default;

    /**
     * @brief Guarda uma contagem, substituindo a anterior.
     * @param contagem Resultado de uma análise bem-sucedida.
     */
    void guardar(const Contagem& contagem);

    /**
     * @brief Informa se já houve alguma contagem.
     * @return @c true se guardar() já foi chamado.
     */
    bool existe() const;

    /**
     * @brief Última contagem guardada.
     * @return A contagem; é uma Contagem vazia se existe() for @c false.
     */
    Contagem ultima() const;

private:
    friend class TesteEstadoContagem; ///< Acesso do teste unitário (test_unit_estado_contagem.cpp).

    Contagem contagem; ///< Última contagem guardada.
    bool preenchido;   ///< Já houve alguma contagem?
};

#endif // ESTADO_CONTAGEM_HPP