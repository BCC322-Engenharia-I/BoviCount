/**
 * @file Exportacao.hpp
 * @brief Macros de exportação dos componentes (DLL no Windows, .so no Linux).
 *
 * Cada componente do BoviCount vira uma biblioteca dinâmica:
 *
 * | Componente      | Macro                       | Define usado ao compilar a biblioteca |
 * |-----------------|-----------------------------|---------------------------------------|
 * | `logicaNegocio` | @c BOVICOUNT_LOGICA_API     | @c BOVICOUNT_LOGICA_EXPORTS           |
 * | `dataAccess`    | @c BOVICOUNT_DATAACCESS_API | @c BOVICOUNT_DATAACCESS_EXPORTS       |
 * | `gui`           | @c BOVICOUNT_GUI_API        | @c BOVICOUNT_GUI_EXPORTS              |
 *
 * Toda classe (ou função) que um componente oferece aos outros leva a macro
 * dele logo depois da palavra @c class:
 *
 * @code
 * class BOVICOUNT_LOGICA_API Pasto { ... };
 * @endcode
 *
 * Ao compilar a própria biblioteca, o Makefile define @c BOVICOUNT_<X>_EXPORTS e a
 * macro vira @c __declspec(dllexport); quem apenas usa a biblioteca não define
 * nada e a macro vira @c __declspec(dllimport). Sem a macro, a DLL não expõe o
 * símbolo no Windows e o `app.exe` não consegue ligar. No Linux, o Makefile compila
 * com @c -fvisibility=hidden e a macro vira @c visibility("default"), de modo que um
 * símbolo sem macro também falha na ligação do `app`, e não só no Windows.
 *
 * Interfaces puras (as @c I* e @c MotorVisao) e demais classes que só existem em
 * cabeçalho **não levam macro**. Elas não têm função fora do cabeçalho, então a DLL
 * não gera a tabela de métodos virtuais delas, e o `app.exe` não ligaria se elas fossem
 * importadas (por exemplo, o `MotorSimulado` do `app` herda de @c MotorVisao).
 * Cada módulo que as usa gera a sua própria cópia, sem problema.
 *
 * Os módulos de `core` que são só cabeçalhos (@c Colecao, @c Iterador, @c Consulta,
 * @c Regra) são templates e não levam macro. Os fontes de `core` que têm
 * implementação (@c Data, @c DataHora) fazem parte do componente `logicaNegocio`.
 *
 * Os testes unitários compilam os fontes direto, sem biblioteca: eles definem
 * @c BOVICOUNT_STATIC e as três macros ficam vazias.
 */
#ifndef CORE_EXPORTACAO_HPP
#define CORE_EXPORTACAO_HPP

// BOVICOUNT_EXPORTAR / BOVICOUNT_IMPORTAR: atributos da plataforma, de uso interno das macros abaixo.
#if defined(BOVICOUNT_STATIC)
    #define BOVICOUNT_EXPORTAR
    #define BOVICOUNT_IMPORTAR
#elif defined(_WIN32)
    #define BOVICOUNT_EXPORTAR __declspec(dllexport)
    #define BOVICOUNT_IMPORTAR __declspec(dllimport)
#else
    #define BOVICOUNT_EXPORTAR __attribute__((visibility("default")))
    #define BOVICOUNT_IMPORTAR __attribute__((visibility("default")))
#endif

/** @brief Exportação do componente `logicaNegocio` (inclui `core`). */
#ifdef BOVICOUNT_LOGICA_EXPORTS
    #define BOVICOUNT_LOGICA_API BOVICOUNT_EXPORTAR
#else
    #define BOVICOUNT_LOGICA_API BOVICOUNT_IMPORTAR
#endif

/** @brief Exportação do componente `dataAccess`. */
#ifdef BOVICOUNT_DATAACCESS_EXPORTS
    #define BOVICOUNT_DATAACCESS_API BOVICOUNT_EXPORTAR
#else
    #define BOVICOUNT_DATAACCESS_API BOVICOUNT_IMPORTAR
#endif

/** @brief Exportação do componente `gui`. */
#ifdef BOVICOUNT_GUI_EXPORTS
    #define BOVICOUNT_GUI_API BOVICOUNT_EXPORTAR
#else
    #define BOVICOUNT_GUI_API BOVICOUNT_IMPORTAR
#endif

#endif // CORE_EXPORTACAO_HPP
