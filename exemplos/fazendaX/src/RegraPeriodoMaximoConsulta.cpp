/**
 * @file RegraPeriodoMaximoConsulta.cpp
 * @brief Implementação da classe RegraPeriodoMaximoConsulta.
 */
#include "fazendaX/RegraPeriodoMaximoConsulta.hpp"

namespace {

/**
 * @brief Número do dia no calendário gregoriano (dias desde 01/03/0000), para subtrair datas.
 * @param data Data a converter.
 * @return Número de dias da data.
 */
long numeroDoDia(const Data& data) {
    long ano = data.year();
    const long mes = data.month();
    if (mes <= 2) --ano;  // o ano "começa" em março, e fevereiro fica no fim
    const long era = (ano >= 0 ? ano : ano - 399) / 400;
    const long anoDaEra = ano - era * 400;
    const long diaDoAno = (153 * (mes + (mes > 2 ? -3 : 9)) + 2) / 5 + data.day() - 1;
    const long diaDaEra = anoDaEra * 365 + anoDaEra / 4 - anoDaEra / 100 + diaDoAno;
    return era * 146097 + diaDaEra;
}

} // namespace

bool RegraPeriodoMaximoConsulta::allows(const FiltroHistorico& filtro) const {
    return diasNoPeriodo(filtro.start(), filtro.end()) <= DIAS_MAXIMOS;
}

long RegraPeriodoMaximoConsulta::diasNoPeriodo(const Data& inicio, const Data& fim) {
    return numeroDoDia(fim) - numeroDoDia(inicio) + 1;
}
