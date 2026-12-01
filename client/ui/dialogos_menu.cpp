#include "dialogos_menu.h"

#include <QDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QString>
#include <QStringList>
#include <QVBoxLayout>
#include <QWidget>
#include <optional>
#include <utility>

#include "recursos_ui.h"

QString DialogosMenu::normalizar_texto_stardew(const QString& texto) {
    QString resultado = texto;
    for (const std::pair<const char*, const char*>& reemplazo : REEMPLAZOS_ACENTOS) {
        resultado.replace(QString::fromUtf8(reemplazo.first), QString::fromUtf8(reemplazo.second));
    }
    return resultado;
}

DialogosMenu::BaseDialogo DialogosMenu::construir_base(
    QDialog& dialogo, QWidget* padre, int espaciado) {
    dialogo.setObjectName("dialogo_modal_stardew");
    dialogo.setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    dialogo.setAttribute(Qt::WA_TranslucentBackground, true);
    if (padre != nullptr) {
        dialogo.setStyleSheet(padre->styleSheet());
    }

    QVBoxLayout* layout_dialogo = new QVBoxLayout(&dialogo);
    layout_dialogo->setContentsMargins(0, 0, 0, 0);

    QFrame* marco = new QFrame(&dialogo);
    marco->setObjectName("marco_dialogo_stardew");
    layout_dialogo->addWidget(marco);

    QVBoxLayout* layout_interior = new QVBoxLayout(marco);
    layout_interior->setContentsMargins(
        MARGEN_INTERIOR_LATERAL_PX,
        MARGEN_INTERIOR_LATERAL_PX,
        MARGEN_INTERIOR_LATERAL_PX,
        MARGEN_INTERIOR_INFERIOR_PX);
    layout_interior->setSpacing(espaciado);

    return BaseDialogo{marco, layout_interior};
}

QPushButton* DialogosMenu::crear_boton_ok(
    QDialog& dialogo, QWidget* padre_widget, const QString& tooltip) {
    QPushButton* btn_ok = new QPushButton(padre_widget);
    btn_ok->setObjectName("btn_dialogo_ok");
    btn_ok->setProperty("class", "btn_dialogo_accion");
    RecursosUI::instancia().configurar_boton_ok(btn_ok);
    btn_ok->setFixedSize(TAMANO_BOTON_ACCION_PX, TAMANO_BOTON_ACCION_PX);
    btn_ok->setToolTip(tooltip);
    QObject::connect(btn_ok, &QPushButton::clicked, &dialogo, &QDialog::accept);
    return btn_ok;
}

QPushButton* DialogosMenu::crear_boton_cancelar(QDialog& dialogo, QWidget* padre_widget) {
    QPushButton* btn_cancelar = new QPushButton(padre_widget);
    btn_cancelar->setObjectName("btn_dialogo_cancelar");
    btn_cancelar->setProperty("class", "btn_dialogo_accion");
    RecursosUI::instancia().configurar_boton_cancelar(btn_cancelar);
    btn_cancelar->setFixedSize(TAMANO_BOTON_ACCION_PX, TAMANO_BOTON_ACCION_PX);
    btn_cancelar->setToolTip("Cancelar");
    QObject::connect(btn_cancelar, &QPushButton::clicked, &dialogo, &QDialog::reject);
    return btn_cancelar;
}

void DialogosMenu::agregar_fila_cancelar_ok(
    QDialog& dialogo, QWidget* padre_widget, QVBoxLayout* layout_interior,
    const QString& tooltip_ok) {
    QHBoxLayout* layout_botones = new QHBoxLayout();
    layout_interior->addLayout(layout_botones);
    layout_botones->setSpacing(ESPACIADO_BOTONES_PX);
    layout_botones->setAlignment(Qt::AlignCenter);

    layout_botones->addWidget(crear_boton_cancelar(dialogo, padre_widget));
    layout_botones->addWidget(crear_boton_ok(dialogo, padre_widget, tooltip_ok));
}

void DialogosMenu::mostrar_mensaje(QWidget* padre, const QString& mensaje) {
    QDialog dialogo(padre);
    BaseDialogo base = construir_base(dialogo, padre, ESPACIADO_DIALOGO_ESTANDAR_PX);

    QLabel* label_mensaje = new QLabel(base.marco);
    label_mensaje->setObjectName("label_texto_dialogo");
    label_mensaje->setAlignment(Qt::AlignCenter);
    label_mensaje->setWordWrap(true);
    label_mensaje->setMinimumWidth(ANCHO_MINIMO_MENSAJE_PX);
    label_mensaje->setMaximumWidth(ANCHO_MAXIMO_MENSAJE_PX);
    label_mensaje->setText(normalizar_texto_stardew(mensaje));
    base.layout_interior->addWidget(label_mensaje);

    base.layout_interior->addWidget(crear_boton_ok(dialogo, base.marco, "OK"), 0, Qt::AlignCenter);

    dialogo.adjustSize();
    dialogo.exec();
}

std::optional<QString> DialogosMenu::pedir_codigo_invitacion(QWidget* padre) {
    QDialog dialogo(padre);
    BaseDialogo base = construir_base(dialogo, padre, ESPACIADO_DIALOGO_ESTANDAR_PX);

    QLabel* label_titulo = new QLabel(base.marco);
    label_titulo->setObjectName("label_texto_dialogo");
    label_titulo->setAlignment(Qt::AlignCenter);
    label_titulo->setText("Ingresa el codigo de invitacion:");
    base.layout_interior->addWidget(label_titulo);

    QLineEdit* input_codigo = new QLineEdit(base.marco);
    input_codigo->setObjectName("input_codigo_invitacion");
    input_codigo->setAlignment(Qt::AlignCenter);
    input_codigo->setMaxLength(LONGITUD_MAXIMA_CODIGO);
    input_codigo->setPlaceholderText("ej: P0");
    QObject::connect(input_codigo, &QLineEdit::returnPressed, &dialogo, &QDialog::accept);
    base.layout_interior->addWidget(input_codigo, 0, Qt::AlignCenter);

    agregar_fila_cancelar_ok(dialogo, base.marco, base.layout_interior, "Unirse");

    dialogo.adjustSize();
    if (dialogo.exec() != QDialog::Accepted) {
        return std::nullopt;
    }

    QString codigo = input_codigo->text().trimmed();
    if (codigo.isEmpty()) {
        return std::nullopt;
    }
    return codigo;
}

std::optional<int> DialogosMenu::elegir_mundo(
    QWidget* padre, const QStringList& opciones, int indice_actual) {
    QDialog dialogo(padre);
    BaseDialogo base = construir_base(dialogo, padre, ESPACIADO_DIALOGO_LISTA_PX);

    QLabel* label_titulo = new QLabel(base.marco);
    label_titulo->setObjectName("label_texto_dialogo");
    label_titulo->setAlignment(Qt::AlignCenter);
    label_titulo->setText("Elegir mundo de la partida:");
    base.layout_interior->addWidget(label_titulo);

    QListWidget* lista_mundos = new QListWidget(base.marco);
    lista_mundos->setMinimumWidth(ANCHO_MINIMO_LISTA_MUNDOS_PX);
    lista_mundos->setMaximumHeight(ALTO_MAXIMO_LISTA_MUNDOS_PX);
    lista_mundos->setStyleSheet(ESTILO_LISTA_MUNDOS);
    for (const QString& opcion : opciones) {
        lista_mundos->addItem(normalizar_texto_stardew(opcion));
    }
    lista_mundos->setCurrentRow(indice_actual);
    QObject::connect(lista_mundos, &QListWidget::itemDoubleClicked, &dialogo, &QDialog::accept);
    base.layout_interior->addWidget(lista_mundos);

    agregar_fila_cancelar_ok(dialogo, base.marco, base.layout_interior, "Aceptar");

    dialogo.adjustSize();
    if (dialogo.exec() != QDialog::Accepted) {
        return std::nullopt;
    }

    int indice_elegido = lista_mundos->currentRow();
    if (indice_elegido < 0 || indice_elegido >= opciones.size()) {
        return std::nullopt;
    }
    return indice_elegido;
}
