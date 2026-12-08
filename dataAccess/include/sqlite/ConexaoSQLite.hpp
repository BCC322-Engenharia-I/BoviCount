/**
 * @file ConexaoSQLite.hpp
 * @brief Declaração da classe ConexaoSQLite.
 */
#ifndef CONEXAO_SQLITE_HPP
#define CONEXAO_SQLITE_HPP

#include "core/Exportacao.hpp"
#include <string>

struct sqlite3;

/**
 * @class ConexaoSQLite
 * @brief Conexão com um arquivo SQLite, aberta e fechada automaticamente (RAII).
 *
 * O construtor abre o arquivo (criando-o se não existir) e garante que o esquema
 * do BoviCount exista; o destrutor fecha a conexão. Quem a usa (os mapeadores)
 * só guarda uma referência: a dona da conexão é a fábrica de repositórios.
 *
 * Esquema criado na primeira execução:
 *
 * | Tabela     | Colunas                                                                                                                                  |
 * |------------|------------------------------------------------------------------------------------------------------------------------------------------|
 * | `pasto`    | `id` (autoincremento), `id_propriedade`, `nome`, `localizacao`, `capacidade`, `com_contagem`                                             |
 * | `registro` | `id` (autoincremento), `id_propriedade`, `data_hora`, `id_operador`, `id_pasto`, `total_automatico`, `total_confirmado`, `caminho_imagem` |
 *
 * O autoincremento garante que um número já usado nunca é reaproveitado, nem
 * depois de o programa ser fechado e reaberto.
 *
 * @note Não é copiável: a conexão é um recurso único.
 * @see MapeadorPasto
 * @see MapeadorRegistro
 */
class BOVICOUNT_DATAACCESS_API ConexaoSQLite {
private:
    sqlite3* banco; ///< Conexão aberta com o arquivo.

    /** @brief Cria as tabelas que ainda não existem. */
    void criarEsquema();

public:
    /**
     * @brief Abre o arquivo e cria o esquema se for preciso.
     * @param caminho Caminho do arquivo do banco (UTF-8). Criado se não existir.
     * @throws std::runtime_error Se o arquivo não puder ser aberto ou o esquema não puder ser criado.
     */
    explicit ConexaoSQLite(const std::string& caminho);

    /** @brief Cópia proibida: a conexão é um recurso único. */
    ConexaoSQLite(const ConexaoSQLite&) = delete;

    /** @brief Atribuição proibida: a conexão é um recurso único. */
    ConexaoSQLite& operator=(const ConexaoSQLite&) = delete;

    /** @brief Fecha a conexão. */
    ~ConexaoSQLite();

    /**
     * @brief Executa um comando SQL que não devolve linhas.
     * @param sql Comando a executar.
     * @throws std::runtime_error Se o SQLite recusar o comando.
     */
    void executar(const std::string& sql);

    /**
     * @brief Identificador gerado pelo último @c INSERT desta conexão.
     * @return O número da última linha inserida.
     */
    long long ultimoIdInserido() const;

    /**
     * @brief Quantas linhas o último comando de escrita alterou.
     * @return Número de linhas inseridas, alteradas ou apagadas pelo último comando.
     */
    int linhasAlteradas() const;

    /**
     * @brief Conexão nativa, para a preparação de comandos (uso de ComandoSQLite).
     * @return Ponteiro para a conexão do SQLite.
     */
    sqlite3* nativa() const;
};

#endif // CONEXAO_SQLITE_HPP
