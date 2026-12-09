/**
 * @file main.cpp
 * @brief Composição do BoviCount: monta os componentes pelas fábricas e inicia a GUI.
 */
#include <iostream>
#include <memory>
#include "app/MotorSimulado.hpp"
#include "fabrica/EntradaDataAccess.hpp"
#include "fabrica/EntradaLogicaNegocio.hpp"
#include "gui/EntradaGui.hpp"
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

} // namespace

/**
 * @brief Monta o programa e atende um usuário por vez até ele pedir para sair.
 *
 * Os objetos são declarados na ordem inversa da destruição: a GUI (e os
 * controladores de cada login) sai primeiro, depois os serviços, a regra, a fábrica
 * de serviços, os repositórios e, por último, a fábrica de repositórios, que pode
 * ser a dona da conexão com o banco.
 *
 * @return 0 ao encerrar pelo menu; 1 se algum componente não puder ser criado.
 */
int main() {
    MotorSimulado motor;  // deve viver mais que a fábrica de serviços e os controladores

    FabricaDoComponente<IFabricaRepositorios> repositorios(
        bovicount_dataaccess_criar_fabrica(nullptr), bovicount_dataaccess_destruir_fabrica);  // em memória
    if (!repositorios) {
        std::cerr << "Erro: nao foi possivel criar os repositorios." << std::endl;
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

    RegraTotalAteCapacidade regraTotal;  // regra de salvamento: o serviço guarda só um ponteiro

    FabricaDoComponente<IFabricaGui> gui(bovicount_gui_criar_fabrica("console"), bovicount_gui_destruir_fabrica);
    if (!gui) {
        std::cerr << "Erro: nao foi possivel criar a interface \"console\"." << std::endl;
        return 1;
    }

    gui->viewMenu().mostrarBoasVindas();

    IControladorPrincipal::Saida saida = IControladorPrincipal::Saida::TrocarUsuario;
    while (saida == IControladorPrincipal::Saida::TrocarUsuario) {
        const Usuario usuario = gui->viewMenu().lerLogin();
        const Sessao sessao(usuario);

        // serviços e controladores são refeitos a cada login
        const std::unique_ptr<IServicoPastos> servicoPastos = servicos->criarServicoPastos(sessao);
        const std::unique_ptr<IServicoHistorico> servicoHistorico = servicos->criarServicoHistorico(sessao);
        servicoHistorico->add(regraTotal);
        const std::unique_ptr<contagem_gado::IServicoContagem> servicoContagem =
            servicos->criarServicoContagem(sessao);

        saida = gui->criarControladorPrincipal(usuario, *servicoPastos, *servicoHistorico,
                                               *servicoContagem, motor)->executar();
    }
    return 0;
}
