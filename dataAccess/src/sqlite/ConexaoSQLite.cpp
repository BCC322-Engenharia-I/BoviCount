/**
 * @file ConexaoSQLite.cpp
 * @brief Implementação da classe ConexaoSQLite.
 */
#include "sqlite/ConexaoSQLite.hpp"

#include <sqlite3.h>
#include <stdexcept>

namespace {

/** @brief Esquema do BoviCount; seguro de repetir porque só cria o que falta. */
const char* const ESQUEMA =
    "CREATE TABLE IF NOT EXISTS pasto ("
    "  id             INTEGER PRIMARY KEY AUTOINCREMENT,"
    "  id_propriedade INTEGER NOT NULL,"
    "  nome           TEXT    NOT NULL,"
    "  localizacao    TEXT    NOT NULL,"
    "  capacidade     INTEGER NOT NULL,"
    "  com_contagem   INTEGER NOT NULL DEFAULT 0"
    ");"
    "CREATE INDEX IF NOT EXISTS idx_pasto_propriedade ON pasto (id_propriedade);"
    "CREATE TABLE IF NOT EXISTS registro ("
    "  id               INTEGER PRIMARY KEY AUTOINCREMENT,"
    "  id_propriedade   INTEGER NOT NULL,"
    "  data_hora        TEXT    NOT NULL,"
    "  id_operador      INTEGER NOT NULL,"
    "  id_pasto         INTEGER NOT NULL,"
    "  total_automatico INTEGER NOT NULL,"
    "  total_confirmado INTEGER NOT NULL,"
    "  caminho_imagem   TEXT    NOT NULL"
    ");"
    "CREATE INDEX IF NOT EXISTS idx_registro_propriedade ON registro (id_propriedade);";

/** @brief Tempo, em milissegundos, que o SQLite espera se o arquivo estiver travado. */
const int ESPERA_MS = 5000;

}

ConexaoSQLite::ConexaoSQLite(const std::string& caminho) : banco(nullptr) {
    const int codigo = sqlite3_open_v2(caminho.c_str(), &banco,
                                       SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr);
    if (codigo != SQLITE_OK) {
        const std::string motivo = banco ? sqlite3_errmsg(banco) : "sem memoria";
        sqlite3_close(banco);
        banco = nullptr;
        throw std::runtime_error("Nao foi possivel abrir o banco '" + caminho + "': " + motivo);
    }
    sqlite3_busy_timeout(banco, ESPERA_MS);

    try {
        criarEsquema();
    } catch (...) {
        sqlite3_close(banco);
        banco = nullptr;
        throw;
    }
}

ConexaoSQLite::~ConexaoSQLite() {
    sqlite3_close(banco);
}

void ConexaoSQLite::criarEsquema() {
    executar(ESQUEMA);
}

void ConexaoSQLite::executar(const std::string& sql) {
    char* mensagem = nullptr;
    if (sqlite3_exec(banco, sql.c_str(), nullptr, nullptr, &mensagem) != SQLITE_OK) {
        const std::string motivo = mensagem ? mensagem : "erro desconhecido";
        sqlite3_free(mensagem);
        throw std::runtime_error("Falha no SQLite: " + motivo);
    }
}

long long ConexaoSQLite::ultimoIdInserido() const {
    return sqlite3_last_insert_rowid(banco);
}

int ConexaoSQLite::linhasAlteradas() const {
    return sqlite3_changes(banco);
}

sqlite3* ConexaoSQLite::nativa() const {
    return banco;
}
