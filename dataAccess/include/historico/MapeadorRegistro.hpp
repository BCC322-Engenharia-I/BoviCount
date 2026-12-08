/**
 * @file MapeadorRegistro.hpp
 * @brief Declaração da classe MapeadorRegistro.
 */
#ifndef MAPEADOR_REGISTRO_HPP
#define MAPEADOR_REGISTRO_HPP

#include "core/Exportacao.hpp"
#include <string>
#include <vector>
#include "core/DataHora.hpp"
#include "historico/IRepositorioHistorico.hpp"
#include "historico/Registro.hpp"
#include "sqlite/ConexaoSQLite.hpp"

/**
 * @class MapeadorRegistro
 * @brief Repositório do histórico que grava no SQLite (padrão Data Mapper).
 *
 * Traduz as operações de IRepositorioHistorico para comandos SQL sobre a tabela
 * `registro` e monta objetos Registro a partir das linhas lidas. O comportamento
 * é o mesmo de RepositorioHistorico (em memória), mas os registros continuam
 * depois de o arquivo ser fechado e reaberto, e a numeração segue de onde parou.
 *
 * A data e a hora ficam no banco como texto `AAAA-MM-DD HH:MM:SS`.
 *
 * @note Não é copiável. A conexão é de outro objeto (a fábrica) e precisa viver
 *       mais que o mapeador.
 * @see RepositorioHistorico
 * @see FabricaRepositoriosSQLite
 */
class BOVICOUNT_DATAACCESS_API MapeadorRegistro : public IRepositorioHistorico {
private:
    friend class TesteMapeadorRegistro; ///< Acesso do teste unitário (test_unit_mapeador_registro.cpp).
    friend class TesteFabricaRepositorios; ///< Acesso do teste unitário (test_unit_fabrica_repositorios.cpp).

    ConexaoSQLite& conexao; ///< Conexão usada para ler e gravar (pertence à fábrica).

public:
    /**
     * @brief Cria o mapeador sobre uma conexão já aberta.
     * @param conexao Conexão do banco; precisa viver mais que o mapeador.
     */
    explicit MapeadorRegistro(ConexaoSQLite& conexao);

    /** @brief Cópia proibida: o mapeador usa uma conexão que não pode ser duplicada. */
    MapeadorRegistro(const MapeadorRegistro&) = delete;

    /** @brief Atribuição proibida: o mapeador usa uma conexão que não pode ser duplicada. */
    MapeadorRegistro& operator=(const MapeadorRegistro&) = delete;

    /** @brief Destrutor. */
    ~MapeadorRegistro() = default;

    /**
     * @brief Guarda um registro novo e o devolve.
     *
     * O número do registro é definido pelo banco (sequencial, a partir de 1).
     *
     * @param dataHora        Momento em que a contagem foi salva.
     * @param idOperador      Usuário que contou.
     * @param idPasto         Pasto contado.
     * @param totalAutomatico Total calculado pelo sistema.
     * @param totalConfirmado Total confirmado pelo usuário.
     * @param caminhoImagem   Foto com as marcações.
     * @param idPropriedade   Fazenda a que o registro pertence.
     * @return O registro guardado, já com o seu número.
     * @throws std::runtime_error Se o banco falhar.
     */
    Registro inserir(const DataHora& dataHora, int idOperador, int idPasto,
                     int totalAutomatico, int totalConfirmado,
                     const std::string& caminhoImagem, int idPropriedade);

    /**
     * @brief Lista os registros de uma fazenda.
     * @param idPropriedade Fazenda desejada.
     * @return Os registros dessa fazenda, na ordem em que foram salvos (vazio se não houver).
     * @throws std::runtime_error Se o banco falhar.
     */
    std::vector<Registro> listar(int idPropriedade) const;

    /**
     * @brief Remove um registro, desfazendo um salvamento.
     * @param idRegistro Número do registro a remover.
     * @return @c true se o registro existia e foi removido; @c false caso contrário.
     * @throws std::runtime_error Se o banco falhar.
     */
    bool remover(int idRegistro);
};

#endif // MAPEADOR_REGISTRO_HPP
