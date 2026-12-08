/**
 * @file ConsoleIO.hpp
 * @brief Declaração da classe ConsoleIO.
 */
#ifndef CONSOLE_IO_HPP
#define CONSOLE_IO_HPP


#include "core/Exportacao.hpp"
#include <iostream>
#include <string>

/**
 * @brief Entrada e saída de texto compartilhada pelas views de console.
 *
 * Os fluxos são injetados pelo construtor; por padrão são o teclado e a tela.
 * Se a entrada acabar durante uma leitura, o programa é encerrado.
 */
class BOVICOUNT_GUI_API ConsoleIO {
public:
    /**
     * @brief Cria a entrada e saída sobre dois fluxos.
     * @param entrada De onde ler; deve viver mais que este objeto.
     * @param saida   Onde escrever; deve viver mais que este objeto.
     */
    explicit ConsoleIO(std::istream& entrada = std::cin, std::ostream& saida = std::cout);

    /** @brief Cópia proibida: o objeto está ligado aos fluxos. */
    ConsoleIO(const ConsoleIO&) = delete;

    /** @brief Atribuição proibida: o objeto está ligado aos fluxos. */
    ConsoleIO& operator=(const ConsoleIO&) = delete;

    /** @brief Destrutor. */
    ~ConsoleIO() = default;

    /**
     * @brief Faz uma pergunta e lê uma linha.
     * @param pergunta Texto exibido antes da leitura.
     * @return Linha digitada.
     */
    std::string lerTexto(const std::string& pergunta);

    /**
     * @brief Faz uma pergunta e lê um número inteiro.
     * @param pergunta Texto exibido antes da leitura.
     * @return Número digitado; texto inválido vira 0.
     */
    int lerInt(const std::string& pergunta);

    /**
     * @brief Faz uma pergunta de sim ou não.
     * @param pergunta Texto exibido, seguido de " (s/n): ".
     * @return @c true se a resposta for "s" ou "S".
     */
    bool lerSimNao(const std::string& pergunta);

    /**
     * @brief Exibe a mensagem padrão de operação realizada ou recusada.
     * @param ok @c true se foi realizada, @c false se foi recusada.
     */
    void mostrarResultado(bool ok);

    /**
     * @brief Fluxo de saída, para as views escreverem.
     * @return O fluxo injetado.
     */
    std::ostream& saida();

private:
    std::istream& fluxoEntrada; ///< De onde as respostas são lidas.
    std::ostream& fluxoSaida;   ///< Onde os textos são escritos.
};

#endif // CONSOLE_IO_HPP