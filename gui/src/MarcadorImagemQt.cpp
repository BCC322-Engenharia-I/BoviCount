/**
 * @file MarcadorImagemQt.cpp
 * @brief Implementação da classe MarcadorImagemQt.
 */
#include "gui/MarcadorImagemQt.hpp"

#include <filesystem>
#include <QImage>
#include <QPainter>
#include <QPen>
#include <QString>

#include "core/Iterador.hpp"
#include "contagem/Imagem.hpp"
#include "contagem/Retangulo.hpp"

bool MarcadorImagemQt::marcar(const Contagem& contagem, std::string& caminhoMarcado) {
    caminhoMarcado.clear();

    const std::string caminhoOriginal = contagem.image().path();
    if (caminhoOriginal.empty()) {
        return false;
    }

    QImage imagem;
    if (!imagem.load(QString::fromStdString(caminhoOriginal))) {
        return false;
    }

    QPainter pintor(&imagem);
    if (!pintor.isActive()) {
        return false;
    }

    // Traço vermelho sólido para manter os pixels da borda determinísticos nos testes.
    pintor.setPen(QPen(Qt::red, 2));
    const Colecao<Retangulo> caixas = contagem.boxes();
    for (Iterador<Retangulo> it = caixas.iterator(); it.hasNext();) {
        const Retangulo& caixa = it.next();
        pintor.drawRect(caixa.x(), caixa.y(), caixa.width(), caixa.height());
    }

    if (!pintor.end()) {
        return false;
    }

    const std::filesystem::path original = std::filesystem::u8path(caminhoOriginal);
    const std::string nomeMarcado = original.stem().u8string() + "_marcada.png";
    const std::filesystem::path destino = original.parent_path() / std::filesystem::u8path(nomeMarcado);
    // generic: só "/" como separador, também no Windows, onde o operator/ junta com "\"
    const std::string caminhoDestino = destino.generic_u8string();

    if (!imagem.save(QString::fromStdString(caminhoDestino), "PNG")) {
        return false;
    }

    caminhoMarcado = caminhoDestino;
    return true;
}
