#ifndef DIALOGOS_MENU_H
#define DIALOGOS_MENU_H

#include <QDialog>
#include <QFrame>
#include <QPushButton>
#include <QString>
#include <QStringList>
#include <QVBoxLayout>
#include <QWidget>
#include <array>
#include <optional>
#include <utility>

class DialogosMenu {
private:
    struct BaseDialogo {
        QFrame* marco;
        QVBoxLayout* layout_interior;
    };

    static constexpr int MARGEN_INTERIOR_LATERAL_PX = 28;
    static constexpr int MARGEN_INTERIOR_INFERIOR_PX = 24;
    static constexpr int ESPACIADO_DIALOGO_LISTA_PX = 16;
    static constexpr int ESPACIADO_DIALOGO_ESTANDAR_PX = 18;
    static constexpr int ESPACIADO_BOTONES_PX = 32;
    static constexpr int TAMANO_BOTON_ACCION_PX = 64;
    static constexpr int ANCHO_MINIMO_MENSAJE_PX = 340;
    static constexpr int ANCHO_MAXIMO_MENSAJE_PX = 460;
    static constexpr int ANCHO_MINIMO_LISTA_MUNDOS_PX = 280;
    static constexpr int ALTO_MAXIMO_LISTA_MUNDOS_PX = 200;
    static constexpr int LONGITUD_MAXIMA_CODIGO = 16;

    static constexpr const char* ESTILO_LISTA_MUNDOS =
        "QListWidget { background-color: #f7cf8e; border: 2px solid #8e4c19; "
        "border-radius: 4px; color: #3d1d08; font-family: \"Stardew Valley\", \"Ubuntu\", "
        "sans-serif; font-size: 18px; padding: 4px; }"
        "QListWidget::item { padding: 6px 10px; }"
        "QListWidget::item:selected { background-color: #c87b33; color: #fff8eb; }"
        "QScrollBar:vertical { border: 2px solid #8e4c19; background-color: #e6b375; "
        "width: 22px; margin: 26px 0px 26px 0px; border-radius: 4px; }"
        "QScrollBar::handle:vertical { background-color: #ba6328; border: 2px solid #5c2900; "
        "border-radius: 4px; min-height: 28px; }"
        "QScrollBar::handle:vertical:hover { background-color: #d87e38; }"
        "QScrollBar::sub-line:vertical { border: none; background: transparent; height: 24px; "
        "subcontrol-position: top; subcontrol-origin: margin; }"
        "QScrollBar::add-line:vertical { border: none; background: transparent; height: 24px; "
        "subcontrol-position: bottom; subcontrol-origin: margin; }"
        "QScrollBar::up-arrow:vertical { "
        "image: url(\"Assets/LooseSprites/scrollbar_flecha_arriba.png\"); "
        "width: 18px; height: 20px; }"
        "QScrollBar::down-arrow:vertical { "
        "image: url(\"Assets/LooseSprites/scrollbar_flecha_abajo.png\"); "
        "width: 18px; height: 20px; }"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }";

    static constexpr std::array<std::pair<const char*, const char*>, 14> REEMPLAZOS_ACENTOS = {{
        {"á", "a"},
        {"é", "e"},
        {"í", "i"},
        {"ó", "o"},
        {"ú", "u"},
        {"ü", "u"},
        {"ñ", "n"},
        {"Á", "A"},
        {"É", "E"},
        {"Í", "I"},
        {"Ó", "O"},
        {"Ú", "U"},
        {"Ü", "U"},
        {"Ñ", "N"},
    }};

    static BaseDialogo construir_base(QDialog& dialogo, QWidget* padre, int espaciado);
    static QPushButton* crear_boton_ok(
        QDialog& dialogo, QWidget* padre_widget, const QString& tooltip);
    static QPushButton* crear_boton_cancelar(QDialog& dialogo, QWidget* padre_widget);
    static void agregar_fila_cancelar_ok(
        QDialog& dialogo, QWidget* padre_widget, QVBoxLayout* layout_interior,
        const QString& tooltip_ok);

public:
    DialogosMenu() = delete;

    static QString normalizar_texto_stardew(const QString& texto);
    static void mostrar_mensaje(QWidget* padre, const QString& mensaje);
    static std::optional<QString> pedir_codigo_invitacion(QWidget* padre);
    static std::optional<int> elegir_mundo(
        QWidget* padre, const QStringList& opciones, int indice_actual);
};

#endif  // DIALOGOS_MENU_H
