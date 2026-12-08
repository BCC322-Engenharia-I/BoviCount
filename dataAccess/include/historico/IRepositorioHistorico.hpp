/**
 * @file IRepositorioHistorico.hpp
 * @brief Declaração da interface IRepositorioHistorico.
 */
#ifndef IREPOSITORIO_HISTORICO_HPP
#define IREPOSITORIO_HISTORICO_HPP


#include <string>
#include <vector>
#include "core/DataHora.hpp"
#include "historico/Registro.hpp"

/**
 * @class IRepositorioHistorico
 * @brief Contrato do armazenamento das contagens salvas, usado pelo serviço.
 *
 * Interface pura: não tem atributos nem construtores, e só declara as
 * operações que ServicoHistorico precisa. A interface não confere permissões
 * nem valida dados: isso é trabalho do serviço.
 *
 * @see RepositorioHistorico
 * @see ServicoHistorico
 */
class IRepositorioHistorico {
public:
    /** @brief Destrutor virtual, para destruir implementações por esta interface. */
    virtual ~IRepositorioHistorico() = default;

    /**
     * @brief Guarda um registro novo e o devolve.
     *
     * O número do registro é definido pelo repositório (sequencial, a partir de 1).
     *
     * @param dataHora        Momento em que a contagem foi salva.
     * @param idOperador      Usuário que contou.
     * @param idPasto         Pasto contado.
     * @param totalAutomatico Total calculado pelo sistema.
     * @param totalConfirmado Total confirmado pelo usuário.
     * @param caminhoImagem   Foto com as marcações.
     * @param idPropriedade   Fazenda a que o registro pertence.
     * @return O registro guardado, já com o seu número.
     */
    virtual Registro inserir(const DataHora& dataHora, int idOperador, int idPasto,
                             int totalAutomatico, int totalConfirmado,
                             const std::string& caminhoImagem, int idPropriedade) = 0;

    /**
     * @brief Lista os registros de uma fazenda.
     * @param idPropriedade Fazenda desejada.
     * @return Os registros dessa fazenda, na ordem em que foram salvos (vazio se não houver).
     */
    virtual std::vector<Registro> listar(int idPropriedade) const = 0;

    /**
     * @brief Remove um registro, desfazendo um salvamento.
     * @param idRegistro Número do registro a remover.
     * @return @c true se o registro existia e foi removido; @c false caso contrário.
     */
    virtual bool remover(int idRegistro) = 0;
};

#endif // IREPOSITORIO_HISTORICO_HPP
