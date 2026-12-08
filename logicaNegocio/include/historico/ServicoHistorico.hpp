/**
 * @file ServicoHistorico.hpp
 * @brief Declaração da classe ServicoHistorico.
 */

#ifndef SERVICOHISTORICO_HPP
#define SERVICOHISTORICO_HPP


#include "core/Exportacao.hpp"
#include <vector>
#include "core/Colecao.hpp"
#include "core/Regra.hpp"
#include "contagem/Contagem.hpp"
#include "historico/DadosSalvamento.hpp"
#include "historico/FiltroHistorico.hpp"
#include "historico/IRepositorioHistorico.hpp"
#include "historico/IServicoHistorico.hpp"
#include "historico/Registro.hpp"
#include "pasto/IRepositorioPastos.hpp"
#include "usuario/Sessao.hpp"

/**
 * @class ServicoHistorico
 * @brief Serviço responsável pelo histórico de contagens.
 *
 * Implementa IServicoHistorico: salva as contagens confirmadas pelo usuário,
 * permite consultá-las e mede o erro da contagem automática.
 *
 * Os repositórios (de histórico e de pastos) são injetados pelo construtor; o
 * serviço depende apenas das interfaces IRepositorioHistorico e
 * IRepositorioPastos. O serviço é criado com a Sessao do usuário, e libera só
 * o que o papel permite:
 *
 * | Operação    | Gestor | Administrador | Funcionário |
 * |-------------|:------:|:-------------:|:-----------:|
 * | save        |  sim   |      sim      |     sim     |
 * | query       |  sim   |      sim      |     não     |
 * | errorRate   |  sim   |      sim      |     não     |
 *
 * Qualquer outro papel é recusado em todas as operações. Cada usuário enxerga
 * apenas os dados da própria fazenda.
 *
 * O salvamento também consulta as regras próprias da fazenda ligadas com add()
 * (Regra<DadosSalvamento>), no mesmo estilo de ServicoPastos::add().
 *
 * @par Exemplo
 * @code
 * ServicoHistorico historico(Sessao(Usuario(5, "Funcionário", 1)),
 *                            repositorioHistorico, repositorioPastos);
 *
 * Registro r;
 * bool salvou = historico.save(contagem, idPasto, 185, r);
 *
 * RegraTotalAteCapacidade regra;
 * historico.add(regra);   // a partir daqui, total acima da capacidade do pasto é recusado
 * @endcode
 *
 * @see IServicoHistorico
 * @see Sessao
 * @see FiltroHistorico
 * @see Registro
 * @see Regra
 */
class BOVICOUNT_LOGICA_API ServicoHistorico : public IServicoHistorico {
public:
    /**
     * @brief Cria o serviço para o usuário da sessão.
     * @param sessao               Quem está usando o sistema. O serviço guarda uma cópia.
     * @param repositorioHistorico Onde as contagens ficam guardadas; deve viver mais que o serviço.
     * @param repositorioPastos    Onde os pastos ficam guardados (conferência e marca "com contagens");
     *                             deve viver mais que o serviço.
     */
    ServicoHistorico(const Sessao& sessao,
                     IRepositorioHistorico& repositorioHistorico,
                     IRepositorioPastos& repositorioPastos);

    /** @brief Cópia proibida: o serviço está ligado aos repositórios injetados, à sua sessão e a regras não proprietárias. */
    ServicoHistorico(const ServicoHistorico&) = delete;

    /** @brief Atribuição proibida: o serviço está ligado aos repositórios injetados, à sua sessão e a regras não proprietárias. */
    ServicoHistorico& operator=(const ServicoHistorico&) = delete;

    /** @brief Destrutor. */
    ~ServicoHistorico() override = default;

    /**
     * @brief Salva uma contagem confirmada no histórico.
     *
     * O sistema, nesta ordem:
     *  -# confere se o papel do usuário pode salvar;
     *  -# confere se a contagem veio de uma foto analisada (caminho da imagem
     *     preenchido) e se o total confirmado não é negativo;
     *  -# confere se o pasto existe na fazenda do usuário;
     *  -# consulta as regras próprias da fazenda, se houver;
     *  -# guarda o registro de uma só vez e marca o pasto como "com contagens"
     *     (o que impede a remoção do pasto, ver ServicoPastos::remove). Quem
     *     contou e a data e hora são preenchidos pelo sistema;
     *  -# se algo falhar no meio, desfaz o que já foi feito: nada fica salvo
     *     pela metade.
     *
     * Uma contagem com total 0 (foto sem animais) é válida e pode ser salva.
     *
     * @param contagem        Resultado da análise da foto.
     * @param idPasto         Pasto em que a contagem foi feita.
     * @param totalConfirmado Total que o usuário confirmou (ou corrigiu); não pode ser negativo.
     * @param registro        Recebe a contagem salva, com número, data e hora.
     *                        Só é alterado quando o retorno é true.
     * @return true se salvou; false se recusou (papel sem permissão, contagem
     *         sem foto, total negativo, pasto inexistente ou de outra fazenda,
     *         ou alguma regra própria da fazenda recusou).
     */
    bool save(const Contagem& contagem, int idPasto,
              int totalConfirmado, Registro& registro) override;

    /**
     * @brief Consulta as contagens salvas.
     *
     * Só o Gestor (ou Administrador) consulta. Mostra apenas as contagens da
     * fazenda do usuário que atendem ao filtro: dia dentro do período (primeiro e
     * último dia incluídos) e, quando informados, o pasto e o funcionário.
     *
     * @param filtro Período e, se quiser, pasto e funcionário.
     * @return As contagens encontradas, na ordem em que foram salvas. A lista
     *         vem vazia se não houver contagens ou se o usuário não tiver permissão
     *         ou uma regra de consulta recusar o filtro.
     */
    Colecao<Registro> query(const FiltroHistorico& filtro) override;

    /**
     * @brief Calcula o erro da contagem automática para o mesmo filtro da consulta.
     *
     * Em cada contagem, a diferença (em valor absoluto) entre o total calculado
     * e o total confirmado é dividida pelo total confirmado. O resultado é a
     * média dessas porcentagens. Contagens com total confirmado 0 ficam fora do
     * cálculo (não há base para a porcentagem), mas continuam aparecendo em query().
     *
     * Exemplo: 185 calculado e 185 confirmado = 0%; 180 e 200 = 10%; média = 5%.
     *
     * @param filtro Período e, se quiser, pasto e funcionário.
     * @param taxa   Recebe a diferença média, em %. Só é alterado quando o retorno é true.
     * @return true se calculou; false se o usuário não tem permissão, se uma regra recusar
     *         o filtro ou se não há
     *         nenhuma contagem utilizável no filtro.
     */
    bool errorRate(const FiltroHistorico& filtro, double& taxa) override;

    /**
     * @brief Liga ao salvamento uma regra própria da fazenda.
     *
     * A regra passa a valer em todo save(), que é recusado se ela não aceitar o total
     * confirmado diante da capacidade do pasto.
     *
     * @param regra Regra a aplicar. Não é copiada: deve viver mais que o serviço.
     */
    void add(const Regra<DadosSalvamento>& regra) override;

    /**
     * @brief Liga à consulta uma regra própria da fazenda.
     *
     * A regra passa a valer em query() e errorRate().
     *
     * @param regra Regra a aplicar. Não é copiada: deve viver mais que o serviço.
     */
    void add(const Regra<FiltroHistorico>& regra) override;

private:
    /**
     * @brief Contagens da fazenda do usuário que atendem ao filtro.
     *
     * Não confere permissão; quem chama é responsável por isso.
     *
     * @param filtro Período, pasto e funcionário desejados.
     * @return Os registros que atendem ao filtro.
     */
    std::vector<Registro> filtrar(const FiltroHistorico& filtro) const;

    Sessao sessao;                               ///< Quem está usando o sistema (cópia).
    IRepositorioHistorico& repositorioHistorico; ///< Onde as contagens ficam guardadas (injetado).
    IRepositorioPastos& repositorioPastos;       ///< Onde os pastos ficam guardados (injetado).

    /**
     * @brief Regras próprias da fazenda, consultadas no save().
     * @warning Ponteiros @b não proprietários: a regra deve viver mais que o serviço.
     */
    std::vector<const Regra<DadosSalvamento>*> regras;

    /** @brief Regras de consulta; ponteiros não proprietários. */
    std::vector<const Regra<FiltroHistorico>*> regrasConsulta;

    /**
     * @brief Pergunta às regras de consulta se o filtro é aceito.
     * @param filtro Filtro pedido pelo usuário.
     * @return @c true se todas aceitam (ou se não há regra).
     */
    bool consultaAceita(const FiltroHistorico& filtro) const;
};

#endif
