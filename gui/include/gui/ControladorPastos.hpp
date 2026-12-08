/**
 * @file ControladorPastos.hpp
 * @brief Declaração da classe ControladorPastos.
 */
#ifndef CONTROLADOR_PASTOS_HPP
#define CONTROLADOR_PASTOS_HPP


#include "core/Exportacao.hpp"
#include <string>
#include "gui/IControladorPastos.hpp"
#include "gui/IViewPastos.hpp"
#include "pasto/IServicoPastos.hpp"

/**
 * @brief Controlador dos casos de uso de pastos (MVC).
 *
 * Liga a view ao serviço, ambos injetados pelo construtor e conhecidos apenas
 * por suas interfaces. Não confere permissões nem valida dados (isso é do
 * serviço) e não escreve na tela (isso é da view).
 *
 * @see IServicoPastos
 * @see IViewPastos
 */
class BOVICOUNT_GUI_API ControladorPastos : public IControladorPastos {
public:
    /** @brief Construtor padrão proibido: o controlador precisa das dependências. */
    ControladorPastos() = delete;

    /**
     * @brief Cria o controlador.
     * @param servico Serviço de pastos; deve viver mais que o controlador.
     * @param view    Tela de pastos; deve viver mais que o controlador.
     */
    ControladorPastos(IServicoPastos& servico, IViewPastos& view);

    /** @brief Cópia proibida: o controlador está ligado às dependências injetadas. */
    ControladorPastos(const ControladorPastos&) = delete;

    /** @brief Atribuição proibida: o controlador está ligado às dependências injetadas. */
    ControladorPastos& operator=(const ControladorPastos&) = delete;

    /** @brief Destrutor. */
    ~ControladorPastos() override = default;

    /** @brief Lê os dados, cadastra e mostra o resultado (e o pasto, se aceito). */
    void cadastrar() override;

    /** @brief Lê o texto de busca e mostra os pastos encontrados. */
    void consultar() override;

    /** @brief Mostra os pastos, lê o número e os novos dados e edita. */
    void editar() override;

    /** @brief Mostra os pastos, lê o número e remove. */
    void remover() override;

private:
    friend class TesteControladorPastos; ///< Acesso do teste unitário (test_unit_controlador_pastos.cpp).

    /**
     * @brief Consulta o serviço e manda a view mostrar o resultado.
     * @param busca Texto a procurar no nome; vazio mostra todos.
     */
    void listar(const std::string& busca);

    IServicoPastos& servico; ///< Serviço injetado (não possuído).
    IViewPastos& view;       ///< View injetada (não possuída).
};

#endif // CONTROLADOR_PASTOS_HPP