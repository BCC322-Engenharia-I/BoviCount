/**
 * @file JanelaMenuQt.cpp
 * @brief Implementação da classe JanelaMenuQt.
 */
#include "gui/JanelaMenuQt.hpp"

#include <QCloseEvent>
#include <QGroupBox>
#include <QPushButton>
#include <QVBoxLayout>

JanelaMenuQt::JanelaMenuQt(QWidget* pai) : QWidget(pai), usuario(new QLabel(this)) {
    setObjectName(QStringLiteral("janelaMenu"));
    setWindowTitle(QStringLiteral("BoviCount"));

    usuario->setObjectName(QStringLiteral("usuario"));
    QFont fonte = usuario->font();
    fonte.setBold(true);
    usuario->setFont(fonte);

    QGroupBox* pastos = new QGroupBox(QStringLiteral("Pastos"), this);
    QVBoxLayout* layoutPastos = new QVBoxLayout(pastos);
    layoutPastos->addWidget(criarBotao(2, QStringLiteral("Cadastrar pasto")));
    layoutPastos->addWidget(criarBotao(3, QStringLiteral("Consultar pastos")));
    layoutPastos->addWidget(criarBotao(4, QStringLiteral("Editar pasto")));
    layoutPastos->addWidget(criarBotao(5, QStringLiteral("Remover pasto")));

    QGroupBox* contagem = new QGroupBox(QStringLiteral("Contagem"), this);
    QVBoxLayout* layoutContagem = new QVBoxLayout(contagem);
    layoutContagem->addWidget(criarBotao(6, QStringLiteral("Criar imagem de teste")));
    layoutContagem->addWidget(criarBotao(7, QStringLiteral("Contar gado por foto")));

    QGroupBox* historico = new QGroupBox(QStringLiteral("Histórico"), this);
    QVBoxLayout* layoutHistorico = new QVBoxLayout(historico);
    layoutHistorico->addWidget(criarBotao(8, QStringLiteral("Salvar última contagem")));
    layoutHistorico->addWidget(criarBotao(9, QStringLiteral("Consultar histórico")));
    layoutHistorico->addWidget(criarBotao(10, QStringLiteral("Erro da contagem")));

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(usuario);
    layout->addWidget(pastos);
    layout->addWidget(contagem);
    layout->addWidget(historico);
    layout->addWidget(criarBotao(1, QStringLiteral("Trocar de usuário")));
    layout->addWidget(criarBotao(0, QStringLiteral("Sair")));
}

void JanelaMenuQt::mostrarUsuario(const QString& texto) {
    usuario->setText(texto);
}

void JanelaMenuQt::closeEvent(QCloseEvent* evento) {
    QWidget::closeEvent(evento);
    emit opcaoEscolhida(0);
}

QWidget* JanelaMenuQt::criarBotao(int opcao, const QString& texto) {
    QPushButton* botao = new QPushButton(texto, this);
    botao->setObjectName(QStringLiteral("opcao%1").arg(opcao));
    connect(botao, &QPushButton::clicked, this, [this, opcao]() { emit opcaoEscolhida(opcao); });
    return botao;
}
