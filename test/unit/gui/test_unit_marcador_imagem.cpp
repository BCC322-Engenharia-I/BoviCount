/**
 * @file test_unit_marcador_imagem.cpp
 * @brief Teste unitário do GeradorImagemPng e do MarcadorImagemQt, sem QApplication.
 */
#include <cassert>
#include <filesystem>
#include <iostream>
#include <string>

#include <QColor>
#include <QImage>

#include "contagem/Contagem.hpp"
#include "gui/GeradorImagemPng.hpp"
#include "gui/MarcadorImagemQt.hpp"

namespace fs = std::filesystem;

/** @brief Testa a criação de um PNG branco completo e a gravação da cópia marcada. */
static void testeGeracaoEMarcacao() {
    const fs::path pasta = fs::temp_directory_path() / "bovicount_test_marcador_imagem";
    std::error_code erro;
    fs::remove_all(pasta, erro);
    fs::create_directories(pasta);

    const fs::path original = pasta / "foto.teste.png";
    GeradorImagemPng gerador;
    assert(gerador.gerar(original.u8string(), 120, 90));

    QImage foto(QString::fromStdString(original.u8string()));
    assert(!foto.isNull());
    assert(foto.width() == 120 && foto.height() == 90);
    assert(foto.pixelColor(0, 0) == QColor(Qt::white));

    Colecao<Retangulo> caixas;
    caixas.add(Retangulo(12, 14, 30, 25));
    caixas.add(Retangulo(60, 40, 20, 18));
    const Contagem contagem(Imagem(original.u8string()), caixas, 1.25);

    MarcadorImagemQt marcador;
    std::string caminhoMarcado;
    assert(marcador.marcar(contagem, caminhoMarcado));

    const fs::path esperado = pasta / "foto.teste_marcada.png";
    assert(fs::exists(esperado));
    assert(fs::u8path(caminhoMarcado) == esperado);
    // o caminho devolvido (e gravado no Registro) usa só "/", mesmo com "\" na foto original
    assert(caminhoMarcado.find('\\') == std::string::npos);

    QImage marcada(QString::fromStdString(caminhoMarcado));
    assert(!marcada.isNull());
    assert(marcada.size() == foto.size());
    assert(marcada.pixelColor(12, 14) == QColor(Qt::red));
    assert(marcada.pixelColor(20, 20) == QColor(Qt::white));
    assert(marcada.pixelColor(60, 40) == QColor(Qt::red));

    fs::remove_all(pasta, erro);
}

/** @brief Caminho inválido deve falhar e não deixar caminho de saída residual. */
static void testeFalhaAoAbrirFoto() {
    MarcadorImagemQt marcador;
    Colecao<Retangulo> caixas;
    const Contagem contagem(Imagem("arquivo_que_nao_existe_bovicount.png"), caixas, 0.0);
    std::string caminhoMarcado = "caminho_antigo.png";

    assert(!marcador.marcar(contagem, caminhoMarcado));
    assert(caminhoMarcado.empty());
}

/** @brief Dimensões inválidas não geram arquivo. */
static void testeGeradorRecusaDimensoesInvalidas() {
    GeradorImagemPng gerador;
    const fs::path arquivo = fs::temp_directory_path() / "bovicount_imagem_invalida.png";
    std::error_code erro;
    fs::remove(arquivo, erro);

    assert(!gerador.gerar(arquivo.u8string(), 0, 100));
    assert(!fs::exists(arquivo));
}

/**
 * @brief Executa os testes do gerador e do marcador.
 * @return 0 se todos passarem.
 *
 * Não é criado QApplication: o teste verifica o uso de QImage e QPainter no modo
 * de console, como exigido pela Sprint 8.
 */
int main() {
    std::cout << "===== TESTE UNITARIO: MARCADOR DE IMAGEM =====" << std::endl;
    testeGeracaoEMarcacao();
    testeFalhaAoAbrirFoto();
    testeGeradorRecusaDimensoesInvalidas();
    std::cout << "  test_unit_marcador_imagem: OK" << std::endl;
    std::cout << "==============================================" << std::endl;
    return 0;
}
