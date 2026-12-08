/**
 * @file test_unit_servico_contagem.cpp
 * @brief Teste unitário do ServicoContagem com o motor de visão injetado.
 *
 * O motor é um dublê (MotorSimulado) escrito neste arquivo e as imagens são
 * arquivos criados na hora, só com o cabeçalho PNG ou JPEG, em uma pasta
 * temporária. Isola as regras do serviço: permissão por papel, formato, limite de
 * 4K, o motor só é chamado depois das validações e a saída só muda quando o motor
 * tem sucesso.
 * Compile com `make compile-test-unit-servico-contagem` e execute com
 * `make run-test-unit-servico-contagem`.
 */
#include <cassert>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "usuario/Usuario.hpp"
#include "usuario/Sessao.hpp"
#include "contagem/Imagem.hpp"
#include "contagem/Contagem.hpp"
#include "contagem_gado/servico_contagem_gado.h"

using namespace contagem_gado;
namespace fs = std::filesystem;

// ---------- Apoio ----------

/** @brief Pasta temporária onde os arquivos de teste são criados. */
static fs::path pasta() {
    return fs::temp_directory_path() / "bovicount_test_unit_servico_contagem";
}

/** @brief Apaga e recria a pasta temporária. */
static void limpar() {
    std::error_code erro;
    fs::remove_all(pasta(), erro);
    fs::create_directories(pasta());
}

/** @brief Grava bytes crus em um arquivo. */
static void escrever(const std::string& arquivo, const std::vector<unsigned char>& bytes) {
    std::ofstream saida(arquivo, std::ios::binary);
    saida.write(reinterpret_cast<const char*>(bytes.data()),
                static_cast<std::streamsize>(bytes.size()));
}

/** @brief Acrescenta um inteiro de 32 bits em big-endian. */
static void escreverBE32(std::vector<unsigned char>& v, std::uint32_t n) {
    v.push_back(static_cast<unsigned char>(n >> 24));
    v.push_back(static_cast<unsigned char>(n >> 16));
    v.push_back(static_cast<unsigned char>(n >> 8));
    v.push_back(static_cast<unsigned char>(n));
}

/**
 * @brief Cria um arquivo só com cabeçalho PNG válido (assinatura + IHDR).
 * @param nome    Nome do arquivo.
 * @param largura Largura em pixels.
 * @param altura  Altura em pixels.
 * @return Caminho completo do arquivo criado.
 */
static std::string criarPNG(const std::string& nome, std::uint32_t largura, std::uint32_t altura) {
    std::vector<unsigned char> b = {137, 80, 78, 71, 13, 10, 26, 10};
    escreverBE32(b, 13);
    b.push_back('I'); b.push_back('H'); b.push_back('D'); b.push_back('R');
    escreverBE32(b, largura);
    escreverBE32(b, altura);
    const unsigned char resto[] = {8, 2, 0, 0, 0, 0, 0, 0, 0};
    b.insert(b.end(), resto, resto + sizeof(resto));
    const std::string arquivo = (pasta() / nome).string();
    escrever(arquivo, b);
    return arquivo;
}

/**
 * @brief Cria um arquivo só com cabeçalho JPEG válido (SOI + SOF0).
 * @param nome    Nome do arquivo.
 * @param largura Largura em pixels.
 * @param altura  Altura em pixels.
 * @return Caminho completo do arquivo criado.
 */
static std::string criarJPEG(const std::string& nome, std::uint16_t largura, std::uint16_t altura) {
    std::vector<unsigned char> b = {0xFF, 0xD8, 0xFF, 0xC0, 0x00, 17, 8};
    b.push_back(static_cast<unsigned char>(altura >> 8));
    b.push_back(static_cast<unsigned char>(altura));
    b.push_back(static_cast<unsigned char>(largura >> 8));
    b.push_back(static_cast<unsigned char>(largura));
    const unsigned char resto[] = {3, 1, 0x22, 0, 2, 0x11, 1, 3, 0x11, 1};
    b.insert(b.end(), resto, resto + sizeof(resto));
    const std::string arquivo = (pasta() / nome).string();
    escrever(arquivo, b);
    return arquivo;
}

/** @brief Cria um arquivo com o texto dado (formato errado ou cabeçalho inválido). */
static std::string criarTexto(const std::string& nome, const std::string& texto) {
    const std::string arquivo = (pasta() / nome).string();
    std::ofstream saida(arquivo, std::ios::binary);
    saida << texto;
    return arquivo;
}

/**
 * @brief Dublê de MotorVisao: devolve sempre o mesmo número de animais, sem analisar a imagem.
 *
 * Pode ser configurado para falhar (escrevendo na saída mesmo assim) e conta as chamadas.
 */
class MotorSimulado : public MotorVisao {
private:
    int animais; ///< Quantos animais simula detectar.
    bool falha;  ///< Se true, termina indicando falha.

public:
    int chamadas; ///< Quantas vezes detect() foi chamado.

    /**
     * @brief Cria o motor simulado.
     * @param animais Quantos animais detectar em cada chamada.
     * @param falha   @c true para simular uma falha do motor.
     */
    MotorSimulado(int animais, bool falha = false)
        : animais(animais), falha(falha), chamadas(0) {}

    bool detect(const Imagem& imagem, Contagem& contagem) override {
        ++chamadas;
        Colecao<Retangulo> caixas;
        for (int i = 0; i < animais; ++i) {
            caixas.add(Retangulo(i, i, 10, 10));
        }
        contagem = Contagem(imagem, caixas, 0.5);
        return !falha;
    }
};

/** @brief Contagem de apoio (3 marcações) para conferir que uma recusa não altera a saída. */
static Contagem contagemAnterior() {
    Colecao<Retangulo> caixas;
    caixas.add(Retangulo(1, 1, 5, 5));
    caixas.add(Retangulo(2, 2, 5, 5));
    caixas.add(Retangulo(3, 3, 5, 5));
    return Contagem(Imagem("anterior.jpg"), caixas, 9.0);
}

/** @brief Confere que a contagem ainda é a de contagemAnterior(). */
static bool inalterada(const Contagem& c) {
    return c.total() == 3 && c.image().path() == "anterior.jpg" && c.processingSeconds() == 9.0;
}

// ---------- Testes ----------

/**
 * @brief DADO um motor que detecta 185 animais, QUANDO Gestor, Administrador e Funcionário contam
 *        uma foto válida, ENTÃO todos recebem 185 animais e o motor é chamado uma vez para cada.
 */
static void testeContaPorPapel() {
    limpar();
    MotorSimulado motor(185);
    const std::string foto = criarPNG("foto.png", 1920, 1080);
    ServicoContagem gestor(Sessao(Usuario(1, "Gestor", 1)), motor);
    ServicoContagem admin(Sessao(Usuario(2, "Administrador", 1)), motor);
    ServicoContagem func(Sessao(Usuario(5, "Funcionário", 1)), motor);

    Contagem a, b, c;
    assert(gestor.countByImage(Imagem(foto), a));
    assert(admin.countByImage(Imagem(foto), b));
    assert(func.countByImage(Imagem(foto), c));
    assert(a.total() == 185 && b.total() == 185 && c.total() == 185);
    assert(c.boxes().size() == 185 && c.image().path() == foto);
    assert(motor.chamadas == 3);
}

/** @brief Papel desconhecido é recusado: a saída fica intacta e o motor não é chamado. */
static void testePapelDesconhecido() {
    limpar();
    MotorSimulado motor(185);
    ServicoContagem intruso(Sessao(Usuario(7, "Visitante", 1)), motor);

    Contagem c = contagemAnterior();
    assert(!intruso.countByImage(Imagem(criarPNG("foto.png", 640, 480)), c));
    assert(inalterada(c));
    assert(motor.chamadas == 0);
}

/** @brief Formatos aceitos (jpg, jpeg, png, sem diferenciar maiúsculas) e total 0 é válido. */
static void testeFormatosAceitosEZero() {
    limpar();
    MotorSimulado motor(10);
    MotorSimulado vazio(0);
    ServicoContagem servico(Sessao(Usuario(5, "Funcionário", 1)), motor);
    ServicoContagem semAnimais(Sessao(Usuario(5, "Funcionário", 1)), vazio);

    Contagem c;
    assert(servico.countByImage(Imagem(criarPNG("a.png", 100, 100)), c));
    assert(servico.countByImage(Imagem(criarJPEG("b.jpg", 100, 100)), c));
    assert(servico.countByImage(Imagem(criarJPEG("c.jpeg", 100, 100)), c));
    assert(servico.countByImage(Imagem(criarJPEG("d.JPG", 100, 100)), c));
    assert(servico.countByImage(Imagem(criarPNG("e.PNG", 100, 100)), c));
    assert(motor.chamadas == 5);

    assert(semAnimais.countByImage(Imagem(criarPNG("f.png", 100, 100)), c));
    assert(c.total() == 0 && c.boxes().size() == 0);
}

/**
 * @brief Formato não aceito, arquivo inexistente, caminho vazio, pasta e cabeçalho inválido
 *        são recusados antes do motor, sem alterar a saída.
 */
static void testeRecusasAntesDoMotor() {
    limpar();
    MotorSimulado motor(185);
    ServicoContagem servico(Sessao(Usuario(5, "Funcionário", 1)), motor);
    fs::create_directories(pasta() / "pasta.png");

    Contagem c = contagemAnterior();
    assert(!servico.countByImage(Imagem(criarTexto("relatorio.pdf", "%PDF-1.4")), c));
    assert(!servico.countByImage(Imagem(criarTexto("foto.bmp", "BM")), c));
    assert(!servico.countByImage(Imagem(criarTexto("semextensao", "x")), c));
    assert(!servico.countByImage(Imagem((pasta() / "nao_existe.png").string()), c));
    assert(!servico.countByImage(Imagem(""), c));
    assert(!servico.countByImage(Imagem((pasta() / "pasta.png").string()), c));
    assert(!servico.countByImage(Imagem(criarTexto("falso.png", "isto nao e uma imagem")), c));
    assert(!servico.countByImage(Imagem(criarTexto("falso.jpg", "isto nao e uma imagem")), c));
    assert(!servico.countByImage(Imagem(criarTexto("vazio.png", "")), c));
    assert(!servico.countByImage(Imagem(criarTexto("curto.png", "\x89PNG")), c));
    assert(inalterada(c));
    assert(motor.chamadas == 0);
}

/**
 * @brief Limite de 4K: aceita até 3840x2160 (inclusive em retrato, PNG e JPEG) e recusa acima,
 *        sem enviar a imagem ao motor.
 */
static void testeLimite4K() {
    limpar();
    MotorSimulado motor(10);
    ServicoContagem servico(Sessao(Usuario(5, "Funcionário", 1)), motor);
    Contagem c;

    assert(servico.countByImage(Imagem(criarPNG("uhd.png", 3840, 2160)), c));
    assert(servico.countByImage(Imagem(criarPNG("retrato.png", 2160, 3840)), c));
    assert(servico.countByImage(Imagem(criarJPEG("uhd.jpg", 3840, 2160)), c));
    assert(motor.chamadas == 3);

    Contagem intacta = contagemAnterior();
    assert(!servico.countByImage(Imagem(criarPNG("largura.png", 3841, 2160)), intacta));
    assert(!servico.countByImage(Imagem(criarPNG("altura.png", 3840, 2161)), intacta));
    assert(!servico.countByImage(Imagem(criarPNG("8k.png", 7680, 4320)), intacta));
    assert(!servico.countByImage(Imagem(criarJPEG("grande.jpg", 5000, 3000)), intacta));
    assert(inalterada(intacta));
    assert(motor.chamadas == 3);
}

/** @brief Se o motor falhar, a saída continua como estava, mesmo que o motor tenha escrito nela. */
static void testeFalhaDoMotor() {
    limpar();
    MotorSimulado motor(185, true);
    ServicoContagem servico(Sessao(Usuario(5, "Funcionário", 1)), motor);

    Contagem c = contagemAnterior();
    assert(!servico.countByImage(Imagem(criarPNG("foto.png", 640, 480)), c));
    assert(motor.chamadas == 1);
    assert(inalterada(c));
}

/** @brief Uma contagem bem-sucedida substitui a saída anterior; o serviço funciona pela interface. */
static void testePolimorfismoESubstituicao() {
    limpar();
    MotorSimulado motor(7);
    ServicoContagem concreto(Sessao(Usuario(5, "Funcionário", 1)), motor);
    IServicoContagem& servico = concreto;

    Contagem c = contagemAnterior();
    assert(servico.countByImage(Imagem(criarPNG("nova.png", 640, 480)), c));
    assert(c.total() == 7);
}

/** @brief Regra de apoio: aceita até um máximo de animais e conta as consultas. */
class RegraMaximoAnimais : public Regra<Contagem> {
public:
    int maximo;                ///< Maior total aceito.
    mutable int consultas = 0; ///< Quantas vezes foi consultada.

    /** @brief Cria a regra com o máximo dado. */
    explicit RegraMaximoAnimais(int maximo) : maximo(maximo) {}

    bool allows(const Contagem& contagem) const override {
        ++consultas;
        return contagem.total() <= maximo;
    }
};

/** @brief Regra que aceita: a contagem sai normalmente. */
static void testeRegraAceita() {
    limpar();
    MotorSimulado motor(7);
    ServicoContagem servico(Sessao(Usuario(5, "Funcionário", 1)), motor);
    RegraMaximoAnimais regra(7);
    servico.add(regra);

    Contagem c;
    assert(servico.countByImage(Imagem(criarPNG("foto.png", 640, 480)), c));
    assert(c.total() == 7 && regra.consultas == 1);
}

/** @brief Basta uma regra recusar: devolve false e a saída fica intacta. */
static void testeRegraRecusa() {
    limpar();
    MotorSimulado motor(7);
    ServicoContagem concreto(Sessao(Usuario(5, "Funcionário", 1)), motor);
    IServicoContagem& servico = concreto;
    RegraMaximoAnimais aceita(100);
    RegraMaximoAnimais recusa(6);
    servico.add(aceita);
    servico.add(recusa);

    Contagem c = contagemAnterior();
    assert(!servico.countByImage(Imagem(criarPNG("foto.png", 640, 480)), c));
    assert(inalterada(c));
    assert(motor.chamadas == 1 && aceita.consultas == 1 && recusa.consultas == 1);
}

/** @brief Imagem recusada ou falha do motor não chegam às regras. */
static void testeRegraSoAvaliaAnaliseConcluida() {
    limpar();
    MotorSimulado motor(7, true);
    ServicoContagem servico(Sessao(Usuario(5, "Funcionário", 1)), motor);
    RegraMaximoAnimais regra(100);
    servico.add(regra);

    Contagem c;
    assert(!servico.countByImage(Imagem(""), c));
    assert(!servico.countByImage(Imagem(criarPNG("foto.png", 640, 480)), c));
    assert(regra.consultas == 0);
}

/**
 * @brief Executa o teste unitário de ServicoContagem e remove a pasta temporária no fim.
 * @return 0 se todos passarem (caso contrário o @c assert aborta o programa).
 */
int main() {
    std::cout << "===== TESTE UNITARIO: SERVICO CONTAGEM =====" << std::endl;
    testeContaPorPapel();
    testePapelDesconhecido();
    testeFormatosAceitosEZero();
    testeRecusasAntesDoMotor();
    testeLimite4K();
    testeFalhaDoMotor();
    testePolimorfismoESubstituicao();
    testeRegraAceita();
    testeRegraRecusa();
    testeRegraSoAvaliaAnaliseConcluida();
    std::error_code erro;
    fs::remove_all(pasta(), erro);
    std::cout << "  test_unit_servico_contagem: OK" << std::endl;
    std::cout << "============================================" << std::endl;
    return 0;
}
