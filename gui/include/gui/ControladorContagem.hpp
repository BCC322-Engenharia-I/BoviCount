/**
 * @file ControladorContagem.hpp
 * @brief Declaração da classe ControladorContagem.
 */
#ifndef CONTROLADOR_CONTAGEM_HPP
#define CONTROLADOR_CONTAGEM_HPP


#include "core/Exportacao.hpp"
#include "contagem_gado/IMotorConfiguravel.hpp"
#include "contagem_gado/IServicoContagem.hpp"
#include "gui/EstadoContagem.hpp"
#include "gui/IControladorContagem.hpp"
#include "gui/IGeradorImagem.hpp"
#include "gui/IViewContagem.hpp"

/**
 * @brief Controlador da contagem por foto e da criação de imagem de teste (MVC).
 *
 * Todas as dependências são injetadas pelo construtor. O controlador não valida
 * a imagem (isso é do serviço), não escreve na tela (isso é da view) e não grava
 * arquivos (isso é do gerador).
 *
 * @see IViewContagem
 * @see EstadoContagem
 */
class BOVICOUNT_GUI_API ControladorContagem : public IControladorContagem {
public:
    /** @brief Construtor padrão proibido: o controlador precisa das dependências. */
    ControladorContagem() = delete;

    /**
     * @brief Cria o controlador. Todos os objetos devem viver mais que ele.
     * @param servico Serviço que analisa a foto.
     * @param view    Tela de contagem.
     * @param motor   Motor simulado, para escolher a quantidade detectada.
     * @param gerador Quem grava a imagem de teste.
     * @param estado  Onde a contagem bem-sucedida é guardada.
     */
    ControladorContagem(contagem_gado::IServicoContagem& servico,
                        IViewContagem& view,
                        contagem_gado::IMotorConfiguravel& motor,
                        IGeradorImagem& gerador,
                        EstadoContagem& estado);

    /** @brief Cópia proibida: o controlador está ligado às dependências injetadas. */
    ControladorContagem(const ControladorContagem&) = delete;

    /** @brief Atribuição proibida: o controlador está ligado às dependências injetadas. */
    ControladorContagem& operator=(const ControladorContagem&) = delete;

    /** @brief Destrutor. */
    ~ControladorContagem() override = default;

    /**
     * @brief Lê a foto e a quantidade, analisa e mostra o resultado.
     *
     * A contagem só é guardada no estado se a análise for aceita; uma recusa
     * preserva a contagem anterior.
     */
    void contar() override;

    /** @brief Lê nome e dimensões, gera a imagem e informa se deu certo. */
    void criarImagem() override;

private:
    friend class TesteControladorContagem; ///< Acesso do teste unitário (test_unit_controlador_contagem.cpp).

    contagem_gado::IServicoContagem& servico; ///< Serviço injetado.
    IViewContagem& view;                      ///< View injetada.
    contagem_gado::IMotorConfiguravel& motor; ///< Motor simulado injetado.
    IGeradorImagem& gerador;                  ///< Gerador de imagem injetado.
    EstadoContagem& estado;                   ///< Última contagem, compartilhada.
};

#endif // CONTROLADOR_CONTAGEM_HPP