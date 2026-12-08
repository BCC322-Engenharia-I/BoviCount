/**
 * @file JanelaMenuQt.hpp
 * @brief Declaração da classe JanelaMenuQt.
 */
#ifndef JANELA_MENU_QT_HPP
#define JANELA_MENU_QT_HPP


#include "core/Exportacao.hpp"
#include <QLabel>
#include <QString>
#include <QWidget>

class QCloseEvent;

/**
 * @brief Janela principal da família Qt: mostra o usuário logado e um botão por opção do menu.
 *
 * Só avisa qual opção foi escolhida, pelo sinal opcaoEscolhida(); quem espera a
 * escolha é a ViewMenuQt. Fechar a janela equivale à opção 0 (sair). As telas das
 * outras views abrem os seus diálogos sobre esta janela.
 *
 * Nomes de objeto (para os testes): @c "janelaMenu", @c "usuario" e
 * @c "opcao0" a @c "opcao10".
 *
 * @see ViewMenuQt
 */
class BOVICOUNT_GUI_API JanelaMenuQt : public QWidget {
    Q_OBJECT

public:
    /**
     * @brief Cria a janela com os botões do menu, ainda escondida.
     * @param pai Widget pai; @c nullptr para uma janela de nível superior.
     */
    explicit JanelaMenuQt(QWidget* pai = nullptr);

    /** @brief Cópia proibida (QWidget não é copiável). */
    JanelaMenuQt(const JanelaMenuQt&) = delete;

    /** @brief Atribuição proibida (QWidget não é copiável). */
    JanelaMenuQt& operator=(const JanelaMenuQt&) = delete;

    /** @brief Destrutor. */
    ~JanelaMenuQt() override = default;

    /**
     * @brief Troca o texto que identifica o usuário logado.
     * @param texto Texto exibido no topo da janela.
     */
    void mostrarUsuario(const QString& texto);

signals:
    /**
     * @brief Emitido quando o usuário escolhe uma opção.
     * @param opcao Número da opção, como no menu de console (0 = sair).
     */
    void opcaoEscolhida(int opcao);

protected:
    /**
     * @brief Fechar a janela equivale a escolher a opção 0 (sair).
     * @param evento Evento de fechamento.
     */
    void closeEvent(QCloseEvent* evento) override;

private:
    /**
     * @brief Cria um botão que emite opcaoEscolhida(opcao) ao ser clicado.
     * @param opcao Número da opção.
     * @param texto Texto do botão.
     * @return O botão criado, filho desta janela.
     */
    QWidget* criarBotao(int opcao, const QString& texto);

    QLabel* usuario; ///< Identificação do usuário logado (filho da janela).
};

#endif // JANELA_MENU_QT_HPP
