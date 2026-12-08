/**
 * @file FabricaRepositoriosSQLite.hpp
 * @brief Declaração da classe FabricaRepositoriosSQLite.
 */
#ifndef FABRICA_REPOSITORIOS_SQLITE_HPP
#define FABRICA_REPOSITORIOS_SQLITE_HPP

#include "core/Exportacao.hpp"
#include <memory>
#include <string>
#include "fabrica/IFabricaRepositorios.hpp"
#include "sqlite/ConexaoSQLite.hpp"

/**
 * @class FabricaRepositoriosSQLite
 * @brief Fábrica de repositórios que gravam em um arquivo SQLite.
 *
 * Abre o arquivo no construtor (criando o arquivo e o esquema na primeira
 * execução) e o fecha no destrutor. A conexão é um atributo desta fábrica, sem
 * Singleton: o MapeadorPasto e o MapeadorRegistro criados por ela usam a mesma
 * conexão e por isso precisam ser destruídos antes da fábrica.
 *
 * @note Não é copiável.
 * @see MapeadorPasto
 * @see MapeadorRegistro
 */
class BOVICOUNT_DATAACCESS_API FabricaRepositoriosSQLite : public IFabricaRepositorios {
private:
    friend class TesteFabricaRepositorios; ///< Acesso do teste unitário (test_unit_fabrica_repositorios.cpp).

    ConexaoSQLite conexao; ///< Conexão com o arquivo, compartilhada pelos mapeadores criados.

public:
    /**
     * @brief Abre o banco e cria o esquema se o arquivo for novo.
     * @param caminhoDoBanco Caminho do arquivo SQLite (UTF-8).
     * @throws std::runtime_error Se o arquivo não puder ser aberto.
     */
    explicit FabricaRepositoriosSQLite(const std::string& caminhoDoBanco);

    /** @brief Cópia proibida: a fábrica é a dona da conexão com o banco. */
    FabricaRepositoriosSQLite(const FabricaRepositoriosSQLite&) = delete;

    /** @brief Atribuição proibida: a fábrica é a dona da conexão com o banco. */
    FabricaRepositoriosSQLite& operator=(const FabricaRepositoriosSQLite&) = delete;

    /** @brief Destrutor: fecha o banco. */
    ~FabricaRepositoriosSQLite() = default;

    /**
     * @brief Cria um MapeadorPasto sobre a conexão da fábrica.
     * @return Repositório novo; o chamador é o dono dele e deve destruí-lo antes da fábrica.
     */
    std::unique_ptr<IRepositorioPastos> criarRepositorioPastos();

    /**
     * @brief Cria um MapeadorRegistro sobre a conexão da fábrica.
     * @return Repositório novo; o chamador é o dono dele e deve destruí-lo antes da fábrica.
     */
    std::unique_ptr<IRepositorioHistorico> criarRepositorioHistorico();
};

#endif // FABRICA_REPOSITORIOS_SQLITE_HPP
