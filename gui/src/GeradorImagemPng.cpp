/**
 * @file GeradorImagemPng.cpp
 * @brief Implementação da classe GeradorImagemPng.
 */
#include "gui/GeradorImagemPng.hpp"

#include <QImage>
#include <QString>

bool GeradorImagemPng::gerar(const std::string& caminho, int largura, int altura) {
    if (caminho.empty() || largura <= 0 || altura <= 0) {
        return false;
    }

    QImage imagem(largura, altura, QImage::Format_RGB32);
    if (imagem.isNull()) {
        return false;
    }

    imagem.fill(Qt::white);
    return imagem.save(QString::fromStdString(caminho), "PNG");
}
