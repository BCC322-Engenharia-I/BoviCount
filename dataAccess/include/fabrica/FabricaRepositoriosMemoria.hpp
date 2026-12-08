/**
 * @file FabricaRepositoriosMemoria.hpp
 * @brief Declaração da classe FabricaRepositoriosMemoria.
 */
#ifndef FABRICA_REPOSITORIOS_MEMORIA_HPP
#define FABRICA_REPOSITORIOS_MEMORIA_HPP

#include "core/Exportacao.hpp"
#include <memory>
#include "fabrica/IFabricaRepositorios.hpp"

/**
 * @class FabricaRepositoriosMemoria
 * @brief Fábrica de repositórios que guardam tudo em memória.
 *
 * Os dados somem quando os repositórios são destruídos. Serve para os testes e
 * para rodar o programa sem arquivo. Cada repositório criado começa vazio e é
 * independente dos outros: dois repositórios de pastos criados por esta fábrica
 * não enxergam os dados um do outro.
 *
 * @note Não é copiável.
 * @see RepositorioPastos
 * @see RepositorioHistorico
 */
class BOVICOUNT_DATAACCESS_API FabricaRepositoriosMemoria : public IFabricaRepositorios {
public:
    /** @brief Cria a fábrica. */
    FabricaRepositoriosMemoria();

    /** @brief Cópia proibida: a fábrica é única para quem a criou. */
    FabricaRepositoriosMemoria(const FabricaRepositoriosMemoria&) = delete;

    /** @brief Atribuição proibida: a fábrica é única para quem a criou. */
    FabricaRepositoriosMemoria& operator=(const FabricaRepositoriosMemoria&) = delete;

    /** @brief Destrutor. */
    ~FabricaRepositoriosMemoria() = default;

    /**
     * @brief Cria um RepositorioPastos vazio.
     * @return Repositório novo; o chamador é o dono dele.
     */
    std::unique_ptr<IRepositorioPastos> criarRepositorioPastos();

    /**
     * @brief Cria um RepositorioHistorico vazio.
     * @return Repositório novo; o chamador é o dono dele.
     */
    std::unique_ptr<IRepositorioHistorico> criarRepositorioHistorico();
};

#endif // FABRICA_REPOSITORIOS_MEMORIA_HPP
