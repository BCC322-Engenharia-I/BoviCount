/**
 * @file MapeadorRegistro.cpp
 * @brief Implementação da classe MapeadorRegistro.
 */
#include "historico/MapeadorRegistro.hpp"

#include <cstdio>
#include "sqlite/ComandoSQLite.hpp"

namespace {

/** @brief Escreve o momento como AAAA-MM-DD HH:MM:SS. */
std::string formatar(const DataHora& dataHora) {
    char texto[32];
    std::snprintf(texto, sizeof(texto), "%04d-%02d-%02d %02d:%02d:%02d",
                  dataHora.date().year(), dataHora.date().month(), dataHora.date().day(),
                  dataHora.hour(), dataHora.minute(), dataHora.second());
    return texto;
}

/** @brief Lê um momento escrito por formatar; devolve o momento padrão se o texto estiver errado. */
DataHora interpretar(const std::string& texto) {
    int ano = 0, mes = 0, dia = 0, hora = 0, minuto = 0, segundo = 0;
    if (std::sscanf(texto.c_str(), "%d-%d-%d %d:%d:%d", &ano, &mes, &dia, &hora, &minuto, &segundo) != 6) {
        return DataHora();
    }
    return DataHora(Data(ano, mes, dia), hora, minuto, segundo);
}

}

MapeadorRegistro::MapeadorRegistro(ConexaoSQLite& conexaoDoBanco) : conexao(conexaoDoBanco) {}

Registro MapeadorRegistro::inserir(const DataHora& dataHora, int idOperador, int idPasto,
                                   int totalAutomatico, int totalConfirmado,
                                   const std::string& caminhoImagem, int idPropriedade) {
    ComandoSQLite comando(conexao,
        "INSERT INTO registro (id_propriedade, data_hora, id_operador, id_pasto,"
        " total_automatico, total_confirmado, caminho_imagem) VALUES (?, ?, ?, ?, ?, ?, ?)");
    comando.vincular(1, idPropriedade);
    comando.vincular(2, formatar(dataHora));
    comando.vincular(3, idOperador);
    comando.vincular(4, idPasto);
    comando.vincular(5, totalAutomatico);
    comando.vincular(6, totalConfirmado);
    comando.vincular(7, caminhoImagem);
    comando.proximo();
    return Registro(static_cast<int>(conexao.ultimoIdInserido()), dataHora, idOperador, idPasto,
                    totalAutomatico, totalConfirmado, caminhoImagem);
}

std::vector<Registro> MapeadorRegistro::listar(int idPropriedade) const {
    std::vector<Registro> resultado;
    ComandoSQLite comando(conexao,
        "SELECT id, data_hora, id_operador, id_pasto, total_automatico, total_confirmado, caminho_imagem"
        " FROM registro WHERE id_propriedade = ? ORDER BY id");
    comando.vincular(1, idPropriedade);
    while (comando.proximo()) {
        resultado.push_back(Registro(comando.inteiro(0), interpretar(comando.texto(1)),
                                     comando.inteiro(2), comando.inteiro(3),
                                     comando.inteiro(4), comando.inteiro(5), comando.texto(6)));
    }
    return resultado;
}

bool MapeadorRegistro::remover(int idRegistro) {
    ComandoSQLite comando(conexao, "DELETE FROM registro WHERE id = ?");
    comando.vincular(1, idRegistro);
    comando.proximo();
    return conexao.linhasAlteradas() > 0;
}
