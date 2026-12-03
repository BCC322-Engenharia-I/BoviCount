/**
 * @file ViewContagemConsole.cpp
 * @brief Implementação da classe ViewContagemConsole.
 */
#include "gui/ViewContagemConsole.hpp"

ViewContagemConsole::ViewContagemConsole(ConsoleIO& console) : console(console) {}

std::string ViewContagemConsole::lerCaminhoImagem() {
    return console.lerTexto("Caminho da imagem (jpeg, jpg ou png): ");
}

int ViewContagemConsole::lerQuantidadeAnimais() {
    return console.lerInt("Quantos animais o motor simulado deve detectar? ");
}

void ViewContagemConsole::mostrarResultado(bool ok) {
    console.mostrarResultado(ok);
}

void ViewContagemConsole::mostrarContagem(const Contagem& contagem) {
    console.saida() << "  Animais marcados: " << contagem.total() << std::endl;
    console.saida() << "  Tempo de analise: " << contagem.processingSeconds() << " s" << std::endl;
    console.saida() << "  (nada foi salvo ainda; use a opcao de salvar)" << std::endl;
}

std::string ViewContagemConsole::lerNomeArquivo() {
    return console.lerTexto("Nome do arquivo (ex: teste.png): ");
}

int ViewContagemConsole::lerLargura() {
    return console.lerInt("Largura em pixels: ");
}

int ViewContagemConsole::lerAltura() {
    return console.lerInt("Altura em pixels: ");
}

void ViewContagemConsole::mostrarImagemCriada(const std::string& nome, int largura, int altura) {
    console.saida() << ">> Arquivo '" << nome << "' criado ("
                    << largura << "x" << altura << ")." << std::endl;
}

void ViewContagemConsole::mostrarFalhaCriacao() {
    console.saida() << ">> Nao foi possivel criar o arquivo." << std::endl;
}
