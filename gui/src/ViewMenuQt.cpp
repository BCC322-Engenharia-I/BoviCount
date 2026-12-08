/**
 * @file ViewMenuQt.cpp
 * @brief Implementação da classe ViewMenuQt.
 */
#include "gui/ViewMenuQt.hpp"

#include <cstdlib>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QEventLoop>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

ViewMenuQt::ViewMenuQt() : menu(), boasVindas(false) {}

void ViewMenuQt::mostrarBoasVindas() {
    boasVindas = true;  // aparece no diálogo de login, sem uma janela só para isso
}

Usuario ViewMenuQt::lerLogin() {
    menu.hide();

    QDialog dialogo;
    dialogo.setObjectName(QStringLiteral("dialogoLogin"));
    dialogo.setWindowTitle(QStringLiteral("BoviCount - Login"));

    // os papéis têm o mesmo texto do console, que é o que o serviço compara
    QComboBox* papel = new QComboBox(&dialogo);
    papel->setObjectName(QStringLiteral("papel"));
    papel->addItem(QStringLiteral("Gestor"));
    papel->addItem(QStringLiteral("Funcionário"));
    papel->addItem(QStringLiteral("Administrador"));

    QSpinBox* id = new QSpinBox(&dialogo);
    id->setObjectName(QStringLiteral("idUsuario"));
    id->setRange(0, 999999);

    QSpinBox* fazenda = new QSpinBox(&dialogo);
    fazenda->setObjectName(QStringLiteral("idFazenda"));
    fazenda->setRange(0, 999999);

    QFormLayout* campos = new QFormLayout();
    campos->addRow(QStringLiteral("Papel:"), papel);
    campos->addRow(QStringLiteral("Id do usuário:"), id);
    campos->addRow(QStringLiteral("Id da fazenda:"), fazenda);

    QDialogButtonBox* botoes =
        new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialogo);
    botoes->button(QDialogButtonBox::Ok)->setText(QStringLiteral("Entrar"));
    botoes->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("Sair"));
    QObject::connect(botoes, &QDialogButtonBox::accepted, &dialogo, &QDialog::accept);
    QObject::connect(botoes, &QDialogButtonBox::rejected, &dialogo, &QDialog::reject);

    QVBoxLayout* layout = new QVBoxLayout(&dialogo);
    if (boasVindas) {
        layout->addWidget(new QLabel(QStringLiteral("<b>Bem-vindo ao BoviCount</b>"), &dialogo));
    }
    layout->addLayout(campos);
    layout->addWidget(botoes);

    if (dialogo.exec() != QDialog::Accepted) {
        std::exit(0);  // sem login não há sessão, como o fim da entrada no console
    }
    return Usuario(id->value(), papel->currentText().toStdString(), fazenda->value());
}

void ViewMenuQt::mostrarMenu(const Usuario& usuario) {
    menu.mostrarUsuario(QStringLiteral("Usuário: %1 (id %2, fazenda %3)")
                            .arg(QString::fromStdString(usuario.role()))
                            .arg(usuario.id())
                            .arg(usuario.propertyId()));
}

int ViewMenuQt::lerOpcao() {
    int opcao = 0;
    QEventLoop espera;
    const QMetaObject::Connection conexao =
        QObject::connect(&menu, &JanelaMenuQt::opcaoEscolhida, &espera, [&opcao, &espera](int escolhida) {
            opcao = escolhida;
            espera.quit();
        });

    menu.show();
    menu.raise();
    menu.activateWindow();
    espera.exec();

    QObject::disconnect(conexao);
    return opcao;
}

void ViewMenuQt::mostrarOpcaoInvalida() {
    QMessageBox::warning(&menu, QStringLiteral("BoviCount"), QStringLiteral("Opção inválida."));
}

void ViewMenuQt::mostrarDespedida() {
    menu.hide();
    QMessageBox::information(nullptr, QStringLiteral("BoviCount"), QStringLiteral("Até logo!"));
}

QWidget* ViewMenuQt::janela() { return &menu; }
