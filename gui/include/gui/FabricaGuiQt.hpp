/**
 * @file FabricaGuiQt.hpp
 * @brief Declaração da classe FabricaGuiQt.
 */
#ifndef FABRICA_GUI_QT_HPP
#define FABRICA_GUI_QT_HPP


#include "core/Exportacao.hpp"
#include <memory>
#include "gui/FabricaGuiBase.hpp"

class QApplication;

/**
 * @brief Fábrica da família de views em Qt Widgets (janelas e diálogos modais).
 *
 * Garante um QApplication: se @c QApplication::instance() for nulo, cria um e é
 * dona dele; se já houver um, usa o existente sem destruí-lo. As views são criadas
 * depois do QApplication e destruídas antes dele.
 *
 * Este cabeçalho não inclui nada do Qt (as views ficam num objeto interno), para
 * que quem usa a fábrica compile sem as flags do Qt.
 *
 * @see FabricaGuiBase
 * @see bovicount_gui_criar_fabrica
 */
class BOVICOUNT_GUI_API FabricaGuiQt : public FabricaGuiBase {
public:
    /**
     * @brief Cria a fábrica, o QApplication (se ainda não houver) e as views.
     * @throws std::runtime_error se já existir uma aplicação Qt sem widgets
     *         (QCoreApplication), na qual janelas não podem ser abertas.
     */
    FabricaGuiQt();

    /** @brief Cópia proibida: a fábrica é dona das views e, talvez, do QApplication. */
    FabricaGuiQt(const FabricaGuiQt&) = delete;

    /** @brief Atribuição proibida: a fábrica é dona das views e, talvez, do QApplication. */
    FabricaGuiQt& operator=(const FabricaGuiQt&) = delete;

    /** @brief Destrói as views e, se foi ela que o criou, o QApplication. */
    ~FabricaGuiQt() override;

    /**
     * @brief Tela de entrada (boas-vindas, login e menu).
     * @return A view de menu da fábrica.
     */
    IViewMenu& viewMenu() override;

protected:
    /**
     * @brief Tela de pastos.
     * @return A view de pastos da fábrica.
     */
    IViewPastos& viewPastos() override;

    /**
     * @brief Tela de contagem.
     * @return A view de contagem da fábrica.
     */
    IViewContagem& viewContagem() override;

    /**
     * @brief Tela de histórico.
     * @return A view de histórico da fábrica.
     */
    IViewHistorico& viewHistorico() override;

private:
    friend class TesteFabricaGui; ///< Acesso do teste unitário (test_unit_fabrica_gui.cpp).

    struct Views; ///< Views da família (definidas em FabricaGuiQt.cpp, com os tipos Qt).

    // A ordem importa: o QApplication é criado antes das views e destruído depois delas.
    std::unique_ptr<QApplication> aplicacao; ///< QApplication criado aqui; vazio se já existia.
    std::unique_ptr<Views> views;            ///< Views da família.
};

#endif // FABRICA_GUI_QT_HPP
