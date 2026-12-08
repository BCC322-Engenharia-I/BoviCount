/**
 * @file ComandoSQLite.cpp
 * @brief Implementação da classe ComandoSQLite.
 */
#include "sqlite/ComandoSQLite.hpp"

#include <sqlite3.h>
#include <stdexcept>

ComandoSQLite::ComandoSQLite(const ConexaoSQLite& conexao, const std::string& sql) : comando(nullptr) {
    sqlite3* banco = conexao.nativa();
    if (sqlite3_prepare_v2(banco, sql.c_str(), -1, &comando, nullptr) != SQLITE_OK) {
        throw std::runtime_error(std::string("SQL invalido: ") + sqlite3_errmsg(banco));
    }
}

ComandoSQLite::~ComandoSQLite() {
    sqlite3_finalize(comando);
}

void ComandoSQLite::vincular(int indice, int valor) {
    if (sqlite3_bind_int(comando, indice, valor) != SQLITE_OK) {
        throw std::runtime_error("Falha ao vincular parametro inteiro");
    }
}

void ComandoSQLite::vincular(int indice, const std::string& valor) {
    if (sqlite3_bind_text(comando, indice, valor.c_str(), static_cast<int>(valor.size()),
                          SQLITE_TRANSIENT) != SQLITE_OK) {
        throw std::runtime_error("Falha ao vincular parametro de texto");
    }
}

bool ComandoSQLite::proximo() {
    const int codigo = sqlite3_step(comando);
    if (codigo == SQLITE_ROW) {
        return true;
    }
    if (codigo == SQLITE_DONE) {
        return false;
    }
    throw std::runtime_error(std::string("Falha ao executar o comando: ")
                             + sqlite3_errmsg(sqlite3_db_handle(comando)));
}

int ComandoSQLite::inteiro(int coluna) const {
    return sqlite3_column_int(comando, coluna);
}

std::string ComandoSQLite::texto(int coluna) const {
    const unsigned char* valor = sqlite3_column_text(comando, coluna);
    return valor ? std::string(reinterpret_cast<const char*>(valor)) : std::string();
}
