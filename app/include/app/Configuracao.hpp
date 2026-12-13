/**
 * @file Configuracao.hpp
 * @brief Declaração da classe Configuracao (padrão Singleton).
 */
#ifndef CONFIGURACAO_HPP
#define CONFIGURACAO_HPP

#include <string>

/**
 * @brief Configuração da execução, lida uma vez por processo (padrão Singleton).
 *
 * Guarda o caminho do banco SQLite (variável de ambiente @c BOVICOUNT_DB, padrão
 * BANCO_PADRAO) e a família da GUI (@c "qt", ou @c "console" com o argumento
 * @c --console). É um Singleton de Meyers: a única instância é um objeto estático
 * local de instancia(), criado no primeiro uso; o construtor é privado e a cópia e a
 * movimentação são proibidas.
 *
 * <b>Por que Singleton aqui:</b> a configuração vem do ambiente e da linha de comando,
 * que são únicos por processo; deve ser lida uma vez e ser a mesma para toda a
 * composição. O app e a Fazenda X liam essas duas coisas cada um por conta própria.
 *
 * <b>Por que só aqui:</b> instancia() é chamada apenas na raiz de composição
 * (@c main.cpp do app e da Fazenda X). Serviços, controladores, repositórios e
 * fábricas continuam recebendo tudo pelo construtor. Por isso os repositórios
 * deixaram de ser Singleton na Sprint 7: um repositório global não pode ser trocado
 * por um em memória ou por um dublê nos testes, e a injeção de dependência deixaria de
 * valer. A configuração, ao contrário, é só lida pela raiz e repassada como valor.
 *
 * @see doc/padroes/SINGLETON.md
 */
class Configuracao {
    friend class TesteConfiguracao; ///< Acesso do teste unitário (test_unit_configuracao.cpp).

private:
    std::string banco;   ///< Caminho do arquivo SQLite.
    std::string familia; ///< Família da GUI: "qt" ou "console".
    bool carregada;      ///< Se carregar() já foi chamado.
    bool valida;         ///< Resultado da primeira chamada de carregar().

    /** @brief Cria a configuração ainda não carregada: banco padrão e GUI Qt. */
    Configuracao();

    /**
     * @brief Volta ao estado de antes de carregar().
     *
     * Privado: só o teste unitário (friend) usa, para isolar os casos, já que a
     * instância é global ao processo.
     */
    void reiniciar();

public:
    /** @brief Arquivo SQLite usado quando BOVICOUNT_DB não está definida ou está vazia. */
    static const char* const BANCO_PADRAO;

    /**
     * @brief Única instância, criada no primeiro uso (Singleton de Meyers).
     * @return Referência à configuração do processo.
     */
    static Configuracao& instancia();

    /** @brief Cópia proibida: existe uma única configuração por processo. */
    Configuracao(const Configuracao&) = delete;

    /** @brief Atribuição proibida: existe uma única configuração por processo. */
    Configuracao& operator=(const Configuracao&) = delete;

    /** @brief Movimentação proibida: existe uma única configuração por processo. */
    Configuracao(Configuracao&&) = delete;

    /** @brief Atribuição por movimentação proibida: existe uma única configuração por processo. */
    Configuracao& operator=(Configuracao&&) = delete;

    /**
     * @brief Destrutor: a instância estática é destruída no fim do programa, depois do main.
     */
    ~Configuracao();

    /**
     * @brief Lê a configuração: os argumentos e a variável de ambiente BOVICOUNT_DB.
     *
     * Só a primeira chamada lê; as seguintes devolvem o mesmo resultado sem ler de novo.
     *
     * @param argc Número de argumentos.
     * @param argv Argumentos: nenhum escolhe a GUI Qt; só @c --console escolhe a de console.
     * @return @c false se os argumentos forem inválidos (a família fica @c "qt").
     */
    bool carregar(int argc, char* argv[]);

    /**
     * @brief Caminho do banco SQLite: o valor de BOVICOUNT_DB ou, se ela não existir ou
     *        estiver vazia, BANCO_PADRAO (relativo à pasta de onde o programa foi aberto).
     * @return Caminho do arquivo do banco.
     */
    const std::string& caminhoDoBanco() const;

    /**
     * @brief Família da GUI escolhida pelos argumentos.
     * @return @c "qt" ou @c "console".
     */
    const std::string& familiaGui() const;
};

#endif // CONFIGURACAO_HPP
