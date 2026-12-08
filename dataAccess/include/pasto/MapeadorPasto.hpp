/**
 * @file MapeadorPasto.hpp
 * @brief Declaração da classe MapeadorPasto.
 */
#ifndef MAPEADOR_PASTO_HPP
#define MAPEADOR_PASTO_HPP

#include "core/Exportacao.hpp"
#include <string>
#include <vector>
#include "pasto/IRepositorioPastos.hpp"
#include "sqlite/ConexaoSQLite.hpp"

/**
 * @class MapeadorPasto
 * @brief Repositório de pastos que grava no SQLite (padrão Data Mapper).
 *
 * Traduz as operações de IRepositorioPastos para comandos SQL sobre a tabela
 * `pasto` e monta objetos Pasto a partir das linhas lidas. As entidades não sabem
 * que existe um banco. O comportamento é o mesmo de RepositorioPastos (em memória),
 * com uma diferença: os dados continuam depois de o arquivo ser fechado e reaberto.
 *
 * @note Não é copiável. A conexão é de outro objeto (a fábrica) e precisa viver
 *       mais que o mapeador.
 * @see RepositorioPastos
 * @see FabricaRepositoriosSQLite
 */
class BOVICOUNT_DATAACCESS_API MapeadorPasto : public IRepositorioPastos {
private:
    friend class TesteMapeadorPasto; ///< Acesso do teste unitário (test_unit_mapeador_pasto.cpp).
    friend class TesteFabricaRepositorios; ///< Acesso do teste unitário (test_unit_fabrica_repositorios.cpp).

    ConexaoSQLite& conexao; ///< Conexão usada para ler e gravar (pertence à fábrica).

public:
    /**
     * @brief Cria o mapeador sobre uma conexão já aberta.
     * @param conexao Conexão do banco; precisa viver mais que o mapeador.
     */
    explicit MapeadorPasto(ConexaoSQLite& conexao);

    /** @brief Cópia proibida: o mapeador usa uma conexão que não pode ser duplicada. */
    MapeadorPasto(const MapeadorPasto&) = delete;

    /** @brief Atribuição proibida: o mapeador usa uma conexão que não pode ser duplicada. */
    MapeadorPasto& operator=(const MapeadorPasto&) = delete;

    /** @brief Destrutor. */
    ~MapeadorPasto() = default;

    /**
     * @brief Verifica se já existe pasto com este nome na fazenda.
     *
     * A comparação diferencia maiúsculas de minúsculas.
     *
     * @param idPropriedade Fazenda onde procurar.
     * @param nome          Nome a procurar.
     * @param idIgnorado    Pasto a desconsiderar (o próprio, na edição).
     *                      O padrão 0 não ignora nenhum.
     * @return @c true se existe outro pasto com o mesmo nome na fazenda.
     * @throws std::runtime_error Se o banco falhar.
     */
    bool existeNome(int idPropriedade, const std::string& nome, int idIgnorado = 0) const;

    /**
     * @brief Grava um novo pasto, gerando seu número.
     * @param dados         Dados do pasto.
     * @param idPropriedade Fazenda a que o pasto pertence.
     * @return O pasto gravado, já com o identificador gerado.
     * @throws std::runtime_error Se o banco falhar.
     */
    Pasto inserir(const DadosPasto& dados, int idPropriedade);

    /**
     * @brief Procura um pasto pelo número.
     * @param[in]  idPasto Número do pasto.
     * @param[out] pasto   Recebe o pasto encontrado; fica inalterado se não existir.
     * @return @c true se encontrou, @c false se o pasto não existe.
     * @throws std::runtime_error Se o banco falhar.
     */
    bool buscar(int idPasto, Pasto& pasto) const;

    /**
     * @brief Lista todos os pastos de uma fazenda.
     * @param idPropriedade Fazenda desejada.
     * @return Cópias dos pastos da fazenda, em ordem de inserção
     *         (vazio se não houver nenhum).
     * @throws std::runtime_error Se o banco falhar.
     */
    std::vector<Pasto> listar(int idPropriedade) const;

    /**
     * @brief Troca os dados de um pasto, preservando identificador e fazenda.
     * @param idPasto Número do pasto a alterar.
     * @param dados   Novos dados.
     * @return @c true se atualizou, @c false se o pasto não existe.
     * @throws std::runtime_error Se o banco falhar.
     */
    bool atualizar(int idPasto, const DadosPasto& dados);

    /**
     * @brief Apaga um pasto.
     * @param idPasto Número do pasto a apagar.
     * @return @c true se apagou, @c false se o pasto não existe.
     * @throws std::runtime_error Se o banco falhar.
     */
    bool remover(int idPasto);

    /**
     * @brief Registra que o pasto possui uma contagem salva.
     *
     * Um pasto com contagem registrada não pode ser removido pelo serviço.
     *
     * @param idPasto Número do pasto.
     * @throws std::runtime_error Se o banco falhar.
     */
    void registrarContagem(int idPasto);

    /**
     * @brief Informa se o pasto tem contagens salvas.
     * @param idPasto Número do pasto.
     * @return @c true se há ao menos uma contagem registrada.
     * @throws std::runtime_error Se o banco falhar.
     */
    bool temContagens(int idPasto) const;
};

#endif // MAPEADOR_PASTO_HPP
