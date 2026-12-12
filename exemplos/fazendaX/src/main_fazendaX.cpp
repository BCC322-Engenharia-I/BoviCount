/**
 * @file main_fazendaX.cpp
 * @brief Composição da aplicação exemplo "Fazenda X": o BoviCount com regras próprias.
 *
 * Liga nas mesmas bibliotecas do app (gui, logicaNegocio e dataAccess), sem
 * recompilá-las, e mostra a customização em tempo de compilação: além da
 * RegraTotalAteCapacidade, registra a cada login as regras da Fazenda X nos três
 * pontos de extensão dos serviços:
 *  - um grupo de regras de pasto, RegraComposta<DadosPasto> (padrão Composite), registrado
 *    com um único add() e formado por:
 *    - RegraCapacidadeMaximaPasto: pasto com no máximo 500 animais;
 *    - RegraNomeMinimoPasto: nome do pasto com ao menos 3 letras;
 *  - RegraContagemComAnimais (Regra<Contagem>): contagem com 0 animais é recusada;
 *  - RegraPeriodoMaximoConsulta (Regra<FiltroHistorico>): consulta de no máximo 90 dias.
 *
 * Aceita os mesmos argumentos (@c --console) e a mesma variável BOVICOUNT_DB do app.
 */
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <memory>
#include "app/MotorSimulado.hpp"
#include "fabrica/EntradaDataAccess.hpp"
#include "fabrica/EntradaLogicaNegocio.hpp"
#include "gui/EntradaGui.hpp"
#include "core/RegraComposta.hpp"
#include "fazendaX/RegraCapacidadeMaximaPasto.hpp"
#include "fazendaX/RegraContagemComAnimais.hpp"
#include "fazendaX/RegraNomeMinimoPasto.hpp"
#include "fazendaX/RegraPeriodoMaximoConsulta.hpp"
#include "historico/RegraTotalAteCapacidade.hpp"
#include "usuario/Sessao.hpp"
#include "usuario/Usuario.hpp"

namespace {

/**
 * @brief Ponteiro dono de uma fábrica criada por uma função de entrada.
 *
 * Ao sair de escopo, devolve a fábrica ao componente que a criou pela função
 * @c destruir dele (quem aloca, libera).
 */
template <typename T>
using FabricaDoComponente = std::unique_ptr<T, void (*)(T*)>;

/** @brief Arquivo SQLite usado quando a variável de ambiente BOVICOUNT_DB não está definida. */
const char* const BANCO_PADRAO = "bovicount.db";

/**
 * @brief Caminho do banco SQLite: o valor de BOVICOUNT_DB ou, se ela não existir ou
 *        estiver vazia, BANCO_PADRAO (relativo à pasta de onde o programa foi aberto).
 * @return Caminho do arquivo do banco.
 */
const char* caminhoDoBanco() {
    const char* valor = std::getenv("BOVICOUNT_DB");
    return (valor != nullptr && valor[0] != '\0') ? valor : BANCO_PADRAO;
}

/**
 * @brief Mostra em @c std::cerr como chamar o programa.
 * @param programa Nome com que o programa foi chamado (argv[0]).
 */
void mostrarUso(const char* programa) {
    std::cerr << "Uso: " << programa << " [--console]\n"
              << "Fazenda X: BoviCount com pasto de ate 500 animais e nome de ao menos 3 letras,\n"
              << "contagem com ao menos 1 animal\n"
              << "e consulta do historico de ate 90 dias.\n"
              << "  sem argumentos  abre as janelas Qt\n"
              << "  --console       usa o menu no terminal\n"
              << "O banco SQLite vem da variavel BOVICOUNT_DB (padrao: " << BANCO_PADRAO << ")." << std::endl;
}

} // namespace

/**
 * @brief Monta a Fazenda X e atende um usuário por vez até ele pedir para sair.
 *
 * Os objetos são declarados na ordem inversa da destruição: a GUI (e os
 * controladores de cada login) sai primeiro, depois os serviços, as regras, a fábrica
 * de serviços, os repositórios e, por último, a fábrica de repositórios, que pode
 * ser a dona da conexão com o banco.
 *
 * @param argc Número de argumentos.
 * @param argv Argumentos: nenhum abre a GUI Qt; @c --console abre a de console.
 * O banco SQLite é o arquivo indicado por BOVICOUNT_DB (padrão @c bovicount.db),
 * criado com o esquema na primeira execução.
 *
 * @return 0 ao encerrar pelo menu; 1 se algum componente (ou o banco) não puder ser criado;
 *         2 se os argumentos forem inválidos.
 */
int main(int argc, char* argv[]) {
    const char* familia = "qt";
    if (argc == 2 && std::strcmp(argv[1], "--console") == 0) {
        familia = "console";
    } else if (argc != 1) {
        mostrarUso(argv[0]);
        return 2;
    }

    MotorSimulado motor;  // deve viver mais que a fábrica de serviços e os controladores

    const char* banco = caminhoDoBanco();
    FabricaDoComponente<IFabricaRepositorios> repositorios(
        bovicount_dataaccess_criar_fabrica(banco), bovicount_dataaccess_destruir_fabrica);
    if (!repositorios) {
        std::cerr << "Erro: nao foi possivel abrir o banco de dados \"" << banco << "\"." << std::endl;
        return 1;
    }
    const std::unique_ptr<IRepositorioPastos> repoPastos = repositorios->criarRepositorioPastos();
    const std::unique_ptr<IRepositorioHistorico> repoHistorico = repositorios->criarRepositorioHistorico();

    FabricaDoComponente<IFabricaServicos> servicos(
        bovicount_logicanegocio_criar_fabrica(repoPastos.get(), repoHistorico.get(), &motor),
        bovicount_logicanegocio_destruir_fabrica);
    if (!servicos) {
        std::cerr << "Erro: nao foi possivel criar os servicos." << std::endl;
        return 1;
    }

    // regras: os serviços (e o composto) guardam só um ponteiro, então elas vivem mais que eles
    RegraTotalAteCapacidade regraTotal;             // salvamento (a mesma do app)
    RegraCapacidadeMaximaPasto regraCapacidade;     // cadastro e edição de pastos...
    RegraNomeMinimoPasto regraNome;                 // ...
    RegraComposta<DadosPasto> regrasPasto;          // ...agrupadas num composto (Composite)
    regrasPasto.add(regraCapacidade);
    regrasPasto.add(regraNome);
    RegraContagemComAnimais regraContagem;          // contagem por foto
    RegraPeriodoMaximoConsulta regraConsulta;       // consulta do histórico e erro

    FabricaDoComponente<IFabricaGui> gui(bovicount_gui_criar_fabrica(familia), bovicount_gui_destruir_fabrica);
    if (!gui) {
        std::cerr << "Erro: nao foi possivel criar a interface \"" << familia << "\"." << std::endl;
        return 1;
    }

    gui->viewMenu().mostrarBoasVindas();

    IControladorPrincipal::Saida saida = IControladorPrincipal::Saida::TrocarUsuario;
    while (saida == IControladorPrincipal::Saida::TrocarUsuario) {
        const Usuario usuario = gui->viewMenu().lerLogin();
        const Sessao sessao(usuario);

        // serviços e controladores são refeitos a cada login
        const std::unique_ptr<IServicoPastos> servicoPastos = servicos->criarServicoPastos(sessao);
        servicoPastos->add(regrasPasto);  // o grupo entra como uma regra só
        const std::unique_ptr<IServicoHistorico> servicoHistorico = servicos->criarServicoHistorico(sessao);
        servicoHistorico->add(regraTotal);
        servicoHistorico->add(regraConsulta);
        const std::unique_ptr<contagem_gado::IServicoContagem> servicoContagem =
            servicos->criarServicoContagem(sessao);
        servicoContagem->add(regraContagem);

        saida = gui->criarControladorPrincipal(usuario, *servicoPastos, *servicoHistorico,
                                               *servicoContagem, motor)->executar();
    }
    return 0;
}
