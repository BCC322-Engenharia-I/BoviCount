/**
 * @file ViewHistoricoQt.cpp
 * @brief Implementação da classe ViewHistoricoQt.
 */
#include "gui/ViewHistoricoQt.hpp"

#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QMessageBox>
#include <QSpinBox>
#include <QVBoxLayout>

namespace {

// Botões OK e Cancelar ligados ao diálogo.
QDialogButtonBox* botoesOkCancelar(QDialog& dialogo) {
    QDialogButtonBox* botoes =
        new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialogo);
    QObject::connect(botoes, &QDialogButtonBox::accepted, &dialogo, &QDialog::accept);
    QObject::connect(botoes, &QDialogButtonBox::rejected, &dialogo, &QDialog::reject);
    return botoes;
}

// Campo de id em que 0 significa "todos".
QSpinBox* campoIdOuTodos(QDialog& dialogo, const QString& nome) {
    QSpinBox* campo = new QSpinBox(&dialogo);
    campo->setObjectName(nome);
    campo->setRange(0, 999999);
    campo->setSpecialValueText(QStringLiteral("Todos"));
    return campo;
}

// Campo de data com calendário.
QDateEdit* campoData(QDialog& dialogo, const QString& nome, const QDate& inicial) {
    QDateEdit* campo = new QDateEdit(inicial, &dialogo);
    campo->setObjectName(nome);
    campo->setCalendarPopup(true);
    campo->setDisplayFormat(QStringLiteral("dd/MM/yyyy"));
    return campo;
}

Data paraData(const QDate& data) {
    return Data(data.year(), data.month(), data.day());
}

} // namespace

ViewHistoricoQt::ViewHistoricoQt(QWidget* pai)
    : pai(pai),
      janela(pai),
      tabela(new QTableWidget(0, 7, &janela)),
      semRegistros(new QLabel(QStringLiteral("(nenhuma contagem encontrada ou sem permissão)"), &janela)),
      totalCalculado(0),
      pastos(),
      confirmado(),
      salvamentoCancelado(false),
      filtroCancelado(false) {
    janela.setObjectName(QStringLiteral("janelaHistorico"));
    janela.setWindowTitle(QStringLiteral("Histórico de contagens"));
    janela.setModal(false);

    tabela->setObjectName(QStringLiteral("tabelaRegistros"));
    tabela->setHorizontalHeaderLabels({QStringLiteral("Id"), QStringLiteral("Data e hora"),
                                       QStringLiteral("Operador"), QStringLiteral("Pasto"),
                                       QStringLiteral("Calculado"), QStringLiteral("Confirmado"),
                                       QStringLiteral("Imagem")});
    tabela->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabela->setSelectionMode(QAbstractItemView::NoSelection);
    tabela->verticalHeader()->setVisible(false);
    tabela->horizontalHeader()->setStretchLastSection(true);
    semRegistros->setObjectName(QStringLiteral("semRegistros"));

    QVBoxLayout* layout = new QVBoxLayout(&janela);
    layout->addWidget(semRegistros);
    layout->addWidget(tabela);
    janela.resize(760, 320);
}

void ViewHistoricoQt::mostrarSemContagem() {
    QMessageBox::information(pai, QStringLiteral("Salvar última contagem"),
                             QStringLiteral("Nenhuma contagem para salvar. Conte uma foto primeiro."));
}

void ViewHistoricoQt::mostrarContagemCalculada(int total) {
    totalCalculado = total;
}

void ViewHistoricoQt::mostrarPastos(const Colecao<Pasto>& lista) {
    pastos.clear();
    for (Iterador<Pasto> it = lista.iterator(); it.hasNext(); ) {
        pastos.push_back(it.next());
    }
}

int ViewHistoricoQt::lerIdPasto() {
    QDialog dialogo(pai);
    dialogo.setObjectName(QStringLiteral("dialogoSalvar"));
    dialogo.setWindowTitle(QStringLiteral("Salvar última contagem"));

    QFormLayout* layout = new QFormLayout(&dialogo);
    layout->addRow(new QLabel(QStringLiteral("Contagem calculada: <b>%1</b> animais").arg(totalCalculado), &dialogo));

    // com pastos, escolhe numa lista; sem pastos, informa o número
    QComboBox* escolha = nullptr;
    QSpinBox* numero = nullptr;
    if (!pastos.empty()) {
        escolha = new QComboBox(&dialogo);
        escolha->setObjectName(QStringLiteral("pasto"));
        for (const Pasto& pasto : pastos) {
            escolha->addItem(QStringLiteral("[%1] %2 | %3")
                                 .arg(pasto.id())
                                 .arg(QString::fromStdString(pasto.name()),
                                      QString::fromStdString(pasto.location())),
                             pasto.id());
        }
        layout->addRow(QStringLiteral("Pasto contado:"), escolha);
    } else {
        numero = new QSpinBox(&dialogo);
        numero->setObjectName(QStringLiteral("idPasto"));
        numero->setRange(0, 999999);
        layout->addRow(QStringLiteral("Id do pasto contado:"), numero);
    }

    QSpinBox* total = new QSpinBox(&dialogo);
    total->setObjectName(QStringLiteral("totalConfirmado"));
    total->setRange(0, 1000000);
    total->setValue(totalCalculado);
    layout->addRow(QStringLiteral("Total confirmado (pode corrigir):"), total);
    layout->addRow(botoesOkCancelar(dialogo));

    if (dialogo.exec() != QDialog::Accepted) {
        salvamentoCancelado = true;
        confirmado = 0;
        return 0;
    }
    salvamentoCancelado = false;
    confirmado = total->value();
    return escolha != nullptr ? escolha->currentData().toInt() : numero->value();
}

int ViewHistoricoQt::lerTotalConfirmado() {
    if (confirmado.has_value()) {
        const int valor = *confirmado;
        confirmado.reset();
        return valor;
    }
    bool ok = false;
    const int valor = QInputDialog::getInt(pai, QStringLiteral("Salvar última contagem"),
                                           QStringLiteral("Total confirmado:"), totalCalculado, 0, 1000000,
                                           1, &ok);
    return ok ? valor : 0;
}

bool ViewHistoricoQt::confirmarSalvamento() {
    if (salvamentoCancelado) {
        salvamentoCancelado = false;
        return false;
    }
    return QMessageBox::question(pai, QStringLiteral("Salvar última contagem"),
                                 QStringLiteral("Confirma o salvamento?"),
                                 QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes;
}

void ViewHistoricoQt::mostrarCancelamento() {
    QMessageBox::information(pai, QStringLiteral("Salvar última contagem"),
                             QStringLiteral("Cancelado. Nada foi salvo."));
}

void ViewHistoricoQt::mostrarResultado(bool ok) {
    if (!ok) {
        QMessageBox::warning(pai, QStringLiteral("Salvar última contagem"),
                             QStringLiteral("Recusado: sem permissão, dados inválidos ou item inexistente."));
    }
}

void ViewHistoricoQt::mostrarRegistroSalvo(const Registro& registro) {
    QMessageBox::information(pai, QStringLiteral("Salvar última contagem"),
                             QStringLiteral("Registro %1 salvo: calculado %2, confirmado %3.")
                                 .arg(registro.id())
                                 .arg(registro.automaticTotal())
                                 .arg(registro.confirmedTotal()));
}

FiltroHistorico ViewHistoricoQt::lerFiltro() {
    QDialog dialogo(pai);
    dialogo.setObjectName(QStringLiteral("dialogoFiltro"));
    dialogo.setWindowTitle(QStringLiteral("Filtro do histórico"));

    const QDate hoje = QDate::currentDate();
    QDateEdit* inicio = campoData(dialogo, QStringLiteral("inicio"), hoje.addDays(-30));
    QDateEdit* fim = campoData(dialogo, QStringLiteral("fim"), hoje);
    QSpinBox* pasto = campoIdOuTodos(dialogo, QStringLiteral("pastoFiltro"));
    QSpinBox* operador = campoIdOuTodos(dialogo, QStringLiteral("operadorFiltro"));

    QFormLayout* layout = new QFormLayout(&dialogo);
    layout->addRow(QStringLiteral("Data inicial:"), inicio);
    layout->addRow(QStringLiteral("Data final:"), fim);
    layout->addRow(QStringLiteral("Id do pasto:"), pasto);
    layout->addRow(QStringLiteral("Id do funcionário:"), operador);
    layout->addRow(botoesOkCancelar(dialogo));

    filtroCancelado = dialogo.exec() != QDialog::Accepted;
    return FiltroHistorico(paraData(inicio->date()), paraData(fim->date()), pasto->value(), operador->value());
}

void ViewHistoricoQt::mostrarRegistros(const Colecao<Registro>& registros) {
    if (consultaCancelada()) {
        return;
    }

    tabela->setRowCount(static_cast<int>(registros.size()));
    int linha = 0;
    for (Iterador<Registro> it = registros.iterator(); it.hasNext(); ++linha) {
        const Registro& r = it.next();
        const DataHora dh = r.dateTime();
        const QString quando = QStringLiteral("%1/%2/%3 %4:%5:%6")
                                   .arg(dh.date().day(), 2, 10, QLatin1Char('0'))
                                   .arg(dh.date().month(), 2, 10, QLatin1Char('0'))
                                   .arg(dh.date().year())
                                   .arg(dh.hour(), 2, 10, QLatin1Char('0'))
                                   .arg(dh.minute(), 2, 10, QLatin1Char('0'))
                                   .arg(dh.second(), 2, 10, QLatin1Char('0'));
        tabela->setItem(linha, 0, new QTableWidgetItem(QString::number(r.id())));
        tabela->setItem(linha, 1, new QTableWidgetItem(quando));
        tabela->setItem(linha, 2, new QTableWidgetItem(QString::number(r.operatorId())));
        tabela->setItem(linha, 3, new QTableWidgetItem(QString::number(r.pastureId())));
        tabela->setItem(linha, 4, new QTableWidgetItem(QString::number(r.automaticTotal())));
        tabela->setItem(linha, 5, new QTableWidgetItem(QString::number(r.confirmedTotal())));
        tabela->setItem(linha, 6, new QTableWidgetItem(QString::fromStdString(r.imagePath())));
    }
    semRegistros->setVisible(registros.size() == 0);
    tabela->setVisible(registros.size() != 0);
    janela.show();
    janela.raise();
}

void ViewHistoricoQt::mostrarErro(double taxa) {
    if (consultaCancelada()) {
        return;
    }
    QMessageBox::information(pai, QStringLiteral("Erro da contagem"),
                             QStringLiteral("Erro médio da contagem: %1%").arg(taxa));
}

void ViewHistoricoQt::mostrarErroIndisponivel() {
    if (consultaCancelada()) {
        return;
    }
    QMessageBox::warning(pai, QStringLiteral("Erro da contagem"),
                         QStringLiteral("Não foi possível calcular (sem permissão ou sem contagens no período)."));
}

void ViewHistoricoQt::mostrarFalhaMarcacao() {
    QMessageBox::warning(pai, QStringLiteral("Salvar contagem"),
                         QStringLiteral("Não foi possível gerar a imagem marcada. Nada foi salvo."));
}

bool ViewHistoricoQt::consultaCancelada() {
    const bool cancelada = filtroCancelado;
    filtroCancelado = false;
    return cancelada;
}
