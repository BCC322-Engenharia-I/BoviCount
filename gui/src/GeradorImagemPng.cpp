/**
 * @file GeradorImagemPng.cpp
 * @brief Implementação da classe GeradorImagemPng.
 */
#include "gui/GeradorImagemPng.hpp"
#include <fstream>

bool GeradorImagemPng::gerar(const std::string& caminho, int largura, int altura) {
    std::ofstream arq(caminho.c_str(), std::ios::binary);
    if (!arq) {
        return false;
    }

    const unsigned char assinatura[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    for (int i = 0; i < 8; ++i) arq.put(static_cast<char>(assinatura[i]));
    escreverInt32(arq, 13);
    arq.put('I'); arq.put('H'); arq.put('D'); arq.put('R');
    escreverInt32(arq, static_cast<unsigned int>(largura));
    escreverInt32(arq, static_cast<unsigned int>(altura));
    const unsigned char resto[9] = {8, 2, 0, 0, 0, 0, 0, 0, 0};
    for (int i = 0; i < 9; ++i) arq.put(static_cast<char>(resto[i]));
    return true;
}

void GeradorImagemPng::escreverInt32(std::ostream& arq, unsigned int n) {
    arq.put(static_cast<char>((n >> 24) & 0xFF));
    arq.put(static_cast<char>((n >> 16) & 0xFF));
    arq.put(static_cast<char>((n >> 8) & 0xFF));
    arq.put(static_cast<char>(n & 0xFF));
}
