/**
 * @file EntradaGui.hpp
 * @brief Funções de entrada (@c extern "C") do componente gui.
 *
 * Seguem o formato descrito em EntradaDataAccess.hpp. A configuração é o nome da
 * família de views, em texto C. A gui recebe os serviços só pelas interfaces da
 * lógica de negócio e não conhece o dataAccess.
 */
#ifndef ENTRADA_GUI_HPP
#define ENTRADA_GUI_HPP

#include "core/Exportacao.hpp"
#include "gui/IFabricaGui.hpp"

extern "C" {

/**
 * @brief Cria a fábrica de GUI da família pedida.
 * @param familia Família de views: @c "console" (teclado e tela) ou @c "qt" (janelas
 *                Qt Widgets; cria o QApplication se ainda não houver).
 * @return A fábrica criada, ou @c nullptr se a família for desconhecida, @c nullptr,
 *         ou se a criação falhar.
 */
BOVICOUNT_GUI_API IFabricaGui* bovicount_gui_criar_fabrica(const char* familia);

/**
 * @brief Destrói uma fábrica criada por bovicount_gui_criar_fabrica.
 * @param fabrica Fábrica a destruir; @c nullptr é aceito e não faz nada.
 */
BOVICOUNT_GUI_API void bovicount_gui_destruir_fabrica(IFabricaGui* fabrica);

}

#endif // ENTRADA_GUI_HPP
