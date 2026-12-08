/**
 * @file IServicoPastos.hpp
 * @brief Declaração da interface IServicoPastos.
 */
#ifndef ISERVICO_PASTOS_H
#define ISERVICO_PASTOS_H


#include "core/Consulta.hpp"
#include "core/Regra.hpp"
#include "pasto/DadosPasto.hpp"
#include "pasto/FiltroPasto.hpp"
#include "pasto/Pasto.hpp"

/**
 * @brief Contrato do serviço de pastos (cadastrar, consultar, editar e remover).
 *
 * Interface pura: sem atributos nem construtores. Quem usa o serviço (por
 * exemplo, um controlador) depende apenas deste contrato, não da classe concreta.
 * Também é uma Consulta: os pastos são buscados com query(filtro).
 *
 * @see ServicoPastos
 */
class IServicoPastos : public Consulta<Pasto, FiltroPasto> {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IServicoPastos() = default;

    /**
     * @brief Cadastra um pasto.
     * @param[in]  dados Dados do novo pasto.
     * @param[out] pasto Recebe o pasto criado; fica inalterado se a operação for recusada.
     * @return @c true se cadastrou, @c false se recusou.
     */
    virtual bool create(const DadosPasto& dados, Pasto& pasto) = 0;

    /**
     * @brief Consulta pastos da fazenda do usuário pelo nome (busca parcial).
     * @param filtro Critério de busca; nome vazio devolve todos.
     * @return Pastos encontrados; vazia se nada for encontrado ou sem permissão.
     */
    virtual Colecao<Pasto> query(const FiltroPasto& filtro) = 0;

    /**
     * @brief Edita um pasto.
     * @param idPasto Número do pasto a editar.
     * @param dados   Novos dados.
     * @return @c true se editou, @c false se recusou.
     */
    virtual bool update(int idPasto, const DadosPasto& dados) = 0;

    /**
     * @brief Remove um pasto.
     * @param idPasto Número do pasto a remover.
     * @return @c true se removeu, @c false se recusou.
     */
    virtual bool remove(int idPasto) = 0;

    /**
     * @brief Liga ao cadastro uma regra própria da fazenda.
     * @param regra Regra a aplicar; não é copiada e deve viver mais que o serviço.
     */
    virtual void add(const Regra<DadosPasto>& regra) = 0;
};

#endif // ISERVICO_PASTOS_H
