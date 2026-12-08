/**
 * @file BancoTemporario.hpp
 * @brief Auxiliar dos testes de dataAccess: arquivo de banco temporário.
 *
 * Os testes dos mapeadores e da fábrica de repositórios gravam em arquivos de
 * verdade. Cada teste pede o seu arquivo com bancoTemporario(), que apaga o que
 * sobrou de uma execução anterior (inclusive do teste que falhou no meio), de
 * modo que o teste sempre começa com um arquivo novo. Os arquivos ficam em
 * `bin/`, apagada por `make clean` e ignorada pelo Git, e os testes devem ser
 * executados a partir da raiz do projeto (como o `make` faz).
 */
#ifndef BANCO_TEMPORARIO_HPP
#define BANCO_TEMPORARIO_HPP

#include <cstdio>
#include <string>

/**
 * @brief Devolve o caminho de um arquivo de banco que ainda não existe.
 *
 * @param nome Nome que identifica o teste (ex.: "mapeador_pasto_persistencia").
 * @return Caminho `bin/test_banco_<nome>.db`, com o arquivo (e o seu diário do
 *         SQLite) já apagado. Nenhuma conexão pode estar aberta sobre ele.
 */
inline std::string bancoTemporario(const std::string& nome) {
    const std::string caminho = "bin/test_banco_" + nome + ".db";
    std::remove(caminho.c_str());
    std::remove((caminho + "-journal").c_str());
    return caminho;
}

#endif // BANCO_TEMPORARIO_HPP
