/**
 * @file test_funcional.cpp
 * @brief Testes funcionais (caixa-preta) do BoviCount.
 *
 * Cada teste executa o programa real (bin/app --console) alimentando o menu interativo
 * pela entrada padrao, como um usuario faria, e confere o que o sistema
 * mostra na tela. Os cenarios seguem o "Projeto da API (Sprint 2)":
 * secoes 3 (execucoes), 4.1 a 4.4 (casos de uso) e 1.1 (indicadores).
 *
 * Cada cenario usa um banco SQLite temporario novo, indicado ao programa pela
 * variavel de ambiente BOVICOUNT_DB: o estado (pastos e historico) comeca vazio
 * em todo cenario, e as execucoes de um mesmo cenario compartilham o banco.
 *
 * Os cenarios da aplicacao exemplo Fazenda X executam bin/fazendaX --console do mesmo
 * jeito, para mostrar as regras proprias da fazenda (ServicoPastos::add) recusando pela
 * interface um cadastro que o bin/app aceita, com as mesmas bibliotecas. As regras de pasto
 * da Fazenda X estao agrupadas numa RegraComposta (padrao Composite), registrada com um add().
 *
 * Os cenarios seguem o estilo BDD: o corpo de cada um e dividido nos blocos DADO (estado
 * inicial), QUANDO (o que o usuario faz) e ENTAO (o que o sistema deve mostrar), pelas macros
 * DADO(), QUANDO() e ENTAO(), que tambem imprimem os passos na saida. A especificacao legivel
 * esta em test/func/features/ (Gherkin em portugues, um .feature por requisito), com o nome da
 * funcao C++ de cada cenario; este arquivo e o executor.
 *
 * Pre-requisito: bin/app e bin/fazendaX compilados (`make compile`).
 * Compile com `make compile-test-funcional` e execute com `make run-test-funcional`.
 *
 * Nao alcancaveis pela interface (cobertos apenas nos testes unitarios):
 *  - Cenario 4 de 4.3 (queda de conexao durante o salvamento).
 */
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

// ---------- Verificacao ----------

/**
 * @brief Confere uma condição do teste; se falhar, mostra a linha, a saída do programa e
 *        encerra com erro.
 *
 * @param saida Texto que o programa mostrou, exibido junto da falha para ajudar a depurar.
 * @param cond  Condição que precisa ser verdadeira.
 */
#define EXIGE(saida, cond)                                                       \
    do {                                                                         \
        if (!(cond)) {                                                           \
            std::cerr << "FALHA: " << __FILE__ << ":" << __LINE__                \
                      << " -> " #cond << "\n----- saida do programa -----\n"     \
                      << (saida) << "\n-----------------------------\n";         \
            std::exit(1);                                                        \
        }                                                                        \
    } while (0)

/**
 * @brief Executa uma função de teste com um banco temporário novo: imprime o nome do
 *        cenário, os passos DADO/QUANDO/ENTAO que ele mostra e, no fim, o nome seguido de OK.
 *
 * Apaga o banco temporário antes e depois do cenário.
 *
 * @param teste Nome da função de teste, sem parênteses.
 */
#define RODAR(teste)                                                             \
    do {                                                                         \
        std::cout << "  Cenario: " #teste << std::endl;                          \
        prepararBancoNovo();                                                     \
        teste();                                                                 \
        apagarBanco();                                                           \
        std::cout << "  " #teste ": OK" << std::endl;                            \
    } while (0)

// ---------- Passos BDD (DADO / QUANDO / ENTAO) ----------

/**
 * @brief Mostra um passo do cenário na saída, recuado sob o nome do cenário.
 *
 * O texto de cada cenário está também em test/func/features/ (Gherkin, em português); este
 * arquivo é o executor.
 *
 * @param palavra Palavra-chave do passo (DADO, QUANDO ou ENTAO).
 * @param texto   Descrição do passo.
 */
static void passo(const char* palavra, const char* texto) {
    std::cout << "    " << palavra << " " << texto << std::endl;
}

/**
 * @brief Abre o bloco DADO do cenário (o estado inicial) e mostra o passo na saída.
 * @param texto Descrição do estado inicial.
 */
#define DADO(texto) passo("DADO", texto)

/**
 * @brief Abre o bloco QUANDO do cenário (o que o usuário faz) e mostra o passo na saída.
 * @param texto Descrição da ação.
 */
#define QUANDO(texto) passo("QUANDO", texto)

/**
 * @brief Abre o bloco ENTAO do cenário (o que o sistema deve mostrar) e mostra o passo na saída.
 * @param texto Descrição do resultado esperado.
 */
#define ENTAO(texto) passo("ENTAO", texto)

// ---------- Constantes da interface ----------

/** @brief Opção 1 da tela de login: papel Gestor. */
static const int GESTOR = 1;
/** @brief Opção 2 da tela de login: papel Funcionário. */
static const int FUNCIONARIO = 2;
/** @brief Opção 3 da tela de login: papel Administrador. */
static const int ADMINISTRADOR = 3;

/**
 * @brief Pergunta da busca por nome em Consultar pastos; a lista de pastos aparece logo depois
 *        dela.
 */
static const char* const PROMPT_BUSCA = "Buscar pelo nome (vazio = todos): ";
/**
 * @brief Última pergunta do filtro do histórico e do erro (id do funcionário); a resposta da
 *        consulta aparece logo depois dela.
 */
static const char* const PROMPT_FUNC = "Id do funcionario (0 = todos): ";
/** @brief Título do menu principal; marca onde termina a resposta de uma operação. */
static const char* const CABECALHO_MENU = "===== BOVICOUNT =====";

/**
 * @brief Período de datas digitado nos filtros do histórico e do erro (dia, mês e ano, inicial
 *        e final).
 */
struct Periodo {
    int di, mi, ai;  // dia, mes e ano iniciais
    int df, mf, af;  // dia, mes e ano finais
};
/**
 * @brief Período amplo (2000 a 2999) que inclui a data de hoje.
 *
 * O histórico carimba a data atual de cada contagem; por isso os testes usam um período amplo e
 * não dependem do dia em que rodam.
 */
static const Periodo TODO_PERIODO = {1, 1, 2000, 31, 12, 2999};
/**
 * @brief Período que não inclui a data de hoje (todo o ano de 2020), usado em consultas sem
 *        resultado.
 */
static const Periodo ANO_2020 = {1, 1, 2020, 31, 12, 2020};

// ---------- Arquivos de apoio ----------

/**
 * @brief Pasta temporária onde o teste cria as fotos, o roteiro de entrada e a saída do
 *        programa.
 *
 * @return Caminho da pasta temporária.
 */
static fs::path pasta() {
    return fs::temp_directory_path() / "bovicount_test_funcional";
}

/**
 * @brief Arquivo SQLite temporário usado pelo cenário em execução.
 *
 * @return Caminho do banco dentro da pasta temporária.
 */
static fs::path bancoTemporario() {
    return pasta() / "bovicount_test.db";
}

/**
 * @brief Apaga o banco temporário e os arquivos auxiliares que o SQLite possa ter deixado.
 */
static void apagarBanco() {
    std::error_code erro;
    const std::string banco = bancoTemporario().string();
    fs::remove(banco, erro);
    fs::remove(banco + "-journal", erro);
    fs::remove(banco + "-wal", erro);
    fs::remove(banco + "-shm", erro);
}

/**
 * @brief Começa um cenário com um banco vazio: apaga o banco temporário e define
 *        BOVICOUNT_DB neste processo, para o bin/app (processo filho) herdar a variável.
 */
static void prepararBancoNovo() {
    apagarBanco();
    const std::string banco = bancoTemporario().string();
#ifdef _WIN32
    _putenv_s("BOVICOUNT_DB", banco.c_str());
#else
    setenv("BOVICOUNT_DB", banco.c_str(), 1);
#endif
}

/**
 * @brief Monta o caminho completo de um arquivo dentro da pasta temporária.
 *
 * @param nome Nome do arquivo.
 * @return Caminho completo do arquivo.
 */
static std::string foto(const std::string& nome) {
    return (pasta() / nome).string();
}

/**
 * @brief Caminho da cópia PNG marcada que o sistema grava ao lado da foto original.
 * @param nomeFoto Nome da foto original dentro da pasta temporária.
 * @return Caminho esperado da cópia marcada (nome da foto + sufixo @c _marcada.png), com
 *         @c / como separador, como o sistema o grava em qualquer plataforma.
 */
static std::string fotoMarcada(const std::string& nomeFoto) {
    const fs::path original = pasta() / nomeFoto;
    return (original.parent_path() / (original.stem().string() + "_marcada.png")).generic_string();
}

/**
 * @brief Grava bytes crus em um arquivo.
 *
 * @param arquivo Caminho do arquivo a criar.
 * @param b       Bytes a gravar.
 */
static void escreverBytes(const std::string& arquivo, const std::vector<unsigned char>& b) {
    std::ofstream saida(arquivo, std::ios::binary);
    saida.write(reinterpret_cast<const char*>(b.data()), static_cast<std::streamsize>(b.size()));
}

/**
 * @brief Cria um arquivo só com cabeçalho JPEG válido (SOI + SOF0) nas dimensões dadas.
 *
 * Serve para testar o formato e o limite de 4K sem precisar de uma foto real.
 *
 * @param arquivo Caminho do arquivo a criar.
 * @param largura Largura em pixels.
 * @param altura  Altura em pixels.
 */
static void criarJPEG(const std::string& arquivo, std::uint16_t largura, std::uint16_t altura) {
    std::vector<unsigned char> b = {0xFF, 0xD8, 0xFF, 0xC0, 0x00, 17, 8};
    b.push_back(static_cast<unsigned char>(altura >> 8));
    b.push_back(static_cast<unsigned char>(altura));
    b.push_back(static_cast<unsigned char>(largura >> 8));
    b.push_back(static_cast<unsigned char>(largura));
    const unsigned char resto[] = {3, 1, 0x22, 0, 2, 0x11, 1, 3, 0x11, 1};
    b.insert(b.end(), resto, resto + sizeof(resto));
    escreverBytes(arquivo, b);
}

/**
 * @brief Cria um arquivo com o texto dado, para simular formato errado ou cabeçalho inválido.
 *
 * @param arquivo Caminho do arquivo a criar.
 * @param texto   Conteúdo do arquivo.
 */
static void criarTexto(const std::string& arquivo, const std::string& texto) {
    std::ofstream saida(arquivo, std::ios::binary);
    saida << texto;
}

// ---------- Analise da saida ----------

/**
 * @brief Diz se um texto contém um trecho.
 *
 * @param s      Texto onde procurar.
 * @param trecho Trecho procurado.
 * @return @c true se o trecho aparece.
 */
static bool contem(const std::string& s, const std::string& trecho) {
    return s.find(trecho) != std::string::npos;
}

/**
 * @brief Conta quantas vezes um trecho aparece em um texto, sem sobreposição.
 *
 * @param s      Texto onde procurar.
 * @param trecho Trecho procurado.
 * @return Número de ocorrências.
 */
static int ocorrencias(const std::string& s, const std::string& trecho) {
    int n = 0;
    for (std::size_t p = s.find(trecho); p != std::string::npos; p = s.find(trecho, p + trecho.size())) {
        ++n;
    }
    return n;
}

/**
 * @brief Lista as respostas de sucesso e de recusa do sistema, na ordem em que apareceram.
 *
 * Cada resposta OK vira @c true e cada resposta RECUSADO vira @c false.
 *
 * @param s Saída completa do programa.
 * @return Sequência de respostas.
 */
static std::vector<bool> resultados(const std::string& s) {
    std::vector<bool> r;
    std::size_t p = 0;
    while (true) {
        const std::size_t ok = s.find(">> OK:", p);
        const std::size_t no = s.find(">> RECUSADO:", p);
        if (ok == std::string::npos && no == std::string::npos) break;
        if (no == std::string::npos || (ok != std::string::npos && ok < no)) {
            r.push_back(true);
            p = ok + 1;
        } else {
            r.push_back(false);
            p = no + 1;
        }
    }
    return r;
}

/**
 * @brief Isola a resposta de uma consulta: devolve o texto mostrado depois da n-ésima vez que o
 *        sistema fez a pergunta, até o próximo menu.
 *
 * Falha o teste se a pergunta não aparecer na saída.
 *
 * @param s      Saída completa do programa.
 * @param prompt Texto da pergunta.
 * @param indice Qual ocorrência da pergunta usar (0 é a primeira); -1 usa a última.
 * @return Trecho entre a pergunta e o próximo menu.
 */
static std::string aposPrompt(const std::string& s, const std::string& prompt, int indice = -1) {
    std::vector<std::size_t> pos;
    for (std::size_t p = s.find(prompt); p != std::string::npos; p = s.find(prompt, p + prompt.size())) {
        pos.push_back(p);
    }
    EXIGE(s, !pos.empty());
    const std::size_t i = indice < 0 ? pos.size() - 1 : static_cast<std::size_t>(indice);
    EXIGE(s, i < pos.size());
    const std::size_t ini = pos[i] + prompt.size();
    const std::size_t fim = s.find(CABECALHO_MENU, ini);
    return s.substr(ini, fim == std::string::npos ? std::string::npos : fim - ini);
}

/**
 * @brief Lê da saída o tempo de análise informado depois de uma contagem.
 *
 * @param s Saída completa do programa.
 * @return Tempo de análise em segundos.
 */
static double tempoDeAnalise(const std::string& s) {
    const std::string chave = "Tempo de analise: ";
    const std::size_t p = s.find(chave);
    EXIGE(s, p != std::string::npos);
    return std::stod(s.substr(p + chave.size()));
}

// ---------- Roteiro: o que o "usuario" digita ----------

/**
 * @brief Monta e executa a sequência de respostas que o usuário digitaria no menu do programa.
 *
 * Cada método corresponde a uma opção do menu e devolve o próprio Roteiro, para encadear as
 * chamadas. O método executar() roda o bin/app --console (ou outro programa de bin/, como a
 * Fazenda X) com essa entrada e devolve tudo o que ele mostrou.
 */
class Roteiro {
private:
    /** @brief Respostas que serão enviadas ao programa, uma por linha. */
    std::vector<std::string> linhas;

public:
    /**
     * @brief Acrescenta uma resposta de texto.
     *
     * @param texto Texto digitado.
     * @return O próprio roteiro.
     */
    Roteiro& linha(const std::string& texto) { linhas.push_back(texto); return *this; }
    /**
     * @brief Acrescenta uma resposta numérica.
     *
     * @param numero Número digitado.
     * @return O próprio roteiro.
     */
    Roteiro& linha(int numero) { return linha(std::to_string(numero)); }

    /**
     * @brief Tela de login: papel, id do usuário e id da fazenda.
     *
     * @param papel   Opção do papel (GESTOR, FUNCIONARIO ou ADMINISTRADOR).
     * @param id      Id do usuário.
     * @param fazenda Id da fazenda.
     * @return O próprio roteiro.
     */
    Roteiro& login(int papel, int id, int fazenda) {
        return linha(papel).linha(id).linha(fazenda);
    }
    /**
     * @brief Menu 1: trocar de usuário.
     *
     * @param papel   Opção do novo papel.
     * @param id      Id do novo usuário.
     * @param fazenda Id da fazenda.
     * @return O próprio roteiro.
     */
    Roteiro& trocarUsuario(int papel, int id, int fazenda) {
        return linha(1).login(papel, id, fazenda);
    }
    /**
     * @brief Menu 2: cadastrar pasto.
     *
     * @param nome       Nome do pasto.
     * @param local      Localização do pasto.
     * @param capacidade Capacidade do pasto.
     * @return O próprio roteiro.
     */
    Roteiro& cadastrarPasto(const std::string& nome, const std::string& local, int capacidade) {
        return linha(2).linha(nome).linha(local).linha(capacidade);
    }
    /**
     * @brief Menu 3: consultar pastos.
     *
     * @param busca Trecho do nome a procurar; vazio mostra todos.
     * @return O próprio roteiro.
     */
    Roteiro& consultarPastos(const std::string& busca = "") {
        return linha(3).linha(busca);
    }
    /**
     * @brief Menu 4: editar pasto.
     *
     * @param id         Id do pasto a editar.
     * @param nome       Novo nome.
     * @param local      Nova localização.
     * @param capacidade Nova capacidade.
     * @return O próprio roteiro.
     */
    Roteiro& editarPasto(int id, const std::string& nome, const std::string& local, int capacidade) {
        return linha(4).linha(id).linha(nome).linha(local).linha(capacidade);
    }
    /**
     * @brief Menu 5: remover pasto.
     *
     * @param id Id do pasto a remover.
     * @return O próprio roteiro.
     */
    Roteiro& removerPasto(int id) {
        return linha(5).linha(id);
    }
    /**
     * @brief Menu 6: criar uma imagem de teste (PNG com cabeçalho válido).
     *
     * @param arquivo Caminho do arquivo a criar.
     * @param largura Largura em pixels.
     * @param altura  Altura em pixels.
     * @return O próprio roteiro.
     */
    Roteiro& criarImagem(const std::string& arquivo, int largura, int altura) {
        return linha(6).linha(arquivo).linha(largura).linha(altura);
    }
    /**
     * @brief Menu 7: contar o gado por foto; o motor simulado detecta o número de animais
     *        informado.
     *
     * @param caminho Caminho da foto.
     * @param animais Quantos animais o motor simulado deve detectar.
     * @return O próprio roteiro.
     */
    Roteiro& contar(const std::string& caminho, int animais) {
        return linha(7).linha(caminho).linha(animais);
    }
    /**
     * @brief Menu 8: salvar a última contagem.
     *
     * @param idPasto    Id do pasto contado.
     * @param confirmado Total confirmado pelo usuário.
     * @param confirma   @c true confirma o salvamento; @c false cancela.
     * @return O próprio roteiro.
     */
    Roteiro& salvar(int idPasto, int confirmado, bool confirma = true) {
        return linha(8).linha(idPasto).linha(confirmado).linha(confirma ? "s" : "n");
    }
    /**
     * @brief Menu 8 sem ter contado antes: o sistema avisa e não pergunta mais nada.
     *
     * @return O próprio roteiro.
     */
    Roteiro& salvarSemContagem() { return linha(8); }
    /**
     * @brief Conta uma foto nova (PNG 1920x1080) e salva a contagem.
     *
     * @param nomeFoto   Nome do arquivo da foto na pasta temporária.
     * @param animais    Quantos animais o motor simulado detecta.
     * @param idPasto    Id do pasto contado.
     * @param confirmado Total confirmado pelo usuário.
     * @return O próprio roteiro.
     */
    Roteiro& contagemSalva(const std::string& nomeFoto, int animais, int idPasto, int confirmado) {
        return criarImagem(foto(nomeFoto), 1920, 1080)
              .contar(foto(nomeFoto), animais)
              .salvar(idPasto, confirmado);
    }
    /**
     * @brief Menu 9: consultar o histórico.
     *
     * @param p          Período da consulta.
     * @param idPasto    Id do pasto; 0 mostra todos.
     * @param idOperador Id do funcionário; 0 mostra todos.
     * @return O próprio roteiro.
     */
    Roteiro& historico(const Periodo& p, int idPasto = 0, int idOperador = 0) {
        return linha(9).filtro(p, idPasto, idOperador);
    }
    /**
     * @brief Menu 10: erro da contagem.
     *
     * @param p          Período do cálculo.
     * @param idPasto    Id do pasto; 0 considera todos.
     * @param idOperador Id do funcionário; 0 considera todos.
     * @return O próprio roteiro.
     */
    Roteiro& erro(const Periodo& p, int idPasto = 0, int idOperador = 0) {
        return linha(10).filtro(p, idPasto, idOperador);
    }

    /**
     * @brief Executa o programa com o roteiro e devolve tudo o que ele mostrou.
     *
     * Sempre acrescenta a opção 0 no fim, para encerrar o programa. Falha o teste se o programa não
     * terminar normalmente: isso indica que o roteiro saiu de sincronia com o menu.
     *
     * @param nome Programa de bin/ a executar com @c --console: @c "app" (padrão) ou
     *             @c "fazendaX".
     * @return Saída completa do programa.
     */
    std::string executar(const std::string& nome = "app") {
        linhas.push_back("0");  // sempre encerra o programa no fim

        const fs::path entrada = pasta() / "entrada.txt";
        const fs::path saida = pasta() / "saida.txt";
        {
            std::ofstream out(entrada);
            for (std::size_t i = 0; i < linhas.size(); ++i) out << linhas[i] << "\n";
        }
        // o std::system do Windows usa o cmd.exe, que nao entende "./bin/<nome>"
#ifdef _WIN32
        const std::string programa = "bin\\" + nome + ".exe --console";
#else
        const std::string programa = "./bin/" + nome + " --console";
#endif
        const std::string comando =
            programa + " < \"" + entrada.string() + "\" > \"" + saida.string() + "\" 2>&1";
        const int codigo = std::system(comando.c_str());

        std::ifstream in(saida);
        std::stringstream ss;
        ss << in.rdbuf();
        const std::string texto = ss.str();

        // Se o programa nao chegou ao "Ate logo!", o roteiro saiu de sincronia com o menu.
        EXIGE(texto, codigo == 0);
        EXIGE(texto, contem(texto, "Ate logo!"));
        EXIGE(texto, !contem(texto, "Entrada encerrada."));
        return texto;
    }

private:
    /**
     * @brief Digita o filtro de período, pasto e funcionário usado pelo histórico e pelo erro.
     *
     * @param p          Período.
     * @param idPasto    Id do pasto; 0 para todos.
     * @param idOperador Id do funcionário; 0 para todos.
     * @return O próprio roteiro.
     */
    Roteiro& filtro(const Periodo& p, int idPasto, int idOperador) {
        return linha(p.di).linha(p.mi).linha(p.ai)
              .linha(p.df).linha(p.mf).linha(p.af)
              .linha(idPasto).linha(idOperador);
    }
};

/**
 * @brief Roteiro inicial: Gestor (id 1, fazenda 1) com o Pasto Fundo (id 1) já cadastrado.
 *
 * @return Roteiro pronto para receber as próximas ações.
 */
static Roteiro comPastoFundo() {
    Roteiro r;
    r.login(GESTOR, 1, 1).cadastrarPasto("Pasto Fundo", "Divisa Norte", 200);
    return r;
}

/** @brief Sequência esperada de respostas: @c true para OK e @c false para RECUSADO. */
typedef std::vector<bool> Resp;

// =====================================================================
// RF-00  Acesso ao sistema e navegacao (login, troca de usuario, menu)
// =====================================================================

/**
 * @brief Login e troca de usuário pelo menu.
 *
 * Opções de papel inválidas fazem o sistema perguntar de novo (quatro perguntas no total).
 * Depois confere o usuário mostrado ao logar como Funcionário e ao trocar para Gestor.
 */
static void teste_acesso_login_e_troca_de_usuario() {
    DADO("o sistema aberto na tela de login");
    Roteiro r;

    QUANDO("o usuario digita dois papeis invalidos, entra como Funcionario 5 e troca para Gestor 1");
    r.linha(7).linha(0)                 // opcoes de papel invalidas: o sistema pergunta de novo
     .linha(FUNCIONARIO).linha(5).linha(1)
     .trocarUsuario(GESTOR, 1, 1);
    const std::string s = r.executar();

    ENTAO("o papel e perguntado de novo e o usuario logado aparece nos dois logins");
    EXIGE(s, contem(s, "Logado como Funcionário (id 5, fazenda 1)"));
    EXIGE(s, contem(s, "Usuario: Funcionário (id 5, fazenda 1)"));
    EXIGE(s, contem(s, "Logado como Gestor (id 1, fazenda 1)"));
    EXIGE(s, ocorrencias(s, "Escolha o papel: ") == 4);
}

/**
 * @brief Opção inexistente no menu (99): o sistema avisa que a opção é inválida e continua
 *        funcionando.
 */
static void teste_acesso_opcao_invalida_do_menu() {
    DADO("o Gestor da fazenda 1 logado");
    Roteiro r;
    r.login(GESTOR, 1, 1);

    QUANDO("ele escolhe a opcao 99 no menu");
    r.linha(99);
    const std::string s = r.executar();

    ENTAO("o sistema avisa que a opcao e invalida e continua funcionando");
    EXIGE(s, contem(s, "Opcao invalida."));
}

// =====================================================================
// RF-01  Cadastrar pasto/lote  (4.1)
// =====================================================================

/**
 * @brief Cenário 1 de 4.1: o Gestor cadastra o Pasto Fundo.
 *
 * Confere que o cadastro é aceito e que o pasto aparece na consulta com id, nome, localização e
 * capacidade.
 */
static void teste_cadastrar_pasto_principal() {
    DADO("o Gestor da fazenda 1 que cadastra o Pasto Fundo (Divisa Norte, 200)");
    Roteiro r = comPastoFundo();

    QUANDO("ele consulta todos os pastos");
    r.consultarPastos();
    const std::string s = r.executar();

    ENTAO("o cadastro e aceito e o pasto aparece com id, nome, localizacao e capacidade");
    EXIGE(s, resultados(s) == Resp({true}));
    const std::string lista = aposPrompt(s, PROMPT_BUSCA);
    EXIGE(s, contem(lista, "[1] Pasto Fundo | Divisa Norte | capacidade 200"));
}

/**
 * @brief Cenário 2 de 4.1: cadastros inválidos são recusados.
 *
 * Cobre nome repetido, capacidade 0, capacidade negativa, texto não numérico (lido como 0),
 * nome só com espaços e localização vazia. Confere que só o primeiro pasto existe na consulta.
 */
static void teste_cadastrar_pasto_recusas() {
    DADO("o Gestor da fazenda 1 com o Pasto Fundo cadastrado");
    Roteiro r = comPastoFundo();

    QUANDO("ele tenta cadastrar nome repetido, capacidade 0, negativa ou nao numerica, nome so com espacos e localizacao vazia");
    r.cadastrarPasto("Pasto Fundo", "Outro Lugar", 100)  // nome repetido
     .cadastrarPasto("Pasto Zero", "Sede", 0)            // capacidade 0
     .cadastrarPasto("Pasto Neg", "Sede", -5)            // capacidade negativa
     .cadastrarPasto("Pasto Texto", "Sede", 0)           // texto nao numerico viraria 0
     .cadastrarPasto("   ", "Sede", 10)                  // nome so com espacos
     .cadastrarPasto("Pasto X", "", 10)                  // localizacao vazia
     .consultarPastos();
    const std::string s = r.executar();

    ENTAO("os seis cadastros sao recusados e so o Pasto Fundo existe");
    EXIGE(s, resultados(s) == Resp({true, false, false, false, false, false, false}));
    const std::string lista = aposPrompt(s, PROMPT_BUSCA);
    EXIGE(s, ocorrencias(lista, " | capacidade ") == 1);  // nada novo foi criado
}

/**
 * @brief O nome do pasto só precisa ser único dentro da fazenda.
 *
 * Um Gestor da fazenda 2 cadastra outro Pasto Fundo com sucesso, e a consulta dele mostra só o
 * pasto da própria fazenda.
 */
static void teste_cadastrar_pasto_nome_em_outra_fazenda() {
    DADO("o Pasto Fundo cadastrado na fazenda 1");
    Roteiro r = comPastoFundo();

    QUANDO("o Gestor da fazenda 2 cadastra outro Pasto Fundo e consulta os pastos");
    r.trocarUsuario(GESTOR, 9, 2)
     .cadastrarPasto("Pasto Fundo", "Sul", 100)
     .consultarPastos();
    const std::string s = r.executar();

    ENTAO("o cadastro e aceito e a consulta mostra so o pasto da fazenda 2");
    EXIGE(s, resultados(s) == Resp({true, true}));
    const std::string lista = aposPrompt(s, PROMPT_BUSCA);
    EXIGE(s, ocorrencias(lista, " | capacidade ") == 1);
    EXIGE(s, contem(lista, "Pasto Fundo | Sul | capacidade 100"));
    EXIGE(s, !contem(lista, "Divisa Norte"));
}

/**
 * @brief Cenário 5 de 4.1: o Funcionário não cadastra pasto, mas consulta normalmente.
 *
 * Confere a recusa do cadastro e que a consulta continua mostrando só o Pasto Fundo.
 */
static void teste_cadastrar_pasto_funcionario_recusado() {
    DADO("o Pasto Fundo cadastrado na fazenda 1");
    Roteiro r = comPastoFundo();

    QUANDO("o Funcionario 5 tenta cadastrar o Pasto Novo e consulta os pastos");
    r.trocarUsuario(FUNCIONARIO, 5, 1)
     .cadastrarPasto("Pasto Novo", "Sede", 100)
     .consultarPastos();
    const std::string s = r.executar();

    ENTAO("o cadastro e recusado e a consulta mostra so o Pasto Fundo");
    EXIGE(s, resultados(s) == Resp({true, false}));
    const std::string lista = aposPrompt(s, PROMPT_BUSCA);
    EXIGE(s, ocorrencias(lista, " | capacidade ") == 1);
    EXIGE(s, contem(lista, "Pasto Fundo"));
}

/** @brief O Administrador cadastra pastos como o Gestor. */
static void teste_cadastrar_pasto_administrador() {
    DADO("o Administrador 2 da fazenda 1 logado");
    Roteiro r;
    r.login(ADMINISTRADOR, 2, 1);

    QUANDO("ele cadastra o Pasto A e consulta os pastos");
    r.cadastrarPasto("Pasto A", "Sede", 50).consultarPastos();
    const std::string s = r.executar();

    ENTAO("o cadastro e aceito e o Pasto A aparece na consulta");
    EXIGE(s, resultados(s) == Resp({true}));
    EXIGE(s, contem(aposPrompt(s, PROMPT_BUSCA), "Pasto A | Sede | capacidade 50"));
}

// =====================================================================
// RF-02  Consultar pastos/lotes
// =====================================================================

/**
 * @brief Busca de pastos pelo nome.
 *
 * Confere a lista completa com o filtro vazio, o nome exato, a busca parcial sem diferenciar
 * maiúsculas e a mensagem de nenhum pasto encontrado quando nada combina.
 */
static void teste_consultar_pastos_busca_por_nome() {
    DADO("o Pasto Fundo e o Pasto Brejo cadastrados na fazenda 1");
    Roteiro r = comPastoFundo();
    r.cadastrarPasto("Pasto Brejo", "Rio Sul", 120);

    QUANDO("o Gestor busca por vazio, pelo nome exato, por 'brejo' e por um nome inexistente");
    r.consultarPastos("")              // 0: todos
     .consultarPastos("Pasto Fundo")   // 1: nome exato
     .consultarPastos("brejo")         // 2: parcial e sem diferenciar maiusculas
     .consultarPastos("Inexistente");  // 3: nada encontrado
    const std::string s = r.executar();

    ENTAO("vem a lista completa, o pasto exato, o parcial sem diferenciar maiusculas e o aviso de nenhum pasto");
    EXIGE(s, ocorrencias(aposPrompt(s, PROMPT_BUSCA, 0), " | capacidade ") == 2);

    const std::string exato = aposPrompt(s, PROMPT_BUSCA, 1);
    EXIGE(s, ocorrencias(exato, " | capacidade ") == 1);
    EXIGE(s, contem(exato, "Pasto Fundo"));

    const std::string parcial = aposPrompt(s, PROMPT_BUSCA, 2);
    EXIGE(s, ocorrencias(parcial, " | capacidade ") == 1);
    EXIGE(s, contem(parcial, "Pasto Brejo | Rio Sul | capacidade 120"));

    EXIGE(s, contem(aposPrompt(s, PROMPT_BUSCA, 3), "(nenhum pasto encontrado)"));
}

/**
 * @brief Cada usuário vê apenas os pastos da própria fazenda.
 *
 * O Gestor da fazenda 2 vê só o Pasto Alheio e o Funcionário da fazenda 1 vê só o Pasto Fundo.
 */
static void teste_consultar_pastos_so_da_propria_fazenda() {
    DADO("o Pasto Fundo na fazenda 1 e o Pasto Alheio cadastrado pelo Gestor da fazenda 2");
    Roteiro r = comPastoFundo();
    r.trocarUsuario(GESTOR, 9, 2)
     .cadastrarPasto("Pasto Alheio", "Longe", 80);

    QUANDO("o Gestor da fazenda 2 e depois o Funcionario da fazenda 1 consultam os pastos");
    r.consultarPastos()
     .trocarUsuario(FUNCIONARIO, 5, 1)
     .consultarPastos();
    const std::string s = r.executar();

    ENTAO("cada um ve so o pasto da propria fazenda");
    const std::string fazenda2 = aposPrompt(s, PROMPT_BUSCA, 0);
    EXIGE(s, ocorrencias(fazenda2, " | capacidade ") == 1);
    EXIGE(s, contem(fazenda2, "Pasto Alheio"));

    const std::string fazenda1 = aposPrompt(s, PROMPT_BUSCA, 1);
    EXIGE(s, ocorrencias(fazenda1, " | capacidade ") == 1);
    EXIGE(s, contem(fazenda1, "Pasto Fundo"));
    EXIGE(s, !contem(fazenda1, "Pasto Alheio"));
}

/** @brief Fazenda sem pastos: a consulta mostra a mensagem de nenhum pasto encontrado. */
static void teste_consultar_pastos_fazenda_sem_pastos() {
    DADO("a fazenda 1 sem pastos e o Funcionario 5 logado");
    Roteiro r;
    r.login(FUNCIONARIO, 5, 1);

    QUANDO("ele consulta os pastos");
    r.consultarPastos();
    const std::string s = r.executar();

    ENTAO("aparece a mensagem de nenhum pasto encontrado");
    EXIGE(s, contem(aposPrompt(s, PROMPT_BUSCA), "(nenhum pasto encontrado)"));
}

// =====================================================================
// RF-03  Editar pasto/lote
// =====================================================================

/**
 * @brief Cenário 3 de 4.1 e recusas de edição.
 *
 * A edição da capacidade é aceita (o próprio nome não conta como repetido). Confere as recusas
 * para capacidade 0, nome de outro pasto, nome vazio, localização vazia e pasto inexistente; o
 * pasto continua com a capacidade 250.
 */
static void teste_editar_pasto() {
    DADO("o Pasto Fundo (200) e o Pasto Brejo cadastrados na fazenda 1");
    Roteiro r = comPastoFundo();
    r.cadastrarPasto("Pasto Brejo", "Rio Sul", 120);

    QUANDO("o Gestor muda a capacidade do Pasto Fundo para 250 e tenta edicoes invalidas");
    r.editarPasto(1, "Pasto Fundo", "Divisa Norte", 250)  // ok (o proprio nome nao conta como repetido)
     .editarPasto(1, "Pasto Fundo", "Divisa Norte", 0)    // capacidade 0
     .editarPasto(1, "Pasto Brejo", "Divisa Norte", 250)  // nome de outro pasto
     .editarPasto(1, "", "Divisa Norte", 250)             // nome vazio
     .editarPasto(1, "Pasto Fundo", "", 250)              // localizacao vazia
     .editarPasto(999, "Qualquer", "Lugar", 10)           // pasto inexistente
     .consultarPastos("Pasto Fundo");
    const std::string s = r.executar();

    ENTAO("a capacidade 250 e aceita, as cinco edicoes invalidas sao recusadas e o pasto fica com 250");
    EXIGE(s, resultados(s) == Resp({true, true, true, false, false, false, false, false}));
    const std::string lista = aposPrompt(s, PROMPT_BUSCA);
    EXIGE(s, ocorrencias(lista, " | capacidade ") == 1);
    EXIGE(s, contem(lista, "Pasto Fundo | Divisa Norte | capacidade 250"));  // continua com 250
}

/**
 * @brief Edição do nome e da localização: o pasto 1 passa a ser Pasto Grande, em Divisa Sul, e
 *        o nome antigo some da consulta.
 */
static void teste_editar_pasto_nome_e_localizacao() {
    DADO("o Pasto Fundo cadastrado na fazenda 1");
    Roteiro r = comPastoFundo();

    QUANDO("o Gestor o edita para Pasto Grande, em Divisa Sul, com 300, e consulta os pastos");
    r.editarPasto(1, "Pasto Grande", "Divisa Sul", 300).consultarPastos();
    const std::string s = r.executar();

    ENTAO("o pasto 1 aparece com os dados novos e o nome antigo some");
    EXIGE(s, resultados(s) == Resp({true, true}));
    const std::string lista = aposPrompt(s, PROMPT_BUSCA);
    EXIGE(s, contem(lista, "[1] Pasto Grande | Divisa Sul | capacidade 300"));
    EXIGE(s, !contem(lista, "Pasto Fundo"));
}

/**
 * @brief A edição é recusada para o Gestor de outra fazenda e para o Funcionário (sem
 *        permissão).
 *
 * O pasto continua com os dados originais.
 */
static void teste_editar_pasto_de_outra_fazenda_e_funcionario() {
    DADO("o Pasto Fundo (200) cadastrado na fazenda 1");
    Roteiro r = comPastoFundo();

    QUANDO("o Gestor da fazenda 2 e o Funcionario da fazenda 1 tentam edita-lo");
    r.trocarUsuario(GESTOR, 9, 2).editarPasto(1, "Pasto Fundo", "Norte", 999)  // outra fazenda
     .trocarUsuario(FUNCIONARIO, 5, 1).editarPasto(1, "Pasto Fundo", "Divisa Norte", 300)  // sem permissao
     .consultarPastos();
    const std::string s = r.executar();

    ENTAO("as duas edicoes sao recusadas e o pasto continua com os dados originais");
    EXIGE(s, resultados(s) == Resp({true, false, false}));
    EXIGE(s, contem(aposPrompt(s, PROMPT_BUSCA), "Pasto Fundo | Divisa Norte | capacidade 200"));
}

// =====================================================================
// RF-04  Remover pasto/lote
// =====================================================================

/**
 * @brief Cenário 4 de 4.1: pasto com contagem salva não pode ser removido.
 *
 * Confere a recusa ao remover o Pasto Fundo (tem contagem), o sucesso ao remover o Pasto Brejo
 * (sem contagens) e a recusa ao remover de novo e ao remover um id inexistente.
 */
static void teste_remover_pasto() {
    DADO("o Pasto Fundo, com uma contagem salva, e o Pasto Brejo, sem contagens");
    Roteiro r = comPastoFundo();
    r.cadastrarPasto("Pasto Brejo", "Rio Sul", 120)
     .contagemSalva("remocao.png", 185, 1, 185);  // contagem salva no Pasto Fundo

    QUANDO("o Gestor tenta remover o Pasto Fundo, o Pasto Brejo duas vezes e um id inexistente");
    r.removerPasto(1)                            // recusa: tem contagem
     .removerPasto(2)                            // ok: sem contagens
     .removerPasto(2)                            // recusa: ja foi removido
     .removerPasto(999)                          // recusa: nao existe
     .consultarPastos();
    const std::string s = r.executar();

    ENTAO("so a primeira remocao do Pasto Brejo e aceita e o Pasto Fundo continua cadastrado");
    // cadastros, contar, salvar, e depois as quatro remocoes
    EXIGE(s, resultados(s) == Resp({true, true, true, true, false, true, false, false}));
    const std::string lista = aposPrompt(s, PROMPT_BUSCA);
    EXIGE(s, ocorrencias(lista, " | capacidade ") == 1);
    EXIGE(s, contem(lista, "Pasto Fundo"));
    EXIGE(s, !contem(lista, "Pasto Brejo"));
}

/**
 * @brief A remoção é recusada para o Funcionário e para o Gestor de outra fazenda; o pasto
 *        continua cadastrado.
 */
static void teste_remover_pasto_sem_permissao_ou_de_outra_fazenda() {
    DADO("o Pasto Fundo cadastrado na fazenda 1");
    Roteiro r = comPastoFundo();

    QUANDO("o Funcionario da fazenda 1 e o Gestor da fazenda 2 tentam remove-lo");
    r.trocarUsuario(FUNCIONARIO, 5, 1).removerPasto(1)
     .trocarUsuario(GESTOR, 9, 2).removerPasto(1)
     .trocarUsuario(GESTOR, 1, 1).consultarPastos();
    const std::string s = r.executar();

    ENTAO("as duas remocoes sao recusadas e o pasto continua cadastrado");
    EXIGE(s, resultados(s) == Resp({true, false, false}));
    EXIGE(s, contem(aposPrompt(s, PROMPT_BUSCA), "Pasto Fundo"));
}

/** @brief O Administrador remove pastos como o Gestor. */
static void teste_remover_pasto_administrador() {
    DADO("o Pasto Fundo cadastrado na fazenda 1");
    Roteiro r = comPastoFundo();

    QUANDO("o Administrador 2 o remove e consulta os pastos");
    r.trocarUsuario(ADMINISTRADOR, 2, 1).removerPasto(1).consultarPastos();
    const std::string s = r.executar();

    ENTAO("a remocao e aceita e a fazenda fica sem pastos");
    EXIGE(s, resultados(s) == Resp({true, true}));
    EXIGE(s, contem(aposPrompt(s, PROMPT_BUSCA), "(nenhum pasto encontrado)"));
}

// =====================================================================
// RF-05  Contar o gado por foto  (4.2)
// =====================================================================

/**
 * @brief Cenário 1 de 4.2 e indicador 2 de 1.1: o Funcionário envia a foto e o sistema marca
 *        185 animais.
 *
 * Confere o sucesso, o total mostrado, o aviso de que nada foi salvo ainda e o tempo de análise
 * de até 30 segundos.
 */
static void teste_contar_foto_principal() {
    DADO("o Funcionario 5 logado e uma foto PNG 1920x1080");
    Roteiro r;
    r.login(FUNCIONARIO, 5, 1)
     .criarImagem(foto("vistoria_20261006_pasto1.png"), 1920, 1080);

    QUANDO("ele envia a foto e o motor detecta 185 animais");
    r.contar(foto("vistoria_20261006_pasto1.png"), 185);
    const std::string s = r.executar();

    ENTAO("o sistema marca 185 animais, avisa que nada foi salvo e analisa em ate 30 segundos");
    EXIGE(s, resultados(s) == Resp({true}));
    EXIGE(s, contem(s, "Animais marcados: 185"));
    EXIGE(s, contem(s, "nada foi salvo ainda"));
    EXIGE(s, tempoDeAnalise(s) <= 30.0);
}

/**
 * @brief Formatos aceitos: jpg, jpeg e png, sem diferenciar maiúsculas.
 *
 * As cinco fotos (a.jpg, b.jpeg, c.JPG, d.png e e.PNG) são aceitas.
 */
static void teste_contar_formatos_aceitos() {
    DADO("fotos a.jpg, b.jpeg, c.JPG, d.png e e.PNG e o Funcionario 5 logado");
    criarJPEG(foto("a.jpg"), 100, 100);
    criarJPEG(foto("b.jpeg"), 100, 100);
    criarJPEG(foto("c.JPG"), 100, 100);

    Roteiro r;
    r.login(FUNCIONARIO, 5, 1)
     .criarImagem(foto("d.png"), 100, 100)
     .criarImagem(foto("e.PNG"), 100, 100);

    QUANDO("ele conta cada uma das cinco fotos");
    r.contar(foto("a.jpg"), 10)
     .contar(foto("b.jpeg"), 10)
     .contar(foto("c.JPG"), 10)
     .contar(foto("d.png"), 10)
     .contar(foto("e.PNG"), 10);
    const std::string s = r.executar();

    ENTAO("as cinco contagens sao aceitas");
    EXIGE(s, resultados(s) == Resp({true, true, true, true, true}));
}

/**
 * @brief Cenário 2 de 4.2: formato não aceito.
 *
 * Pdf, bmp, gif e arquivo sem extensão são recusados e nenhuma contagem é mostrada.
 */
static void teste_contar_formato_recusado() {
    DADO("arquivos pdf, bmp, gif e sem extensao e o Funcionario 5 logado");
    criarTexto(foto("relatorio.pdf"), "%PDF-1.4");
    criarTexto(foto("foto.bmp"), "BM");
    criarTexto(foto("foto.gif"), "GIF89a");
    criarTexto(foto("semextensao"), "x");

    Roteiro r;
    r.login(FUNCIONARIO, 5, 1);

    QUANDO("ele tenta contar cada um deles");
    r.contar(foto("relatorio.pdf"), 185)
     .contar(foto("foto.bmp"), 185)
     .contar(foto("foto.gif"), 185)
     .contar(foto("semextensao"), 185);
    const std::string s = r.executar();

    ENTAO("os quatro sao recusados e nenhuma contagem e mostrada");
    EXIGE(s, resultados(s) == Resp({false, false, false, false}));
    EXIGE(s, !contem(s, "Animais marcados"));
}

/**
 * @brief Arquivos que não são uma imagem válida são recusados.
 *
 * Cobre arquivo inexistente, caminho vazio, conteúdo que não é imagem, arquivo vazio e uma
 * pasta com nome terminado em png.
 */
static void teste_contar_arquivo_inexistente_ou_invalido() {
    DADO("um .png que nao e imagem, um .png vazio, uma pasta pasta.png e o Funcionario 5 logado");
    criarTexto(foto("falso.png"), "isto nao e uma imagem");
    criarTexto(foto("vazio.png"), "");
    fs::create_directories(pasta() / "pasta.png");  // uma pasta nao e uma imagem

    Roteiro r;
    r.login(FUNCIONARIO, 5, 1);

    QUANDO("ele tenta contar um arquivo inexistente, um caminho vazio e esses tres arquivos");
    r.contar(foto("nao_existe.png"), 185)
     .contar("", 185)
     .contar(foto("falso.png"), 185)
     .contar(foto("vazio.png"), 185)
     .contar(foto("pasta.png"), 185);
    const std::string s = r.executar();

    ENTAO("as cinco tentativas sao recusadas e nenhuma contagem e mostrada");
    EXIGE(s, resultados(s) == Resp({false, false, false, false, false}));
    EXIGE(s, !contem(s, "Animais marcados"));
}

/**
 * @brief Limite de 4K: aceita até 3840x2160 (inclusive 2160x3840, em retrato).
 *
 * Recusa largura 3841, altura 2161 e imagem 8K; só as duas primeiras contagens são aceitas.
 */
static void teste_contar_limite_4k() {
    DADO("fotos 3840x2160, 2160x3840, 3841x2160, 3840x2161 e 7680x4320 e o Funcionario 5 logado");
    Roteiro r;
    r.login(FUNCIONARIO, 5, 1)
     .criarImagem(foto("uhd.png"), 3840, 2160)
     .criarImagem(foto("retrato.png"), 2160, 3840)
     .criarImagem(foto("largura.png"), 3841, 2160)
     .criarImagem(foto("altura.png"), 3840, 2161)
     .criarImagem(foto("8k.png"), 7680, 4320);

    QUANDO("ele conta cada uma das cinco fotos");
    r.contar(foto("uhd.png"), 10)
     .contar(foto("retrato.png"), 10)
     .contar(foto("largura.png"), 10)
     .contar(foto("altura.png"), 10)
     .contar(foto("8k.png"), 10);
    const std::string s = r.executar();

    ENTAO("so as duas fotos dentro do limite de 4K sao contadas");
    EXIGE(s, resultados(s) == Resp({true, true, false, false, false}));
    EXIGE(s, ocorrencias(s, "Animais marcados: 10") == 2);
}

/** @brief Cenário 3 de 4.2: pasto sem animais mostra total 0, um resultado válido. */
static void teste_contar_foto_sem_animais() {
    DADO("o Funcionario 5 logado e uma foto de um pasto vazio");
    Roteiro r;
    r.login(FUNCIONARIO, 5, 1)
     .criarImagem(foto("vazio_pasto.png"), 640, 480);

    QUANDO("ele conta a foto e o motor nao detecta nenhum animal");
    r.contar(foto("vazio_pasto.png"), 0);
    const std::string s = r.executar();

    ENTAO("a contagem e aceita com total 0");
    EXIGE(s, resultados(s) == Resp({true}));
    EXIGE(s, contem(s, "Animais marcados: 0"));
}

/** @brief Funcionário, Gestor e Administrador podem contar o gado (40, 41 e 42 animais). */
static void teste_contar_todos_os_perfis() {
    DADO("o Funcionario 5 logado e uma foto 800x600");
    Roteiro r;
    r.login(FUNCIONARIO, 5, 1).criarImagem(foto("perfis.png"), 800, 600);

    QUANDO("o Funcionario, o Gestor e o Administrador contam a foto (40, 41 e 42 animais)");
    r.contar(foto("perfis.png"), 40)
     .trocarUsuario(GESTOR, 1, 1).contar(foto("perfis.png"), 41)
     .trocarUsuario(ADMINISTRADOR, 2, 1).contar(foto("perfis.png"), 42);
    const std::string s = r.executar();

    ENTAO("as tres contagens sao aceitas com os totais de cada um");
    EXIGE(s, resultados(s) == Resp({true, true, true}));
    EXIGE(s, contem(s, "Animais marcados: 40"));
    EXIGE(s, contem(s, "Animais marcados: 41"));
    EXIGE(s, contem(s, "Animais marcados: 42"));
}

/**
 * @brief Uma contagem recusada não altera a última contagem válida.
 *
 * Conta 185 animais, tenta contar um pdf (recusado) e confere que o registro salvo depois
 * continua com 185 calculados.
 */
static void teste_contar_recusa_preserva_contagem_anterior() {
    DADO("o Pasto Fundo cadastrado, uma foto valida e um pdf");
    criarTexto(foto("relatorio2.pdf"), "%PDF-1.4");

    Roteiro r = comPastoFundo();
    r.criarImagem(foto("boa.png"), 800, 600);

    QUANDO("o Gestor conta a foto (185), tenta contar o pdf e salva a contagem");
    r.contar(foto("boa.png"), 185)
     .contar(foto("relatorio2.pdf"), 50)  // recusada
     .salvar(1, 185);
    const std::string s = r.executar();

    ENTAO("o pdf e recusado e o registro salvo continua com 185 calculados");
    EXIGE(s, resultados(s) == Resp({true, true, false, true}));
    EXIGE(s, contem(s, "Registro 1 salvo: calculado 185, confirmado 185"));
}

// =====================================================================
// RF-06  Salvar a contagem  (4.3)
// =====================================================================

/**
 * @brief Cenário 1 de 4.3: o Funcionário João salva 185 contados e 185 confirmados.
 *
 * Confere o registro salvo e que o histórico do Gestor mostra operador, pasto, totais e foto.
 */
static void teste_salvar_contagem_principal() {
    DADO("o Pasto Fundo cadastrado na fazenda 1");
    Roteiro r = comPastoFundo();

    QUANDO("o Funcionario 5 conta 185 animais, salva com 185 confirmados e o Gestor consulta o historico");
    r.trocarUsuario(FUNCIONARIO, 5, 1)
     .contagemSalva("vistoria_20261006_pasto1.png", 185, 1, 185)
     .trocarUsuario(GESTOR, 1, 1)
     .historico(TODO_PERIODO);
    const std::string s = r.executar();

    ENTAO("o registro 1 e salvo, a foto marcada existe e o historico mostra operador, pasto, totais e foto");
    EXIGE(s, resultados(s) == Resp({true, true, true}));
    EXIGE(s, contem(s, "Cancelado") == false);
    EXIGE(s, contem(s, "Registro 1 salvo: calculado 185, confirmado 185"));
    EXIGE(s, fs::exists(fotoMarcada("vistoria_20261006_pasto1.png")));

    // quem contou, pasto, totais e foto marcada aparecem no historico
    const std::string hist = aposPrompt(s, PROMPT_FUNC);
    EXIGE(s, contem(hist, "| operador 5 | pasto 1 | calculado 185 | confirmado 185 | "
                          + fotoMarcada("vistoria_20261006_pasto1.png")));
}

/**
 * @brief Cenário 2 de 4.3: o usuário corrige o total.
 *
 * O sistema contou 180, o usuário confirma 200 e o registro guarda os dois valores.
 */
static void teste_salvar_contagem_com_correcao() {
    DADO("o Pasto Fundo cadastrado na fazenda 1");
    Roteiro r = comPastoFundo();

    QUANDO("o Gestor conta 180 animais e salva corrigindo para 200");
    r.contagemSalva("correcao.png", 180, 1, 200);
    const std::string s = r.executar();

    ENTAO("o registro guarda os dois valores: 180 calculados e 200 confirmados");
    EXIGE(s, resultados(s) == Resp({true, true, true}));
    EXIGE(s, contem(s, "Registro 1 salvo: calculado 180, confirmado 200"));
}

/**
 * @brief Cenário 3 de 4.3 e demais recusas: nada é salvo.
 *
 * Cobre pasto inexistente, pasto de outra fazenda e total confirmado negativo. Confere que o
 * histórico continua vazio e que as recusas não impedem a remoção do pasto.
 */
static void teste_salvar_contagem_recusas() {
    DADO("o Pasto Fundo na fazenda 1, o Pasto Alheio na fazenda 2 e uma contagem de 185 do Funcionario 5");
    Roteiro r = comPastoFundo();
    r.trocarUsuario(GESTOR, 9, 2).cadastrarPasto("Pasto Alheio", "Longe", 80)   // pasto 2, da fazenda 2
     .trocarUsuario(FUNCIONARIO, 5, 1)
     .criarImagem(foto("recusas.png"), 800, 600)
     .contar(foto("recusas.png"), 185);

    QUANDO("ele tenta salvar num pasto inexistente, num pasto de outra fazenda e com total negativo");
    r.salvar(999, 185)   // pasto inexistente
     .salvar(2, 185)     // pasto de outra fazenda
     .salvar(1, -1)      // total negativo
     .trocarUsuario(GESTOR, 1, 1)
     .historico(TODO_PERIODO)
     .removerPasto(1);   // recusas nao bloqueiam a remocao do pasto
    const std::string s = r.executar();

    ENTAO("os tres salvamentos sao recusados, o historico fica vazio e o pasto ainda pode ser removido");
    EXIGE(s, resultados(s) == Resp({true, true, true, false, false, false, true}));
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC), "(nenhuma contagem encontrada ou sem permissao)"));
}

/**
 * @brief DADO o Pasto Fundo (capacidade 200) e uma contagem de 180 animais, QUANDO o Funcionário
 *        confirma 201 (acima da capacidade), ENTÃO o salvamento é recusado e nada fica salvo.
 *
 * A regra de salvamento é registrada pelo main. A recusa não grava registro (o histórico do
 * Gestor continua vazio) e não impede a remoção do pasto, que não ficou com contagem. Depois
 * disso, o total igual à capacidade (200) é aceito e vira o registro 1, pois a recusa não gastou
 * número de registro.
 */
static void teste_salvar_contagem_acima_da_capacidade() {
    DADO("o Pasto Fundo (capacidade 200) e uma contagem de 180 animais do Funcionario 5");
    Roteiro r = comPastoFundo();
    r.trocarUsuario(FUNCIONARIO, 5, 1)
     .criarImagem(foto("acima.png"), 800, 600)
     .contar(foto("acima.png"), 180);

    QUANDO("ele confirma 201 animais (acima da capacidade)");
    r.salvar(1, 201)      // acima da capacidade (200)
     .trocarUsuario(GESTOR, 1, 1)
     .historico(TODO_PERIODO)
     .removerPasto(1);    // a recusa nao marcou o pasto com contagem
    const std::string s = r.executar();

    ENTAO("o salvamento e recusado, o historico fica vazio e o pasto pode ser removido");
    EXIGE(s, resultados(s) == Resp({true, true, false, true}));
    EXIGE(s, contem(s, "Registro 1 salvo") == false);
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC), "(nenhuma contagem encontrada ou sem permissao)"));
}

/**
 * @brief DADO o Pasto Fundo (capacidade 200), QUANDO o Funcionário confirma 200 depois de ter
 *        sido recusado com 201 na mesma contagem, ENTÃO o total igual à capacidade é aceito.
 *
 * O histórico do Gestor mostra um único registro, com 180 calculados e 200 confirmados.
 */
static void teste_salvar_contagem_igual_a_capacidade() {
    DADO("o Pasto Fundo (capacidade 200) e uma contagem de 180 animais do Funcionario 5");
    Roteiro r = comPastoFundo();
    r.trocarUsuario(FUNCIONARIO, 5, 1)
     .criarImagem(foto("limite.png"), 800, 600)
     .contar(foto("limite.png"), 180);

    QUANDO("ele confirma 201 (recusado) e depois 200, e o Gestor consulta o historico");
    r.salvar(1, 201)      // recusado: acima da capacidade
     .salvar(1, 200)      // aceito: igual a capacidade
     .trocarUsuario(GESTOR, 1, 1)
     .historico(TODO_PERIODO);
    const std::string s = r.executar();

    ENTAO("o total igual a capacidade e aceito e o historico mostra um unico registro 180/200");
    EXIGE(s, resultados(s) == Resp({true, true, false, true}));
    EXIGE(s, contem(s, "Registro 1 salvo: calculado 180, confirmado 200"));
    const std::string hist = aposPrompt(s, PROMPT_FUNC);
    EXIGE(s, ocorrencias(hist, "| operador ") == 1);
    EXIGE(s, contem(hist, "| pasto 1 | calculado 180 | confirmado 200 |"));
}

/**
 * @brief Salvamento cancelado pelo usuário na confirmação: nada é salvo e o histórico fica
 *        vazio.
 */
static void teste_salvar_contagem_cancelada() {
    DADO("o Pasto Fundo cadastrado e uma contagem de 185 animais");
    Roteiro r = comPastoFundo();
    r.criarImagem(foto("cancelar.png"), 800, 600)
     .contar(foto("cancelar.png"), 185);

    QUANDO("o Gestor responde nao na confirmacao do salvamento e consulta o historico");
    r.salvar(1, 185, false)
     .historico(TODO_PERIODO);
    const std::string s = r.executar();

    ENTAO("o sistema avisa que nada foi salvo e o historico fica vazio");
    EXIGE(s, resultados(s) == Resp({true, true}));  // so o cadastro e a contagem
    EXIGE(s, contem(s, "Cancelado. Nada foi salvo."));
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC), "(nenhuma contagem encontrada ou sem permissao)"));
}

/**
 * @brief Salvar sem ter contado antes: o sistema avisa que não há contagem para salvar e não
 *        pergunta mais nada.
 */
static void teste_salvar_sem_ter_contado() {
    DADO("o Pasto Fundo cadastrado e nenhuma contagem feita");
    Roteiro r = comPastoFundo();

    QUANDO("o Gestor escolhe salvar a contagem");
    r.salvarSemContagem();
    const std::string s = r.executar();

    ENTAO("o sistema avisa que nao ha contagem para salvar e nao pergunta mais nada");
    EXIGE(s, contem(s, "Nenhuma contagem para salvar. Conte uma foto primeiro."));
    EXIGE(s, resultados(s) == Resp({true}));
}

/** @brief Foto sem animais: o total 0 é válido e pode ser salvo (calculado 0 e confirmado 0). */
static void teste_salvar_contagem_zero() {
    DADO("o Pasto Fundo cadastrado na fazenda 1");
    Roteiro r = comPastoFundo();

    QUANDO("o Gestor conta uma foto sem animais e salva com 0 confirmados");
    r.contagemSalva("zero.png", 0, 1, 0);
    const std::string s = r.executar();

    ENTAO("o registro e salvo com calculado 0 e confirmado 0");
    EXIGE(s, resultados(s) == Resp({true, true, true}));
    EXIGE(s, contem(s, "Registro 1 salvo: calculado 0, confirmado 0"));
}

/**
 * @brief Gestor e Administrador também salvam contagens.
 *
 * O operador registrado no histórico é quem está logado (ids 1 e 2).
 */
static void teste_salvar_gestor_e_administrador() {
    DADO("o Pasto Fundo cadastrado na fazenda 1");
    Roteiro r = comPastoFundo();

    QUANDO("o Gestor 1 salva 10/10, o Administrador 2 salva 20/20 e consulta o historico");
    r.contagemSalva("g.png", 10, 1, 10)
     .trocarUsuario(ADMINISTRADOR, 2, 1)
     .contagemSalva("a.png", 20, 1, 20)
     .historico(TODO_PERIODO);
    const std::string s = r.executar();

    ENTAO("os dois registros aparecem, cada um com o operador que estava logado");
    EXIGE(s, resultados(s) == Resp({true, true, true, true, true}));
    const std::string hist = aposPrompt(s, PROMPT_FUNC);
    EXIGE(s, contem(hist, "| operador 1 | pasto 1 | calculado 10 | confirmado 10 |"));
    EXIGE(s, contem(hist, "| operador 2 | pasto 1 | calculado 20 | confirmado 20 |"));
}

// =====================================================================
// RF-07  Consultar o historico e o erro da contagem  (4.4)
// =====================================================================

/**
 * @brief Cenário 1 de 4.4: as contagens 185/185 e 180/200 resultam em erro médio de 5%.
 *
 * O Gestor vê os dois registros do Funcionário 5 no histórico e o erro mostrado é 5%.
 */
static void teste_historico_e_erro_principal() {
    DADO("o Pasto Fundo com as contagens 185/185 e 180/200 salvas pelo Funcionario 5");
    Roteiro r = comPastoFundo();
    r.trocarUsuario(FUNCIONARIO, 5, 1)
     .contagemSalva("a.png", 185, 1, 185)
     .contagemSalva("b.png", 180, 1, 200);

    QUANDO("o Gestor consulta o historico e o erro da contagem");
    r.trocarUsuario(GESTOR, 1, 1)
     .historico(TODO_PERIODO)
     .erro(TODO_PERIODO);
    const std::string s = r.executar();

    ENTAO("o historico mostra os dois registros e o erro medio e 5%");
    const std::string hist = aposPrompt(s, PROMPT_FUNC, 0);
    EXIGE(s, ocorrencias(hist, "| operador 5 |") == 2);
    EXIGE(s, contem(hist, "calculado 185 | confirmado 185"));
    EXIGE(s, contem(hist, "calculado 180 | confirmado 200"));

    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC, 1), ">> Erro medio da contagem: 5%"));
}

/**
 * @brief Cenário 2 de 4.4: o Funcionário não vê nenhuma informação.
 *
 * O histórico vem vazio e o erro não é calculado.
 */
static void teste_historico_funcionario_nao_consulta() {
    DADO("o Pasto Fundo com uma contagem salva pelo Funcionario 5");
    Roteiro r = comPastoFundo();
    r.trocarUsuario(FUNCIONARIO, 5, 1)
     .contagemSalva("a.png", 185, 1, 185);

    QUANDO("o proprio Funcionario consulta o historico e o erro");
    r.historico(TODO_PERIODO)
     .erro(TODO_PERIODO);
    const std::string s = r.executar();

    ENTAO("o historico vem vazio e o erro nao e calculado");
    const std::string hist = aposPrompt(s, PROMPT_FUNC, 0);
    EXIGE(s, contem(hist, "(nenhuma contagem encontrada ou sem permissao)"));
    EXIGE(s, ocorrencias(hist, "| operador") == 0);
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC, 1), ">> Nao foi possivel calcular"));
}

/**
 * @brief Cenário 3 de 4.4: sem contagens no período (ano de 2020), a lista vem vazia e o erro
 *        não é calculado.
 */
static void teste_historico_periodo_sem_contagens() {
    DADO("o Pasto Fundo com uma contagem salva hoje");
    Roteiro r = comPastoFundo();
    r.contagemSalva("a.png", 185, 1, 185);

    QUANDO("o Gestor consulta o historico e o erro do ano de 2020");
    r.historico(ANO_2020)
     .erro(ANO_2020);
    const std::string s = r.executar();

    ENTAO("a lista vem vazia e o erro nao e calculado");
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC, 0), "(nenhuma contagem encontrada ou sem permissao)"));
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC, 1), ">> Nao foi possivel calcular"));
}

/** @brief Fazenda sem nenhuma contagem salva: histórico vazio e erro não calculado. */
static void teste_historico_sem_nenhuma_contagem() {
    DADO("a fazenda 1 sem nenhuma contagem salva e o Gestor 1 logado");
    Roteiro r;
    r.login(GESTOR, 1, 1);

    QUANDO("ele consulta o historico e o erro");
    r.historico(TODO_PERIODO).erro(TODO_PERIODO);
    const std::string s = r.executar();

    ENTAO("o historico vem vazio e o erro nao e calculado");
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC, 0), "(nenhuma contagem encontrada ou sem permissao)"));
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC, 1), ">> Nao foi possivel calcular"));
}

/**
 * @brief O Administrador consulta o histórico e o erro como o Gestor (dois registros e erro de
 *        5%).
 */
static void teste_historico_administrador() {
    DADO("o Pasto Fundo com as contagens 185/185 e 180/200 salvas pelo Gestor 1");
    Roteiro r = comPastoFundo();
    r.contagemSalva("a.png", 185, 1, 185)
     .contagemSalva("b.png", 180, 1, 200);

    QUANDO("o Administrador 2 consulta o historico e o erro");
    r.trocarUsuario(ADMINISTRADOR, 2, 1)
     .historico(TODO_PERIODO)
     .erro(TODO_PERIODO);
    const std::string s = r.executar();

    ENTAO("ele ve os dois registros e o erro medio de 5%");
    EXIGE(s, ocorrencias(aposPrompt(s, PROMPT_FUNC, 0), "| operador 1 |") == 2);
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC, 1), ">> Erro medio da contagem: 5%"));
}

/**
 * @brief Cada fazenda vê só o que é seu.
 *
 * O Gestor da fazenda 2 não enxerga a contagem da fazenda 1 e o erro não é calculado.
 */
static void teste_historico_isolado_por_fazenda() {
    DADO("uma contagem salva na fazenda 1 pelo Funcionario 5");
    Roteiro r = comPastoFundo();
    r.trocarUsuario(FUNCIONARIO, 5, 1)
     .contagemSalva("a.png", 185, 1, 185);

    QUANDO("o Gestor da fazenda 2 consulta o historico e o erro");
    r.trocarUsuario(GESTOR, 9, 2)
     .historico(TODO_PERIODO)
     .erro(TODO_PERIODO);
    const std::string s = r.executar();

    ENTAO("ele nao enxerga a contagem da fazenda 1 e o erro nao e calculado");
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC, 0), "(nenhuma contagem encontrada ou sem permissao)"));
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC, 1), ">> Nao foi possivel calcular"));
}

/**
 * @brief Filtros do histórico por pasto e por funcionário.
 *
 * Com duas contagens (operador 5 no pasto 1 e operador 1 no pasto 2), confere: sem filtro, só o
 * pasto 2, só o funcionário 5, pasto 1 com funcionário 5 e a combinação sem resultado (pasto 2
 * com funcionário 5).
 */
static void teste_historico_filtros_por_pasto_e_funcionario() {
    DADO("uma contagem do operador 5 no pasto 1 e uma do operador 1 no pasto 2");
    Roteiro r = comPastoFundo();
    r.cadastrarPasto("Pasto Brejo", "Rio Sul", 120)           // pasto 2
     .trocarUsuario(FUNCIONARIO, 5, 1)
     .contagemSalva("f.png", 185, 1, 185)                     // operador 5, pasto 1
     .trocarUsuario(GESTOR, 1, 1)
     .contagemSalva("g.png", 90, 2, 90);                      // operador 1, pasto 2

    QUANDO("o Gestor consulta sem filtro, so o pasto 2, so o funcionario 5, os dois juntos e pasto 2 com funcionario 5");
    r.historico(TODO_PERIODO)        // 0: todos
     .historico(TODO_PERIODO, 2, 0)  // 1: so o pasto 2
     .historico(TODO_PERIODO, 0, 5)  // 2: so o funcionario 5
     .historico(TODO_PERIODO, 1, 5)  // 3: pasto 1 e funcionario 5
     .historico(TODO_PERIODO, 2, 5); // 4: nenhum
    const std::string s = r.executar();

    ENTAO("cada filtro mostra so os registros que combinam, e a ultima consulta vem vazia");
    EXIGE(s, ocorrencias(aposPrompt(s, PROMPT_FUNC, 0), "| operador") == 2);

    const std::string doPasto2 = aposPrompt(s, PROMPT_FUNC, 1);
    EXIGE(s, ocorrencias(doPasto2, "| operador") == 1);
    EXIGE(s, contem(doPasto2, "| operador 1 | pasto 2 |"));

    const std::string doFunc5 = aposPrompt(s, PROMPT_FUNC, 2);
    EXIGE(s, ocorrencias(doFunc5, "| operador") == 1);
    EXIGE(s, contem(doFunc5, "| operador 5 | pasto 1 |"));

    EXIGE(s, ocorrencias(aposPrompt(s, PROMPT_FUNC, 3), "| operador") == 1);
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC, 4), "(nenhuma contagem encontrada ou sem permissao)"));
}

/**
 * @brief O erro conta a diferença nos dois sentidos: 220/200 e 180/200 dão 10% cada, então a
 *        média é 10%.
 */
static void teste_erro_diferenca_absoluta() {
    DADO("as contagens 220/200 e 180/200 salvas no Pasto Fundo");
    Roteiro r = comPastoFundo();
    r.contagemSalva("a.png", 220, 1, 200)
     .contagemSalva("b.png", 180, 1, 200);

    QUANDO("o Gestor consulta o erro da contagem");
    r.erro(TODO_PERIODO);
    const std::string s = r.executar();

    ENTAO("o erro medio e 10%, contando a diferenca nos dois sentidos");
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC), ">> Erro medio da contagem: 10%"));
}

/**
 * @brief Contagens com total confirmado 0 ficam fora do cálculo do erro, mas continuam
 *        aparecendo no histórico.
 *
 * Não dá para dividir por zero; o erro médio considera só a contagem 180/200 (10%).
 */
static void teste_erro_ignora_confirmado_zero() {
    DADO("as contagens 3/0 e 180/200 salvas no Pasto Fundo");
    Roteiro r = comPastoFundo();
    r.contagemSalva("a.png", 3, 1, 0)
     .contagemSalva("b.png", 180, 1, 200);

    QUANDO("o Gestor consulta o historico e o erro");
    r.historico(TODO_PERIODO)
     .erro(TODO_PERIODO);
    const std::string s = r.executar();

    ENTAO("as duas aparecem no historico e o erro considera so a 180/200 (10%)");
    EXIGE(s, ocorrencias(aposPrompt(s, PROMPT_FUNC, 0), "| operador") == 2);
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC, 1), ">> Erro medio da contagem: 10%"));
}

/** @brief Se todas as contagens têm total confirmado 0, o erro não pode ser calculado. */
static void teste_erro_so_com_confirmado_zero() {
    DADO("so a contagem 0/0 salva no Pasto Fundo");
    Roteiro r = comPastoFundo();
    r.contagemSalva("a.png", 0, 1, 0);

    QUANDO("o Gestor consulta o erro");
    r.erro(TODO_PERIODO);
    const std::string s = r.executar();

    ENTAO("o erro nao pode ser calculado");
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC), ">> Nao foi possivel calcular"));
}

// =====================================================================
// Fluxo completo (3.3) e indicadores (1.1)
// =====================================================================

/**
 * @brief Fluxo completo da seção 3.3 do projeto da API.
 *
 * O Gestor cadastra o pasto, o Funcionário escolhe o pasto, conta uma foto 4K e salva, e o
 * Gestor consulta o histórico e mede o erro (0%). No fim, a remoção do pasto é recusada porque
 * ele tem contagem.
 */
static void teste_fluxo_completo() {
    DADO("um banco novo e o Gestor 1 da fazenda 1");
    Roteiro r;
    r.login(GESTOR, 1, 1);

    QUANDO("o Gestor cadastra o pasto, o Funcionario conta uma foto 4K e salva, e o Gestor consulta, mede o erro e tenta remover o pasto");
    r.cadastrarPasto("Pasto Fundo", "Divisa Norte", 200)     // 1) cadastra
     .trocarUsuario(FUNCIONARIO, 5, 1)
     .consultarPastos("Pasto Fundo")                         // 2) escolhe o pasto
     .criarImagem(foto("fluxo.png"), 3840, 2160)
     .contar(foto("fluxo.png"), 185)                         // 3) conta por foto
     .salvar(1, 185)                                         // 4) confirma e salva
     .trocarUsuario(GESTOR, 1, 1)
     .historico(TODO_PERIODO)                                // 5) consulta
     .erro(TODO_PERIODO)                                     // 6) mede o erro
     .removerPasto(1);                                       // 7) pasto com contagem nao sai
    const std::string s = r.executar();

    ENTAO("cada passo mostra o resultado esperado, o erro e 0% e o pasto com contagem nao e removido");
    EXIGE(s, resultados(s) == Resp({true, true, true, false}));
    EXIGE(s, contem(aposPrompt(s, PROMPT_BUSCA), "[1] Pasto Fundo"));
    EXIGE(s, contem(s, "Animais marcados: 185"));
    EXIGE(s, contem(s, "Registro 1 salvo: calculado 185, confirmado 185"));
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC, 0), "| operador 5 | pasto 1 | calculado 185 | confirmado 185 |"));
    EXIGE(s, contem(aposPrompt(s, PROMPT_FUNC, 1), ">> Erro medio da contagem: 0%"));
}

/**
 * @brief Indicador 1 de 1.1: nenhum pasto repetido e todos com capacidade informada.
 *
 * Os cadastros repetido, sem capacidade e incompleto são recusados e sobra um único pasto.
 */
static void teste_indicador_pastos_cadastrados_corretamente() {
    DADO("um banco novo e o Gestor 1 da fazenda 1");
    Roteiro r;
    r.login(GESTOR, 1, 1);

    QUANDO("ele cadastra o Pasto A e tenta um repetido, um sem capacidade e um incompleto");
    r.cadastrarPasto("Pasto A", "Norte", 100)
     .cadastrarPasto("Pasto A", "Sul", 100)   // repetido
     .cadastrarPasto("Pasto B", "Sul", 0)     // sem capacidade
     .cadastrarPasto("Pasto C", "", 50)       // incompleto
     .consultarPastos();
    const std::string s = r.executar();

    ENTAO("so o Pasto A e aceito e ele e o unico pasto");
    EXIGE(s, resultados(s) == Resp({true, false, false, false}));
    EXIGE(s, ocorrencias(aposPrompt(s, PROMPT_BUSCA), " | capacidade ") == 1);
}

/**
 * @brief Indicador 3 de 1.1: toda contagem salva traz quem contou, data e hora, pasto, totais e
 *        foto.
 *
 * Confere identificador, data e hora, operador, pasto, total calculado, total confirmado e
 * caminho da foto.
 */
static void teste_indicador_contagem_registrada_por_completo() {
    DADO("o Pasto Fundo cadastrado na fazenda 1");
    Roteiro r = comPastoFundo();

    QUANDO("o Funcionario 5 salva uma contagem 180/200 e o Gestor consulta o historico");
    r.trocarUsuario(FUNCIONARIO, 5, 1)
     .contagemSalva("completo.png", 180, 1, 200)
     .trocarUsuario(GESTOR, 1, 1)
     .historico(TODO_PERIODO);
    const std::string s = r.executar();

    ENTAO("o registro traz id, data e hora, operador, pasto, totais e a foto marcada, que existe em disco");
    const std::string hist = aposPrompt(s, PROMPT_FUNC);
    EXIGE(s, contem(hist, "[1] "));                                   // identificador
    EXIGE(s, contem(hist, "/") && contem(hist, ":"));                 // data (dd/mm/aaaa) e hora (hh:mm:ss)
    EXIGE(s, contem(hist, "| operador 5 |"));                         // quem contou
    EXIGE(s, contem(hist, "| pasto 1 |"));                            // pasto
    EXIGE(s, contem(hist, "| calculado 180 |"));                      // total calculado
    EXIGE(s, contem(hist, "| confirmado 200 |"));                     // total confirmado
    EXIGE(s, contem(hist, fotoMarcada("completo.png")));              // foto marcada
    EXIGE(s, fs::exists(fotoMarcada("completo.png")));                // persistida em disco
}

// =====================================================================
// Persistencia (banco SQLite indicado por BOVICOUNT_DB)
// =====================================================================

/**
 * @brief DADO um banco temporário vazio, QUANDO um gerente cadastra um pasto e sai do app, e o
 *        app é aberto de novo com o mesmo banco, ENTÃO a consulta de pastos mostra o pasto
 *        cadastrado.
 *
 * As duas execuções são processos diferentes que compartilham só o arquivo do banco, então o
 * pasto só aparece na segunda se tiver sido gravado em disco. Confere também que o pasto
 * continua sendo o único e que mantém o id 1.
 */
static void teste_persistencia_pasto_entre_execucoes() {
    DADO("um banco temporario vazio e o Gestor 1 que cadastra o Pasto Fundo e sai do app");
    Roteiro primeira;
    primeira.login(GESTOR, 1, 1).cadastrarPasto("Pasto Fundo", "Divisa Norte", 200);
    const std::string s1 = primeira.executar();
    EXIGE(s1, resultados(s1) == Resp({true}));

    QUANDO("o app e aberto de novo com o mesmo banco e o Gestor consulta os pastos");
    Roteiro segunda;
    segunda.login(GESTOR, 1, 1).consultarPastos();
    const std::string s2 = segunda.executar();

    ENTAO("a consulta mostra o Pasto Fundo, unico e com o id 1");
    const std::string lista = aposPrompt(s2, PROMPT_BUSCA);
    EXIGE(s2, contem(lista, "[1] Pasto Fundo | Divisa Norte | capacidade 200"));
    EXIGE(s2, ocorrencias(lista, " | capacidade ") == 1);
}

// =====================================================================
// Aplicacao exemplo Fazenda X (bin/fazendaX: mesmas bibliotecas, regras proprias)
// =====================================================================

/**
 * @brief Roteiro dos cenários da Fazenda X: o Gestor tenta cadastrar o Pasto Grande
 *        (capacidade 600) e o Pasto Limite (capacidade 500) e depois consulta os pastos.
 *
 * @return Roteiro pronto para executar.
 */
static Roteiro cadastroDePastosGrandes() {
    Roteiro r;
    r.login(GESTOR, 1, 1)
     .cadastrarPasto("Pasto Grande", "Norte", 600)
     .cadastrarPasto("Pasto Limite", "Sul", 500)
     .consultarPastos();
    return r;
}

/**
 * @brief DADO a Fazenda X com a sua regra de pasto (capacidade de no máximo 500 animais),
 *        QUANDO o gerente tenta cadastrar um pasto de capacidade 600, ENTÃO a mensagem de
 *        recusa aparece e o pasto não é cadastrado.
 *
 * O pasto com capacidade igual ao limite (500) é aceito, então a recusa vem da regra da
 * Fazenda X, e não de outra validação do cadastro.
 */
static void teste_fazendax_regra_de_pasto_recusa_capacidade_acima_de_500() {
    DADO("a Fazenda X, com a regra de pasto de no maximo 500 animais");
    QUANDO("o Gestor tenta cadastrar o Pasto Grande (600) e o Pasto Limite (500) e consulta os pastos");
    Roteiro r = cadastroDePastosGrandes();
    const std::string s = r.executar("fazendaX");

    ENTAO("o Pasto Grande e recusado e so o Pasto Limite e cadastrado");
    EXIGE(s, resultados(s) == Resp({false, true}));
    EXIGE(s, contem(s, ">> RECUSADO:"));
    const std::string lista = aposPrompt(s, PROMPT_BUSCA);
    EXIGE(s, !contem(lista, "Pasto Grande"));
    EXIGE(s, contem(lista, "Pasto Limite | Sul | capacidade 500"));
    EXIGE(s, ocorrencias(lista, " | capacidade ") == 1);
}

/**
 * @brief DADO o app sem a regra de pasto da Fazenda X, QUANDO o gerente faz o mesmo
 *        cadastro (capacidade 600), ENTÃO o pasto é aceito e aparece na consulta.
 *
 * O app e a Fazenda X ligam nas mesmas bibliotecas: a diferença de comportamento vem só
 * das regras registradas pela composição de cada um, sem mudar as DLLs.
 */
static void teste_fazendax_app_aceita_o_mesmo_cadastro() {
    DADO("o app, sem a regra de pasto da Fazenda X");
    QUANDO("o Gestor faz o mesmo cadastro do Pasto Grande (600) e do Pasto Limite (500)");
    Roteiro r = cadastroDePastosGrandes();
    const std::string s = r.executar("app");

    ENTAO("os dois pastos sao aceitos e aparecem na consulta");
    EXIGE(s, resultados(s) == Resp({true, true}));
    const std::string lista = aposPrompt(s, PROMPT_BUSCA);
    EXIGE(s, contem(lista, "[1] Pasto Grande | Norte | capacidade 600"));
    EXIGE(s, contem(lista, "Pasto Limite | Sul | capacidade 500"));
}

/**
 * @brief Roteiro do cenário da regra de nome da Fazenda X: o Gestor tenta cadastrar o pasto
 *        "P1" (uma letra só) e o pasto "Ipe" (três letras), ambos com capacidade 100, e
 *        depois consulta os pastos.
 *
 * @return Roteiro pronto para executar.
 */
static Roteiro cadastroDeNomesCurtos() {
    Roteiro r;
    r.login(GESTOR, 1, 1)
     .cadastrarPasto("P1", "Norte", 100)
     .cadastrarPasto("Ipe", "Sul", 100)
     .consultarPastos();
    return r;
}

/**
 * @brief DADO a Fazenda X com as regras de pasto agrupadas num composto (RegraComposta com a
 *        capacidade máxima e o nome de ao menos 3 letras), QUANDO o gerente tenta cadastrar o
 *        pasto "P1", de capacidade 100, ENTÃO a mensagem de recusa aparece e o pasto não é
 *        cadastrado.
 *
 * A capacidade está dentro do limite, então a recusa vem da regra nova do composto. O pasto
 * "Ipe", com exatamente 3 letras, é aceito, e o app, sem as regras da Fazenda X, aceita os
 * dois (teste_fazendax_app_aceita_nome_curto).
 */
static void teste_fazendax_composto_recusa_nome_com_menos_de_3_letras() {
    DADO("a Fazenda X, com as regras de pasto agrupadas num composto (capacidade e nome de ao menos 3 letras)");
    QUANDO("o Gestor tenta cadastrar o pasto P1 e o pasto Ipe, ambos com 100, e consulta os pastos");
    Roteiro r = cadastroDeNomesCurtos();
    const std::string s = r.executar("fazendaX");

    ENTAO("o P1 e recusado e so o Ipe e cadastrado");
    EXIGE(s, resultados(s) == Resp({false, true}));
    EXIGE(s, contem(s, ">> RECUSADO:"));
    const std::string lista = aposPrompt(s, PROMPT_BUSCA);
    EXIGE(s, !contem(lista, "P1 |"));
    EXIGE(s, contem(lista, "Ipe | Sul | capacidade 100"));
    EXIGE(s, ocorrencias(lista, " | capacidade ") == 1);
}

/**
 * @brief DADO o app sem as regras de pasto da Fazenda X, QUANDO o gerente faz o mesmo
 *        cadastro ("P1" e "Ipe"), ENTÃO os dois pastos são aceitos e aparecem na consulta.
 */
static void teste_fazendax_app_aceita_nome_curto() {
    DADO("o app, sem as regras de pasto da Fazenda X");
    QUANDO("o Gestor faz o mesmo cadastro do P1 e do Ipe");
    Roteiro r = cadastroDeNomesCurtos();
    const std::string s = r.executar("app");

    ENTAO("os dois pastos sao aceitos e aparecem na consulta");
    EXIGE(s, resultados(s) == Resp({true, true}));
    const std::string lista = aposPrompt(s, PROMPT_BUSCA);
    EXIGE(s, contem(lista, "[1] P1 | Norte | capacidade 100"));
    EXIGE(s, contem(lista, "Ipe | Sul | capacidade 100"));
}

// =====================================================================

/**
 * @brief Executa todos os testes funcionais, agrupados por requisito (RF-00 a RF-07, fluxo,
 *        indicadores, persistência e Fazenda X).
 *
 * Cria a pasta temporária no início e a remove no fim. Pré-requisito: bin/app e bin/fazendaX compilados com
 * `make compile`. Qualquer falha encerra o programa com erro.
 *
 * @return 0 se todos os testes passarem.
 */
int main() {
    std::error_code erro;
    fs::remove_all(pasta(), erro);
    fs::create_directories(pasta());

    std::cout << "===== TESTES FUNCIONAIS =====" << std::endl;

    std::cout << "[RF-00] Acesso e navegacao" << std::endl;
    RODAR(teste_acesso_login_e_troca_de_usuario);
    RODAR(teste_acesso_opcao_invalida_do_menu);

    std::cout << "\n[RF-01] Cadastrar pasto/lote" << std::endl;
    RODAR(teste_cadastrar_pasto_principal);
    RODAR(teste_cadastrar_pasto_recusas);
    RODAR(teste_cadastrar_pasto_nome_em_outra_fazenda);
    RODAR(teste_cadastrar_pasto_funcionario_recusado);
    RODAR(teste_cadastrar_pasto_administrador);

    std::cout << "\n[RF-02] Consultar pastos/lotes" << std::endl;
    RODAR(teste_consultar_pastos_busca_por_nome);
    RODAR(teste_consultar_pastos_so_da_propria_fazenda);
    RODAR(teste_consultar_pastos_fazenda_sem_pastos);

    std::cout << "\n[RF-03] Editar pasto/lote" << std::endl;
    RODAR(teste_editar_pasto);
    RODAR(teste_editar_pasto_nome_e_localizacao);
    RODAR(teste_editar_pasto_de_outra_fazenda_e_funcionario);

    std::cout << "\n[RF-04] Remover pasto/lote" << std::endl;
    RODAR(teste_remover_pasto);
    RODAR(teste_remover_pasto_sem_permissao_ou_de_outra_fazenda);
    RODAR(teste_remover_pasto_administrador);

    std::cout << "\n[RF-05] Contar o gado por foto" << std::endl;
    RODAR(teste_contar_foto_principal);
    RODAR(teste_contar_formatos_aceitos);
    RODAR(teste_contar_formato_recusado);
    RODAR(teste_contar_arquivo_inexistente_ou_invalido);
    RODAR(teste_contar_limite_4k);
    RODAR(teste_contar_foto_sem_animais);
    RODAR(teste_contar_todos_os_perfis);
    RODAR(teste_contar_recusa_preserva_contagem_anterior);

    std::cout << "\n[RF-06] Salvar a contagem" << std::endl;
    RODAR(teste_salvar_contagem_principal);
    RODAR(teste_salvar_contagem_com_correcao);
    RODAR(teste_salvar_contagem_recusas);
    RODAR(teste_salvar_contagem_acima_da_capacidade);
    RODAR(teste_salvar_contagem_igual_a_capacidade);
    RODAR(teste_salvar_contagem_cancelada);
    RODAR(teste_salvar_sem_ter_contado);
    RODAR(teste_salvar_contagem_zero);
    RODAR(teste_salvar_gestor_e_administrador);

    std::cout << "\n[RF-07] Historico e erro da contagem" << std::endl;
    RODAR(teste_historico_e_erro_principal);
    RODAR(teste_historico_funcionario_nao_consulta);
    RODAR(teste_historico_periodo_sem_contagens);
    RODAR(teste_historico_sem_nenhuma_contagem);
    RODAR(teste_historico_administrador);
    RODAR(teste_historico_isolado_por_fazenda);
    RODAR(teste_historico_filtros_por_pasto_e_funcionario);
    RODAR(teste_erro_diferenca_absoluta);
    RODAR(teste_erro_ignora_confirmado_zero);
    RODAR(teste_erro_so_com_confirmado_zero);

    std::cout << "\n[Fluxo e indicadores]" << std::endl;
    RODAR(teste_fluxo_completo);
    RODAR(teste_indicador_pastos_cadastrados_corretamente);
    RODAR(teste_indicador_contagem_registrada_por_completo);

    std::cout << "\n[Persistencia]" << std::endl;
    RODAR(teste_persistencia_pasto_entre_execucoes);

    std::cout << "\n[Fazenda X]" << std::endl;
    RODAR(teste_fazendax_regra_de_pasto_recusa_capacidade_acima_de_500);
    RODAR(teste_fazendax_app_aceita_o_mesmo_cadastro);
    RODAR(teste_fazendax_composto_recusa_nome_com_menos_de_3_letras);
    RODAR(teste_fazendax_app_aceita_nome_curto);

    fs::remove_all(pasta(), erro);
    std::cout << "  test_funcional: OK" << std::endl;
    std::cout << "=============================" << std::endl;
    return 0;
}