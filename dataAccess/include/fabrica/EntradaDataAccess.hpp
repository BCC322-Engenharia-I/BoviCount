/**
 * @file EntradaDataAccess.hpp
 * @brief Função de entrada (@c extern "C") do componente dataAccess.
 *
 * ### Formato das funções de entrada dos componentes
 *
 * Cada componente (`dataAccess`, `logicaNegocio`, `gui`) oferece duas funções
 * @c extern "C", exportadas com a macro dele, para criar e destruir a fábrica da
 * camada:
 *
 * @code
 * BOVICOUNT_<X>_API I<Fabrica>* bovicount_<componente>_criar_fabrica(<configuração em tipos C>);
 * BOVICOUNT_<X>_API void        bovicount_<componente>_destruir_fabrica(I<Fabrica>* fabrica);
 * @endcode
 *
 * Regras comuns:
 *  - O nome é @c bovicount_ + nome do componente em minúsculas
 *    (@c dataaccess, @c logicanegocio, @c gui).
 *  - A configuração entra por tipos C (@c const char*, @c int, ponteiros), nunca por
 *    @c std::string ou classes, e todo texto é UTF-8.
 *  - A função @c criar devolve um ponteiro para a interface da fábrica ou @c nullptr
 *    se a criação falhar. Nenhuma exceção atravessa a fronteira @c extern "C".
 *  - Quem recebeu o ponteiro é o dono e o devolve ao componente que o criou com a
 *    função @c destruir do mesmo componente (quem aloca, libera).
 *  - Fábricas de camadas superiores recebem as de camadas inferiores como
 *    referências às interfaces, nunca pelo nome das classes concretas.
 */
#ifndef ENTRADA_DATAACCESS_HPP
#define ENTRADA_DATAACCESS_HPP

#include "core/Exportacao.hpp"
#include "fabrica/IFabricaRepositorios.hpp"

extern "C" {

/**
 * @brief Cria a fábrica de repositórios do componente dataAccess.
 * @param caminhoDoBanco Caminho do arquivo SQLite (UTF-8), criado se não existir.
 *                       @c nullptr ou texto vazio escolhe os repositórios em memória.
 * @return A fábrica criada (FabricaRepositoriosSQLite ou FabricaRepositoriosMemoria),
 *         ou @c nullptr se o arquivo não puder ser aberto.
 */
BOVICOUNT_DATAACCESS_API IFabricaRepositorios* bovicount_dataaccess_criar_fabrica(const char* caminhoDoBanco);

/**
 * @brief Destrói uma fábrica criada por bovicount_dataaccess_criar_fabrica.
 * @param fabrica Fábrica a destruir; @c nullptr é aceito e não faz nada.
 */
BOVICOUNT_DATAACCESS_API void bovicount_dataaccess_destruir_fabrica(IFabricaRepositorios* fabrica);

}

#endif // ENTRADA_DATAACCESS_HPP
