/**
 * @file RegraNomeMinimoPasto.cpp
 * @brief Implementação da classe RegraNomeMinimoPasto.
 */
#include "fazendaX/RegraNomeMinimoPasto.hpp"

#include <string>

bool RegraNomeMinimoPasto::allows(const DadosPasto& dados) const {
    const std::string& nome = dados.name();
    int letras = 0;
    for (const char c : nome) {
        const unsigned char byte = static_cast<unsigned char>(c);
        const bool letraAscii = (byte >= 'a' && byte <= 'z') || (byte >= 'A' && byte <= 'Z');
        const bool inicioForaDoAscii = byte >= 0xC0;  // 1º byte de um caractere UTF-8 de 2 a 4 bytes
        if (letraAscii || inicioForaDoAscii) ++letras;
    }
    return letras >= MINIMO_LETRAS;
}
