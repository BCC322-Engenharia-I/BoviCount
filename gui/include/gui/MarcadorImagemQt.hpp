/**
 * @file MarcadorImagemQt.hpp
 * @brief Declaração da classe MarcadorImagemQt.
 */
#ifndef MARCADOR_IMAGEM_QT_HPP
#define MARCADOR_IMAGEM_QT_HPP

#include "core/Exportacao.hpp"
#include "gui/IMarcadorImagem.hpp"

/**
 * @brief Marca uma foto usando QImage e QPainter e salva o resultado em PNG.
 *
 * A implementação usa somente as classes de imagem e pintura do Qt Gui. Não
 * cria nem exige QApplication, portanto também pode ser usada pelo executável
 * de console.
 *
 * A cópia marcada é gravada como @c _marcada.png ao lado da original (por exemplo,
 * @c pasto.png gera @c pasto_marcada.png). O caminho devolvido usa sempre @c / como
 * separador, também no Windows, para que o Registro guarde o mesmo formato em
 * qualquer plataforma.
 */
class BOVICOUNT_GUI_API MarcadorImagemQt : public IMarcadorImagem {
public:
    /** @brief Construtor padrão: o marcador não mantém estado. */
    MarcadorImagemQt() = default;

    /** @brief Construtor de cópia: o marcador não tem estado, então a cópia é trivial. */
    MarcadorImagemQt(const MarcadorImagemQt&) = default;

    /** @brief Atribuição por cópia: o marcador não tem estado, então a atribuição é trivial. */
    MarcadorImagemQt& operator=(const MarcadorImagemQt&) = default;

    /** @brief Destrutor. */
    ~MarcadorImagemQt() override = default;

    /** @copydoc IMarcadorImagem::marcar */
    bool marcar(const Contagem& contagem, std::string& caminhoMarcado) override;
};

#endif // MARCADOR_IMAGEM_QT_HPP
