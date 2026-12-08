/**
 * @file ViewPastosQt.cpp
 * @brief Implementação da classe ViewPastosQt.
 */
#include "gui/ViewPastosQt.hpp"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QSpinBox>
#include <QStringList>
#include <QVBoxLayout>

ViewPastosQt::ViewPastosQt(QWidget* pai)
    : pai(pai),
      lista(pai),
      tabela(new QTableWidget(0, 4, &lista)),
      semPastos(new QLabel(QStringLiteral("(nenhum pasto encontrado)"), &lista)),
      ultimos(),
      idEscolhido(0) {
    lista.setObjectName(QStringLiteral("janelaPastos"));
    lista.setModal(false);

    tabela->setObjectName(QStringLiteral("tabelaPastos"));
    tabela->setHorizontalHeaderLabels(
        {QStringLiteral("Id"), QStringLiteral("Nome"), QStringLiteral("Localização"), QStringLiteral("Capacidade")});
    tabela->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabela->setSelectionMode(QAbstractItemView::NoSelection);
    tabela->verticalHeader()->setVisible(false);
    tabela->horizontalHeader()->setStretchLastSection(true);
    semPastos->setObjectName(QStringLiteral("semPastos"));

    QVBoxLayout* layout = new QVBoxLayout(&lista);
    layout->addWidget(semPastos);
    layout->addWidget(tabela);
    lista.resize(520, 300);
}

std::string ViewPastosQt::lerBusca() {
    bool ok = false;
    const QString texto = QInputDialog::getText(pai, QStringLiteral("Consultar pastos"),
                                                QStringLiteral("Nome (vazio = todos):"),
                                                QLineEdit::Normal, QString(), &ok);
    return ok ? texto.toStdString() : std::string();
}

DadosPasto ViewPastosQt::lerNovoPasto() {
    return lerDados(QStringLiteral("Cadastrar pasto"), DadosPasto("", "", 0));
}

int ViewPastosQt::lerIdParaEdicao() {
    idEscolhido = escolherPasto(QStringLiteral("Editar pasto"));
    return idEscolhido;
}

DadosPasto ViewPastosQt::lerDadosEdicao() {
    DadosPasto atuais("", "", 0);
    for (const Pasto& pasto : ultimos) {
        if (pasto.id() == idEscolhido) {
            atuais = DadosPasto(pasto.name(), pasto.location(), pasto.capacity());
        }
    }
    return lerDados(QStringLiteral("Editar pasto"), atuais);
}

int ViewPastosQt::lerIdParaRemocao() {
    return escolherPasto(QStringLiteral("Remover pasto"));
}

void ViewPastosQt::mostrarPastos(const Colecao<Pasto>& pastos) {
    ultimos.clear();
    for (Iterador<Pasto> it = pastos.iterator(); it.hasNext(); ) {
        ultimos.push_back(it.next());
    }
    atualizarLista(QStringLiteral("Pastos"));
}

void ViewPastosQt::mostrarPasto(const Pasto& pasto) {
    ultimos.assign(1, pasto);
    atualizarLista(QStringLiteral("Pasto"));
}

void ViewPastosQt::mostrarResultado(bool ok) {
    if (ok) {
        QMessageBox::information(pai, QStringLiteral("BoviCount"), QStringLiteral("Operação realizada."));
    } else {
        QMessageBox::warning(pai, QStringLiteral("BoviCount"),
                             QStringLiteral("Recusado: sem permissão, dados inválidos ou item inexistente."));
    }
}

void ViewPastosQt::atualizarLista(const QString& titulo) {
    lista.setWindowTitle(titulo);
    tabela->setRowCount(static_cast<int>(ultimos.size()));
    for (int linha = 0; linha < static_cast<int>(ultimos.size()); ++linha) {
        const Pasto& pasto = ultimos[static_cast<std::size_t>(linha)];
        tabela->setItem(linha, 0, new QTableWidgetItem(QString::number(pasto.id())));
        tabela->setItem(linha, 1, new QTableWidgetItem(QString::fromStdString(pasto.name())));
        tabela->setItem(linha, 2, new QTableWidgetItem(QString::fromStdString(pasto.location())));
        tabela->setItem(linha, 3, new QTableWidgetItem(QString::number(pasto.capacity())));
    }
    semPastos->setVisible(ultimos.empty());
    tabela->setVisible(!ultimos.empty());
    lista.show();
    lista.raise();
}

int ViewPastosQt::escolherPasto(const QString& titulo) {
    bool ok = false;
    if (ultimos.empty()) {
        const int id = QInputDialog::getInt(pai, titulo, QStringLiteral("Id do pasto:"), 0, 0, 999999, 1, &ok);
        return ok ? id : 0;
    }

    QStringList itens;
    for (const Pasto& pasto : ultimos) {
        itens << QStringLiteral("[%1] %2 | %3")
                     .arg(pasto.id())
                     .arg(QString::fromStdString(pasto.name()), QString::fromStdString(pasto.location()));
    }
    const QString escolhido = QInputDialog::getItem(pai, titulo, QStringLiteral("Pasto:"), itens, 0, false, &ok);
    const int indice = itens.indexOf(escolhido);
    if (!ok || indice < 0) {
        return 0;
    }
    return ultimos[static_cast<std::size_t>(indice)].id();
}

DadosPasto ViewPastosQt::lerDados(const QString& titulo, const DadosPasto& inicial) {
    QDialog dialogo(pai);
    dialogo.setObjectName(QStringLiteral("dialogoPasto"));
    dialogo.setWindowTitle(titulo);

    QLineEdit* nome = new QLineEdit(QString::fromStdString(inicial.name()), &dialogo);
    nome->setObjectName(QStringLiteral("nome"));
    QLineEdit* localizacao = new QLineEdit(QString::fromStdString(inicial.location()), &dialogo);
    localizacao->setObjectName(QStringLiteral("localizacao"));
    QSpinBox* capacidade = new QSpinBox(&dialogo);
    capacidade->setObjectName(QStringLiteral("capacidade"));
    capacidade->setRange(0, 1000000);
    capacidade->setValue(inicial.capacity());

    QDialogButtonBox* botoes =
        new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialogo);
    QObject::connect(botoes, &QDialogButtonBox::accepted, &dialogo, &QDialog::accept);
    QObject::connect(botoes, &QDialogButtonBox::rejected, &dialogo, &QDialog::reject);

    QFormLayout* layout = new QFormLayout(&dialogo);
    layout->addRow(QStringLiteral("Nome:"), nome);
    layout->addRow(QStringLiteral("Localização:"), localizacao);
    layout->addRow(QStringLiteral("Capacidade máxima:"), capacidade);
    layout->addRow(botoes);

    if (dialogo.exec() != QDialog::Accepted) {
        return DadosPasto("", "", 0);  // o serviço recusa dados vazios
    }
    return DadosPasto(nome->text().toStdString(), localizacao->text().toStdString(), capacidade->value());
}
