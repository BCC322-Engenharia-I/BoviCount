/**
 * @file ComandoSQLite.hpp
 * @brief Declaração da classe ComandoSQLite.
 */
#ifndef COMANDO_SQLITE_HPP
#define COMANDO_SQLITE_HPP

#include "core/Exportacao.hpp"
#include <string>
#include "sqlite/ConexaoSQLite.hpp"

struct sqlite3_stmt;

/**
 * @class ComandoSQLite
 * @brief Um comando SQL preparado, com parâmetros, que se finaliza sozinho (RAII).
 *
 * Os mapeadores usam esta classe para não repetir o ciclo preparar, vincular,
 * executar e finalizar do SQLite. Os índices dos parâmetros (@c ?) e das colunas
 * do resultado começam em 1 e em 0, respectivamente, como no SQLite.
 *
 * @note Não é copiável. Precisa viver menos que a ConexaoSQLite que a preparou.
 * @see ConexaoSQLite
 */
class BOVICOUNT_DATAACCESS_API ComandoSQLite {
private:
    sqlite3_stmt* comando; ///< Comando preparado.

public:
    /**
     * @brief Prepara um comando SQL.
     * @param conexao Conexão em que o comando será executado.
     * @param sql     Texto do comando, com @c ? nos parâmetros.
     * @throws std::runtime_error Se o SQL for inválido.
     */
    ComandoSQLite(const ConexaoSQLite& conexao, const std::string& sql);

    /** @brief Cópia proibida: o comando preparado é um recurso único. */
    ComandoSQLite(const ComandoSQLite&) = delete;

    /** @brief Atribuição proibida: o comando preparado é um recurso único. */
    ComandoSQLite& operator=(const ComandoSQLite&) = delete;

    /** @brief Finaliza o comando. */
    ~ComandoSQLite();

    /**
     * @brief Define o valor inteiro de um parâmetro.
     * @param indice Posição do @c ? no SQL, a partir de 1.
     * @param valor  Valor do parâmetro.
     */
    void vincular(int indice, int valor);

    /**
     * @brief Define o valor de texto de um parâmetro.
     * @param indice Posição do @c ? no SQL, a partir de 1.
     * @param valor  Valor do parâmetro (UTF-8).
     */
    void vincular(int indice, const std::string& valor);

    /**
     * @brief Executa o próximo passo do comando.
     * @return @c true se há uma linha de resultado para ler; @c false se o comando terminou.
     * @throws std::runtime_error Se o SQLite falhar.
     */
    bool proximo();

    /**
     * @brief Lê uma coluna inteira da linha atual.
     * @param coluna Posição da coluna, a partir de 0.
     * @return O valor da coluna.
     */
    int inteiro(int coluna) const;

    /**
     * @brief Lê uma coluna de texto da linha atual.
     * @param coluna Posição da coluna, a partir de 0.
     * @return O valor da coluna (vazio se for nulo).
     */
    std::string texto(int coluna) const;
};

#endif // COMANDO_SQLITE_HPP
