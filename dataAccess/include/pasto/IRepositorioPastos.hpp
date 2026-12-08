/**
 * @file IRepositorioPastos.hpp
 * @brief Declaração da interface IRepositorioPastos.
 */
#ifndef IREPOSITORIO_PASTOS_H
#define IREPOSITORIO_PASTOS_H


#include <string>
#include <vector>
#include "pasto/DadosPasto.hpp"
#include "pasto/Pasto.hpp"

/**
 * @brief Contrato do armazenamento de pastos usado pelos serviços.
 *
 * Interface pura: não tem atributos nem construtores, e só declara as
 * operações que ServicoPastos e ServicoHistorico precisam. Quem a implementa
 * decide onde os dados ficam (memória, arquivo, banco). O repositório não
 * verifica permissões nem regras de negócio: isso é responsabilidade do serviço.
 *
 * @see RepositorioPastos
 * @see ServicoPastos
 */
class IRepositorioPastos {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IRepositorioPastos() = default;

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
     */
    virtual bool existeNome(int idPropriedade, const std::string& nome, int idIgnorado = 0) const = 0;

    /**
     * @brief Grava um novo pasto, gerando seu número.
     * @param dados         Dados do pasto.
     * @param idPropriedade Fazenda a que o pasto pertence.
     * @return O pasto gravado, já com o identificador gerado.
     */
    virtual Pasto inserir(const DadosPasto& dados, int idPropriedade) = 0;

    /**
     * @brief Procura um pasto pelo número.
     * @param[in]  idPasto Número do pasto.
     * @param[out] pasto   Recebe o pasto encontrado; fica inalterado se não existir.
     * @return @c true se encontrou, @c false se o pasto não existe.
     */
    virtual bool buscar(int idPasto, Pasto& pasto) const = 0;

    /**
     * @brief Lista todos os pastos de uma fazenda.
     * @param idPropriedade Fazenda desejada.
     * @return Cópias dos pastos da fazenda, em ordem de inserção
     *         (vazio se não houver nenhum).
     */
    virtual std::vector<Pasto> listar(int idPropriedade) const = 0;

    /**
     * @brief Troca os dados de um pasto, preservando identificador e fazenda.
     * @param idPasto Número do pasto a alterar.
     * @param dados   Novos dados.
     * @return @c true se atualizou, @c false se o pasto não existe.
     */
    virtual bool atualizar(int idPasto, const DadosPasto& dados) = 0;

    /**
     * @brief Apaga um pasto.
     * @param idPasto Número do pasto a apagar.
     * @return @c true se apagou, @c false se o pasto não existe.
     */
    virtual bool remover(int idPasto) = 0;

    /**
     * @brief Registra que o pasto possui uma contagem salva.
     *
     * Um pasto com contagem registrada não pode ser removido pelo serviço.
     *
     * @param idPasto Número do pasto.
     */
    virtual void registrarContagem(int idPasto) = 0;

    /**
     * @brief Informa se o pasto tem contagens salvas.
     * @param idPasto Número do pasto.
     * @return @c true se há ao menos uma contagem registrada.
     */
    virtual bool temContagens(int idPasto) const = 0;
};

#endif // IREPOSITORIO_PASTOS_H
