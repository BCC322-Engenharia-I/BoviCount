/**
 * @file IFabricaRepositorios.hpp
 * @brief Declaração da interface IFabricaRepositorios.
 */
#ifndef IFABRICA_REPOSITORIOS_HPP
#define IFABRICA_REPOSITORIOS_HPP

#include <memory>
#include "historico/IRepositorioHistorico.hpp"
#include "pasto/IRepositorioPastos.hpp"

/**
 * @class IFabricaRepositorios
 * @brief Contrato da fábrica da camada de acesso a dados (Abstract Factory).
 *
 * Quem monta o programa escolhe a família de repositórios (memória ou SQLite)
 * criando a fábrica correspondente; o resto do código só conhece as interfaces
 * IRepositorioPastos e IRepositorioHistorico. A fábrica ocupa o lugar do antigo
 * Singleton dos repositórios: não há instância global.
 *
 * Cada chamada devolve um objeto novo. Os repositórios devolvidos não devem
 * viver mais que a fábrica que os criou, porque a fábrica pode ser a dona de
 * recursos que eles usam (a conexão com o banco).
 *
 * @see FabricaRepositoriosMemoria
 * @see FabricaRepositoriosSQLite
 */
class IFabricaRepositorios {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IFabricaRepositorios() = default;

    /**
     * @brief Cria um repositório de pastos.
     * @return Repositório novo; o chamador é o dono dele.
     */
    virtual std::unique_ptr<IRepositorioPastos> criarRepositorioPastos() = 0;

    /**
     * @brief Cria um repositório do histórico de contagens.
     * @return Repositório novo; o chamador é o dono dele.
     */
    virtual std::unique_ptr<IRepositorioHistorico> criarRepositorioHistorico() = 0;
};

#endif // IFABRICA_REPOSITORIOS_HPP
