/**
 * @file Contagem.cpp
 * @brief Implementação da classe Contagem.
 * @see Contagem.hpp
 */

#include "contagem/Contagem.hpp"
#include "CorpoContagem.hpp"  // cabeçalho interno, ao lado deste arquivo

Contagem::Contagem() : corpo(new CorpoContagem()) {}

Contagem::Contagem(const Imagem& imagem, const Colecao<Retangulo>& caixas, double segundos)
    : corpo(new CorpoContagem(imagem, caixas, segundos)) {}

// As operações especiais são definidas aqui, onde CorpoContagem está completo.
Contagem::Contagem(const Contagem& outra) = default;

Contagem& Contagem::operator=(const Contagem& outra) = default;

Contagem::~Contagem() = default;

int Contagem::total() const { return corpo->marcacoes.size(); }

double Contagem::processingSeconds() const { return corpo->segundos; }

Colecao<Retangulo> Contagem::boxes() const { return corpo->marcacoes; }

Imagem Contagem::image() const { return corpo->foto; }
