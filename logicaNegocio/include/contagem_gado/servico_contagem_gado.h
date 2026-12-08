/**
 * @file servico_contagem_gado.h
 * @brief Declaração do serviço de validação e execução de contagens.
 */

#ifndef CONTAGEM_GADO_SERVICOS_H
#define CONTAGEM_GADO_SERVICOS_H


#include "core/Exportacao.hpp"
#include <vector>
#include "usuario/Sessao.hpp"
#include "contagem_gado/contagem_gado.h"
#include "contagem_gado/IServicoContagem.hpp"

namespace contagem_gado {

/**
 * @class ServicoContagem
 * @brief Valida pedidos de contagem e delega a análise ao motor de visão.
 *
 * Implementa IServicoContagem. O serviço verifica o papel do usuário, a
 * existência do arquivo, o formato JPG/JPEG/PNG e o limite de 4K UHD
 * (3840 x 2160, em ambas as orientações). Se todas as verificações forem
 * aceitas, chama MotorVisao::detect().
 *
 * | Operação       | Gestor | Administrador | Funcionário |
 * |----------------|:------:|:-------------:|:-----------:|
 * | countByImage   |  sim   |      sim      |     sim     |
 *
 * Outros papéis são recusados. A contagem de saída só é substituída quando
 * o motor retorna true. O motor é injetado pelo construtor; esta classe não
 * contém o algoritmo de detecção de bovinos.
 *
 * @par Exemplo
 * @code
 * // motor deve ser uma implementação concreta de MotorVisao.
 * Usuario u(1, "Gestor", 10);
 * Sessao sessao(u);
 * contagem_gado::ServicoContagem servico(sessao, motor);
 * Contagem resultado;
 * bool ok = servico.countByImage(Imagem("pasto.jpg"), resultado);
 * @endcode
 */
class BOVICOUNT_LOGICA_API ServicoContagem : public IServicoContagem {
private:
    /** @brief Cópia da sessão que solicita a contagem. */
    Sessao sessao_;
    /** @brief Motor de detecção injetado; não é possuído pelo serviço. */
    MotorVisao& motor_;
    /** @brief Regras sobre o resultado; ponteiros não proprietários. */
    std::vector<const Regra<Contagem>*> regras_;

public:
    /**
     * @brief Cria o serviço com a sessão e o motor de detecção.
     * @param sessao Sessão com o usuário que solicita o processamento.
     * @param motor Motor de visão a ser utilizado; deve permanecer válido
     *              durante a vida útil do serviço.
     */
    ServicoContagem(const Sessao& sessao, MotorVisao& motor);

    /** @brief Cópia proibida: o serviço guarda uma referência ao motor de visão. */
    ServicoContagem(const ServicoContagem&) = delete;

    /** @brief Atribuição proibida: o serviço guarda uma referência ao motor de visão. */
    ServicoContagem& operator=(const ServicoContagem&) = delete;

    /** @brief Destrutor. */
    ~ServicoContagem() override = default;

    /**
     * @brief Valida uma imagem e solicita ao motor a sua análise.
     *
     * Recusa papéis diferentes de Gestor, Administrador e Funcionário;
     * arquivos inexistentes, formatos não aceitos, cabeçalhos inválidos
     * ou imagens acima do limite de 4K UHD. A contagem de saída só muda
     * se o motor concluir com sucesso.
     *
     * @param imagem Imagem a ser analisada.
     * @param contagem Recebe o resultado do motor quando o retorno é true.
     *                 Permanece inalterada quando o retorno é false.
     * @return true se todas as validações e a análise forem concluídas;
     *         false se alguma validação ou o motor falhar, ou se uma regra
     *         registrada recusar o resultado.
     */
    bool countByImage(const Imagem& imagem, Contagem& contagem) override;

    /**
     * @brief Liga à contagem uma regra própria da fazenda.
     *
     * A regra é consultada depois que o motor conclui a análise e antes de a saída
     * ser alterada.
     *
     * @param regra Regra a aplicar. Não é copiada: deve viver mais que o serviço.
     */
    void add(const Regra<Contagem>& regra) override;
};

} // namespace contagem_gado

#endif
