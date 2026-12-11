/**
 * @file ControladorHistorico.hpp
 * @brief Declaração da classe ControladorHistorico.
 */
#ifndef CONTROLADOR_HISTORICO_HPP
#define CONTROLADOR_HISTORICO_HPP


#include "core/Exportacao.hpp"
#include "gui/EstadoContagem.hpp"
#include "gui/IControladorHistorico.hpp"
#include "gui/IMarcadorImagem.hpp"
#include "gui/IViewHistorico.hpp"
#include "historico/IServicoHistorico.hpp"
#include "pasto/IServicoPastos.hpp"

/**
 * @brief Controlador dos casos de uso do histórico (MVC).
 *
 * Todas as dependências são injetadas pelo construtor. O controlador não confere
 * permissões nem valida dados (isso é do serviço) e não escreve na tela (isso é
 * da view).
 *
 * @see IServicoHistorico
 * @see IViewHistorico
 * @see IMarcadorImagem
 * @see EstadoContagem
 */
class BOVICOUNT_GUI_API ControladorHistorico : public IControladorHistorico {
public:
    /** @brief Construtor padrão proibido: o controlador precisa das dependências. */
    ControladorHistorico() = delete;

    /**
     * @brief Cria o controlador. Todos os objetos devem viver mais que ele.
     * @param servicoHistorico Serviço que salva e consulta as contagens.
     * @param servicoPastos    Serviço usado para listar os pastos ao salvar.
     * @param view             Tela de histórico.
     * @param estado           Última contagem analisada.
     * @param marcador         Responsável por criar a cópia marcada da foto.
     */
    ControladorHistorico(IServicoHistorico& servicoHistorico,
                         IServicoPastos& servicoPastos,
                         IViewHistorico& view,
                         const EstadoContagem& estado,
                         IMarcadorImagem& marcador);

    /** @brief Cópia proibida: o controlador está ligado às dependências injetadas. */
    ControladorHistorico(const ControladorHistorico&) = delete;

    /** @brief Atribuição proibida: o controlador está ligado às dependências injetadas. */
    ControladorHistorico& operator=(const ControladorHistorico&) = delete;

    /** @brief Destrutor. */
    ~ControladorHistorico() override = default;

    /**
     * @brief Salva a última contagem.
     *
     * Sem contagem, apenas avisa. Caso contrário mostra o total e os pastos, lê
     * o pasto e o total confirmado e só chama o serviço se o usuário confirmar.
     */
    void salvar() override;

    /** @brief Lê o filtro e mostra as contagens encontradas. */
    void consultar() override;

    /** @brief Lê o filtro e mostra o erro médio, ou avisa que não há como calcular. */
    void calcularErro() override;

private:
    friend class TesteControladorHistorico; ///< Acesso do teste unitário (test_unit_controlador_historico.cpp).

    IServicoHistorico& servicoHistorico; ///< Serviço de histórico injetado.
    IServicoPastos& servicoPastos;       ///< Serviço de pastos injetado.
    IViewHistorico& view;                ///< View injetada.
    const EstadoContagem& estado;        ///< Última contagem (somente leitura).
    IMarcadorImagem& marcador;           ///< Gerador da imagem marcada.
};

#endif // CONTROLADOR_HISTORICO_HPP