/**
 * @file MapeadorPasto.cpp
 * @brief Implementação da classe MapeadorPasto.
 */
#include "pasto/MapeadorPasto.hpp"

#include "sqlite/ComandoSQLite.hpp"

namespace {

/** @brief Monta um Pasto a partir da linha atual de SELECT id, id_propriedade, nome, localizacao, capacidade. */
Pasto lerPasto(const ComandoSQLite& comando) {
    return Pasto(comando.inteiro(0),
                 DadosPasto(comando.texto(2), comando.texto(3), comando.inteiro(4)),
                 comando.inteiro(1));
}

/** @brief Colunas lidas por buscar e listar, na ordem que lerPasto espera. */
const char* const COLUNAS = "SELECT id, id_propriedade, nome, localizacao, capacidade FROM pasto ";

}

MapeadorPasto::MapeadorPasto(ConexaoSQLite& conexaoDoBanco) : conexao(conexaoDoBanco) {}

bool MapeadorPasto::existeNome(int idPropriedade, const std::string& nome, int idIgnorado) const {
    ComandoSQLite comando(conexao,
        "SELECT 1 FROM pasto WHERE id_propriedade = ? AND nome = ? AND id <> ? LIMIT 1");
    comando.vincular(1, idPropriedade);
    comando.vincular(2, nome);
    comando.vincular(3, idIgnorado);
    return comando.proximo();
}

Pasto MapeadorPasto::inserir(const DadosPasto& dados, int idPropriedade) {
    ComandoSQLite comando(conexao,
        "INSERT INTO pasto (id_propriedade, nome, localizacao, capacidade) VALUES (?, ?, ?, ?)");
    comando.vincular(1, idPropriedade);
    comando.vincular(2, dados.name());
    comando.vincular(3, dados.location());
    comando.vincular(4, dados.capacity());
    comando.proximo();
    return Pasto(static_cast<int>(conexao.ultimoIdInserido()), dados, idPropriedade);
}

bool MapeadorPasto::buscar(int idPasto, Pasto& pasto) const {
    ComandoSQLite comando(conexao, std::string(COLUNAS) + "WHERE id = ?");
    comando.vincular(1, idPasto);
    if (!comando.proximo()) {
        return false;
    }
    pasto = lerPasto(comando);
    return true;
}

std::vector<Pasto> MapeadorPasto::listar(int idPropriedade) const {
    std::vector<Pasto> resultado;
    ComandoSQLite comando(conexao, std::string(COLUNAS) + "WHERE id_propriedade = ? ORDER BY id");
    comando.vincular(1, idPropriedade);
    while (comando.proximo()) {
        resultado.push_back(lerPasto(comando));
    }
    return resultado;
}

bool MapeadorPasto::atualizar(int idPasto, const DadosPasto& dados) {
    ComandoSQLite comando(conexao,
        "UPDATE pasto SET nome = ?, localizacao = ?, capacidade = ? WHERE id = ?");
    comando.vincular(1, dados.name());
    comando.vincular(2, dados.location());
    comando.vincular(3, dados.capacity());
    comando.vincular(4, idPasto);
    comando.proximo();
    return conexao.linhasAlteradas() > 0;
}

bool MapeadorPasto::remover(int idPasto) {
    ComandoSQLite comando(conexao, "DELETE FROM pasto WHERE id = ?");
    comando.vincular(1, idPasto);
    comando.proximo();
    return conexao.linhasAlteradas() > 0;
}

void MapeadorPasto::registrarContagem(int idPasto) {
    ComandoSQLite comando(conexao, "UPDATE pasto SET com_contagem = 1 WHERE id = ?");
    comando.vincular(1, idPasto);
    comando.proximo();
}

bool MapeadorPasto::temContagens(int idPasto) const {
    ComandoSQLite comando(conexao, "SELECT 1 FROM pasto WHERE id = ? AND com_contagem = 1");
    comando.vincular(1, idPasto);
    return comando.proximo();
}
