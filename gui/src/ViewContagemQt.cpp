/**
 * @file ViewContagemQt.cpp
 * @brief Implementação da classe ViewContagemQt.
 */
#include "gui/ViewContagemQt.hpp"

#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>

namespace {

// Linha com um campo de texto e um botão "Procurar..." que preenche o campo.
QHBoxLayout* campoComProcurar(QLineEdit* campo, QPushButton* procurar) {
    QHBoxLayout* linha = new QHBoxLayout();
    linha->addWidget(campo);
    linha->addWidget(procurar);
    return linha;
}

// Botões OK e Cancelar ligados ao diálogo.
QDialogButtonBox* botoesOkCancelar(QDialog& dialogo) {
    QDialogButtonBox* botoes =
        new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialogo);
    QObject::connect(botoes, &QDialogButtonBox::accepted, &dialogo, &QDialog::accept);
    QObject::connect(botoes, &QDialogButtonBox::rejected, &dialogo, &QDialog::reject);
    return botoes;
}

} // namespace

ViewContagemQt::ViewContagemQt(QWidget* pai) : pai(pai), quantidade(), largura(), altura() {}

std::string ViewContagemQt::lerCaminhoImagem() {
    QDialog dialogo(pai);
    dialogo.setObjectName(QStringLiteral("dialogoContagem"));
    dialogo.setWindowTitle(QStringLiteral("Contar gado por foto"));

    QLineEdit* caminho = new QLineEdit(&dialogo);
    caminho->setObjectName(QStringLiteral("caminho"));
    QPushButton* procurar = new QPushButton(QStringLiteral("Procurar..."), &dialogo);
    QObject::connect(procurar, &QPushButton::clicked, &dialogo, [&dialogo, caminho]() {
        const QString escolhido = QFileDialog::getOpenFileName(
            &dialogo, QStringLiteral("Escolher foto"), caminho->text(),
            QStringLiteral("Imagens (*.jpeg *.jpg *.png);;Todos os arquivos (*)"));
        if (!escolhido.isEmpty()) caminho->setText(escolhido);
    });

    QSpinBox* animais = new QSpinBox(&dialogo);
    animais->setObjectName(QStringLiteral("quantidade"));
    animais->setRange(0, 100000);

    QFormLayout* layout = new QFormLayout(&dialogo);
    layout->addRow(QStringLiteral("Foto (jpeg, jpg ou png):"), campoComProcurar(caminho, procurar));
    layout->addRow(QStringLiteral("Animais que o motor simulado deve detectar:"), animais);
    layout->addRow(botoesOkCancelar(dialogo));

    if (dialogo.exec() != QDialog::Accepted) {
        quantidade = 0;
        return std::string();  // o serviço recusa a imagem sem caminho
    }
    quantidade = animais->value();
    return caminho->text().toStdString();
}

int ViewContagemQt::lerQuantidadeAnimais() {
    return valorOuPergunta(quantidade, QStringLiteral("Contar gado por foto"),
                           QStringLiteral("Quantos animais o motor simulado deve detectar?"));
}

void ViewContagemQt::mostrarResultado(bool ok) {
    if (!ok) {
        QMessageBox::warning(pai, QStringLiteral("Contagem"),
                             QStringLiteral("Recusado: sem permissão, imagem inválida ou inexistente."));
    }
}

void ViewContagemQt::mostrarContagem(const Contagem& contagem) {
    QMessageBox::information(pai, QStringLiteral("Contagem"),
                             QStringLiteral("Análise realizada.\n\n"
                                            "Animais marcados: %1\n"
                                            "Tempo de análise: %2 s\n\n"
                                            "Nada foi salvo ainda; use \"Salvar última contagem\".")
                                 .arg(contagem.total())
                                 .arg(contagem.processingSeconds()));
}

std::string ViewContagemQt::lerNomeArquivo() {
    QDialog dialogo(pai);
    dialogo.setObjectName(QStringLiteral("dialogoImagem"));
    dialogo.setWindowTitle(QStringLiteral("Criar imagem de teste"));

    QLineEdit* nome = new QLineEdit(QStringLiteral("teste.png"), &dialogo);
    nome->setObjectName(QStringLiteral("nomeArquivo"));
    QPushButton* procurar = new QPushButton(QStringLiteral("Procurar..."), &dialogo);
    QObject::connect(procurar, &QPushButton::clicked, &dialogo, [&dialogo, nome]() {
        const QString escolhido = QFileDialog::getSaveFileName(
            &dialogo, QStringLiteral("Salvar imagem de teste"), nome->text(), QStringLiteral("PNG (*.png)"));
        if (!escolhido.isEmpty()) nome->setText(escolhido);
    });

    QSpinBox* campoLargura = new QSpinBox(&dialogo);
    campoLargura->setObjectName(QStringLiteral("largura"));
    campoLargura->setRange(0, 20000);  // acima de 4K, para testar o limite
    campoLargura->setValue(1920);
    QSpinBox* campoAltura = new QSpinBox(&dialogo);
    campoAltura->setObjectName(QStringLiteral("altura"));
    campoAltura->setRange(0, 20000);
    campoAltura->setValue(1080);

    QFormLayout* layout = new QFormLayout(&dialogo);
    layout->addRow(QStringLiteral("Nome do arquivo:"), campoComProcurar(nome, procurar));
    layout->addRow(QStringLiteral("Largura (pixels):"), campoLargura);
    layout->addRow(QStringLiteral("Altura (pixels):"), campoAltura);
    layout->addRow(botoesOkCancelar(dialogo));

    if (dialogo.exec() != QDialog::Accepted) {
        largura = 0;
        altura = 0;
        return std::string();  // o gerador não cria arquivo sem nome
    }
    largura = campoLargura->value();
    altura = campoAltura->value();
    return nome->text().toStdString();
}

int ViewContagemQt::lerLargura() {
    return valorOuPergunta(largura, QStringLiteral("Criar imagem de teste"), QStringLiteral("Largura em pixels:"));
}

int ViewContagemQt::lerAltura() {
    return valorOuPergunta(altura, QStringLiteral("Criar imagem de teste"), QStringLiteral("Altura em pixels:"));
}

void ViewContagemQt::mostrarImagemCriada(const std::string& nome, int largura, int altura) {
    QMessageBox::information(pai, QStringLiteral("Criar imagem de teste"),
                             QStringLiteral("Arquivo '%1' criado (%2x%3).")
                                 .arg(QString::fromStdString(nome))
                                 .arg(largura)
                                 .arg(altura));
}

void ViewContagemQt::mostrarFalhaCriacao() {
    QMessageBox::warning(pai, QStringLiteral("Criar imagem de teste"),
                         QStringLiteral("Não foi possível criar o arquivo."));
}

int ViewContagemQt::valorOuPergunta(std::optional<int>& pendente, const QString& titulo,
                                    const QString& rotulo) {
    if (pendente.has_value()) {
        const int valor = *pendente;
        pendente.reset();
        return valor;
    }
    bool ok = false;
    const int valor = QInputDialog::getInt(pai, titulo, rotulo, 0, 0, 100000, 1, &ok);
    return ok ? valor : 0;
}
