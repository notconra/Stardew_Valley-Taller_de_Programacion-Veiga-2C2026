#include "pantallaprincipal.h"

#include <QFontDatabase>
#include <QIcon>
#include <QPainter>
#include <QPushButton>
#include <QScrollBar>
#include <QStringList>
#include <algorithm>
#include <cmath>
#include <exception>
#include <filesystem>
#include <functional>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

#include "dialogos_menu.h"
#include "recursos_ui.h"
#include "ui_pantallaprincipal.h"

const std::unordered_map<CodigoError, QString>& PantallaPrincipal::obtener_mensajes_error() {
    static const std::unordered_map<CodigoError, QString> MENSAJES_ERROR = {
        {CodigoError::PARTIDA_INEXISTENTE, "El código de partida no existe o es inválido."},
        {CodigoError::PARTIDA_LLENA, "La partida está llena (máximo de jugadores alcanzado)."},
        {CodigoError::NOMBRE_JUGADOR_REPETIDO,
         "Ya existe un jugador con ese nombre en la partida."},
        {CodigoError::NOMBRE_PARTIDA_REPETIDO, "Ya existe una partida con ese nombre."},
        {CodigoError::PARTIDA_CERRADA, "La partida ya no está disponible."}};
    return MENSAJES_ERROR;
}

PantallaPrincipal::PantallaPrincipal(
    ConexionConServidor& conexion, EntradaExitosaAPartida& partida_actual,
    ConfiguracionJugador& configuracion_jugador, QWidget* parent)
    : QMainWindow(parent),
      ui(std::make_unique<Ui::PantallaPrincipal>()),
      conexion(conexion),
      partida_actual(partida_actual),
      configuracion_jugador(configuracion_jugador),
      editor_personaje(compositor_personaje),
      temporizador_animacion(this) {
    QFontDatabase::addApplicationFont(RUTA_FUENTE_STARDEW);
    QFontDatabase::addApplicationFont(RUTA_FUENTE_DIALOGO);
    ui->setupUi(this);
    configurar_ventana();

    RecursosUI::instancia().configurar_boton_ok(ui->btn_confirmar_personaje);
    editor_personaje.configurar(this, recopilar_controles_personaje(), configuracion_jugador);
    conectar_senales_menu();
}

PantallaPrincipal::~PantallaPrincipal() = default;

void PantallaPrincipal::conectar_senales_menu() {
    connect(
        ui->btn_seleccionar_carpeta_mundo,
        &QPushButton::clicked,
        this,
        &PantallaPrincipal::seleccionar_mundo);
    ui->btn_seleccionar_carpeta_mundo->setToolTip("Elegir un mundo del servidor");

    connect(
        ui->btn_restablecer_mundo,
        &QPushButton::clicked,
        this,
        &PantallaPrincipal::restablecer_mundo);
    ui->btn_restablecer_mundo->setVisible(false);

    connect(ui->btn_salir, &QPushButton::clicked, this, &PantallaPrincipal::close);
    connect(
        ui->btn_nueva_partida,
        &QPushButton::clicked,
        this,
        &PantallaPrincipal::preparar_nueva_partida);
    connect(
        ui->btn_retomar_partida,
        &QPushButton::clicked,
        this,
        &PantallaPrincipal::preparar_retomar_partida);
    connect(
        ui->btn_unirse_codigo,
        &QPushButton::clicked,
        this,
        &PantallaPrincipal::preparar_unirse_partida);
    connect(
        ui->btn_confirmar_personaje,
        &QPushButton::clicked,
        this,
        &PantallaPrincipal::confirmar_personaje);
}

ControlesPersonaje PantallaPrincipal::recopilar_controles_personaje() const {
    ControlesPersonaje controles;
    controles.boton_randomizar = ui->btn_randomizar;
    controles.boton_genero_masculino = ui->btn_genero_masculino;
    controles.boton_genero_femenino = ui->btn_genero_femenino;
    controles.etiqueta_previsualizacion = ui->label_previsualizacion_personaje;
    controles.piel = {ui->btn_piel_anterior, ui->btn_piel_siguiente, ui->label_piel_valor};
    controles.sombrero = {
        ui->btn_sombrero_anterior,
        ui->btn_sombrero_siguiente,
        ui->label_sombrero_valor};
    controles.pelo = {ui->btn_pelo_anterior, ui->btn_pelo_siguiente, ui->label_pelo_valor};
    controles.remera = {ui->btn_remera_anterior, ui->btn_remera_siguiente, ui->label_remera_valor};
    controles.pantalon = {
        ui->btn_pantalon_anterior,
        ui->btn_pantalon_siguiente,
        ui->label_pantalon_valor};
    controles.color_ojos = {
        ui->slider_ojos_h,
        ui->slider_ojos_s,
        ui->slider_ojos_v,
        ui->label_ojos_h_valor,
        ui->label_ojos_s_valor,
        ui->label_ojos_v_valor};
    controles.color_pelo = {
        ui->slider_pelo_h,
        ui->slider_pelo_s,
        ui->slider_pelo_v,
        ui->label_pelo_h_valor,
        ui->label_pelo_s_valor,
        ui->label_pelo_v_valor};
    controles.color_pantalon = {
        ui->slider_pantalon_h,
        ui->slider_pantalon_s,
        ui->slider_pantalon_v,
        ui->label_pantalon_h_valor,
        ui->label_pantalon_s_valor,
        ui->label_pantalon_v_valor};
    return controles;
}

void PantallaPrincipal::configurar_ventana() {
    qApp->setStyleSheet(this->styleSheet());
    this->setMinimumSize(ANCHO_MINIMO_VENTANA, ALTO_MINIMO_VENTANA);
    this->resize(ANCHO_INICIAL_VENTANA, ALTO_INICIAL_VENTANA);
    this->setMaximumSize(LIMITE_TAMANO_QT, LIMITE_TAMANO_QT);
    this->setWindowTitle("Stardew Valley");

    ui->centralwidget->setMaximumSize(LIMITE_TAMANO_QT, LIMITE_TAMANO_QT);
    ui->stackedWidget->setMaximumSize(LIMITE_TAMANO_QT, LIMITE_TAMANO_QT);

    logo_original.load(RUTA_LOGO);
    if (!logo_original.isNull()) {
        this->setWindowIcon(QIcon(logo_original));
        logo_escalado = logo_original.scaled(
            ANCHO_LOGO_ESCALADO,
            ALTO_LOGO_ESCALADO,
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation);
        ui->label_logo->setPixmap(logo_escalado);
        ui->label_logo->setAlignment(Qt::AlignCenter);
    }

    botones_menu.configurar(
        ui->btn_nueva_partida,
        ui->btn_retomar_partida,
        ui->btn_unirse_codigo,
        ui->btn_salir);

    ui->marco_madera_retomar->setFixedSize(ANCHO_MARCO_RETOMAR, ALTO_MARCO_RETOMAR);
    ui->layout_tarjetas_partidas->setAlignment(Qt::AlignTop);
    ui->label_sin_partidas->setVisible(false);
    ui->scrollbar_partidas->setFixedSize(ANCHO_SCROLLBAR, ALTO_MARCO_RETOMAR);
    ui->scrollbar_partidas->setVisible(false);
    ui->scrollbar_partidas->setSingleStep(PASO_SCROLL_POR_TARJETA);

    connect(
        ui->scrollbar_partidas,
        &QScrollBar::valueChanged,
        ui->scroll_area_partidas->verticalScrollBar(),
        &QScrollBar::setValue);
    connect(
        ui->scroll_area_partidas->verticalScrollBar(),
        &QScrollBar::valueChanged,
        ui->scrollbar_partidas,
        &QScrollBar::setValue);
    connect(
        ui->scroll_area_partidas->verticalScrollBar(),
        &QScrollBar::rangeChanged,
        this,
        [this](int min, int max) {
            ui->scrollbar_partidas->setRange(min, max);
            ui->scrollbar_partidas->setPageStep(
                ui->scroll_area_partidas->verticalScrollBar()->pageStep());
            ui->scrollbar_partidas->setVisible(
                tarjetas_partidas.size() > MAX_PARTIDAS_VISIBLES_SIN_SCROLL && max > min);
        });

    ui->stackedWidget->setCurrentIndex(0);

    connect(
        &temporizador_animacion,
        &QTimer::timeout,
        this,
        &PantallaPrincipal::actualizar_animacion);
    temporizador_animacion.start(INTERVALO_ANIMACION_MS);
}

void PantallaPrincipal::actualizar_animacion() {
    tiempo_animacion += 0.05f;
    fondo_animado.actualizar(this->width());

    if (ui->stackedWidget->currentIndex() == 0) {
        int desplazamiento_vertical = static_cast<int>(std::sin(tiempo_animacion) * 5.0f);
        ui->label_logo
            ->setContentsMargins(0, 10 + desplazamiento_vertical, 0, 10 - desplazamiento_vertical);
        update();
    }
}

void PantallaPrincipal::paintEvent(QPaintEvent* evento) {
    QPainter pintor(this);
    fondo_animado.dibujar(pintor, rect(), ui->stackedWidget->currentIndex() == 0);
    QMainWindow::paintEvent(evento);
}

void PantallaPrincipal::volver_al_menu() {
    if (ui->stackedWidget->currentIndex() == 0) {
        return;
    }
    es_modo_unirse = false;
    codigo_partida_a_unirse.clear();
    ui->stackedWidget->setCurrentIndex(0);
}

void PantallaPrincipal::keyPressEvent(QKeyEvent* evento) {
    if (evento->key() == Qt::Key_Escape && ui->stackedWidget->currentIndex() != 0) {
        volver_al_menu();
        evento->accept();
        return;
    }
    QMainWindow::keyPressEvent(evento);
}

QString PantallaPrincipal::describir_error(const ErrorServidor& error) const {
    const auto& mensajes = obtener_mensajes_error();
    auto iterador = mensajes.find(error.codigo);
    if (iterador != mensajes.end()) {
        return iterador->second;
    }

    if (error.codigo == CodigoError::NO_PERMITIDO) {
        if (!error.detalle.empty()) {
            return QString("Operación no permitida: %1").arg(QString::fromStdString(error.detalle));
        }
        return "Operación no permitida.";
    }

    return error.detalle.empty() ? "Error desconocido del servidor."
                                 : QString::fromStdString(error.detalle);
}

bool PantallaPrincipal::esperar_respuesta_o_error(
    const char* contexto_error, const std::function<bool(const EventoServidor&)>& manejar_evento) {
    try {
        bool completado = false;
        while (!completado) {
            EventoServidor evento = conexion.esperar_evento();
            if (std::holds_alternative<ErrorServidor>(evento)) {
                const auto& error = std::get<ErrorServidor>(evento);
                std::cerr << "Error del servidor al " << contexto_error << ": " << error.detalle
                          << "\n";
                DialogosMenu::mostrar_mensaje(this, describir_error(error));
                return false;
            }
            completado = manejar_evento(evento);
        }
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error de conexión al " << contexto_error << ": " << e.what() << "\n";
        DialogosMenu::mostrar_mensaje(this, "Se perdio la conexion con el servidor.");
        return false;
    }
}

bool PantallaPrincipal::procesar_evento_ingreso(const EventoServidor& evento) {
    if (std::holds_alternative<EntradaExitosaAPartida>(evento)) {
        const auto& entrada = std::get<EntradaExitosaAPartida>(evento);
        std::cout << (es_modo_unirse ? "Unido a la partida! Código: " : "Partida creada! Código: ")
                  << entrada.codigo_partida << " | ID Jugador: " << entrada.id_jugador << "\n";
        this->partida_actual = entrada;
        this->close();
        return true;
    }

    if (std::holds_alternative<ErrorServidor>(evento)) {
        const auto& error = std::get<ErrorServidor>(evento);
        std::cerr << "Error del servidor: " << error.detalle << "\n";
        DialogosMenu::mostrar_mensaje(this, describir_error(error));
        ui->btn_confirmar_personaje->setEnabled(true);
        return true;
    }

    return false;
}

void PantallaPrincipal::confirmar_personaje() {
    QString nombre = ui->input_nombre->text().trimmed();
    QString cosa_favorita = ui->input_cosa_fav->text().trimmed();
    QString granja = ui->input_nombre_granja->text().trimmed();

    if (nombre.isEmpty() || cosa_favorita.isEmpty() || (!es_modo_unirse && granja.isEmpty())) {
        DialogosMenu::mostrar_mensaje(
            this,
            "Tenes que completar todos los campos obligatorios para continuar.");
        return;
    }

    configuracion_jugador = editor_personaje.construir_configuracion();
    AparienciaPersonaje apariencia = editor_personaje.construir_apariencia();
    ui->btn_confirmar_personaje->setEnabled(false);

    try {
        if (es_modo_unirse) {
            std::cout << "Uniéndose a partida " << codigo_partida_a_unirse
                      << " con personaje: " << nombre.toStdString() << "\n";
            conexion.enviar_comando(
                UnirsePartida{codigo_partida_a_unirse, nombre.toStdString(), apariencia});
        } else {
            std::string mundo_elegido = mundo_seleccionado();
            std::cout << "Creando personaje: " << nombre.toStdString()
                      << " | Granja: " << granja.toStdString() << " | Mundo: " << mundo_elegido
                      << "\n";
            conexion.enviar_comando(CrearPartida{
                granja.toStdString(),
                nombre.toStdString(),
                apariencia,
                mundo_elegido});
        }

        while (!procesar_evento_ingreso(conexion.esperar_evento())) {
        }
    } catch (const std::exception& e) {
        std::cerr << "Error de conexión: " << e.what() << "\n";
        DialogosMenu::mostrar_mensaje(this, QString::fromStdString(e.what()));
        ui->btn_confirmar_personaje->setEnabled(true);
    }
}

std::string PantallaPrincipal::mundo_seleccionado() const {
    if (!mundo_personalizado.isEmpty()) {
        return mundo_personalizado.toStdString();
    }
    return MUNDO_ESTANDAR;
}

void PantallaPrincipal::seleccionar_mundo() {
    ListaMundos lista;
    try {
        conexion.enviar_comando(ListarMundos{});
    } catch (const std::exception& e) {
        std::cerr << "Error de conexión al listar mundos: " << e.what() << "\n";
        DialogosMenu::mostrar_mensaje(this, "Se perdio la conexion con el servidor.");
        return;
    }

    bool ok = esperar_respuesta_o_error("listar mundos", [&lista](const EventoServidor& evento) {
        if (std::holds_alternative<ListaMundos>(evento)) {
            lista = std::get<ListaMundos>(evento);
            return true;
        }
        return false;
    });
    if (!ok) {
        return;
    }

    if (lista.mundos.empty()) {
        DialogosMenu::mostrar_mensaje(
            this,
            "El servidor no tiene mundos del editor. Se juega con el Mundo Estandar.");
        return;
    }

    QStringList opciones{MUNDO_ESTANDAR};
    for (const std::string& mundo_servidor : lista.mundos) {
        opciones.append(QString::fromStdString(mundo_servidor));
    }
    int actual = std::max(0, static_cast<int>(opciones.indexOf(mundo_personalizado)));

    std::optional<int> indice_elegido = DialogosMenu::elegir_mundo(this, opciones, actual);
    if (!indice_elegido.has_value()) {
        return;
    }

    QString mundo = opciones.at(*indice_elegido);
    if (mundo == opciones.front()) {
        restablecer_mundo();
        return;
    }

    // El cliente dibuja el mundo con sus propios archivos, como con Assets.
    if (!std::filesystem::is_directory("mundos/" + mundo.toStdString())) {
        DialogosMenu::mostrar_mensaje(
            this,
            "No tenes la carpeta mundos/" + mundo +
                ": la partida se va a jugar con ese mundo pero vas a ver el estandar.");
    }
    mundo_personalizado = mundo;
    ui->label_nombre_mundo_seleccionado->setText(DialogosMenu::normalizar_texto_stardew(mundo));
    ui->label_nombre_mundo_seleccionado->setToolTip(mundo);
    ui->btn_restablecer_mundo->setVisible(true);
}

void PantallaPrincipal::restablecer_mundo() {
    mundo_personalizado.clear();
    ui->label_nombre_mundo_seleccionado->setText(MUNDO_ESTANDAR);
    ui->label_nombre_mundo_seleccionado->setToolTip("");
    ui->btn_restablecer_mundo->setVisible(false);
}

void PantallaPrincipal::configurar_formulario_granja(bool visible) {
    ui->label_3->setVisible(visible);
    ui->input_nombre_granja->setVisible(visible);
    ui->contenedor_lateral_granjas->setVisible(visible);
}

void PantallaPrincipal::preparar_nueva_partida() {
    es_modo_unirse = false;
    codigo_partida_a_unirse.clear();
    configurar_formulario_granja(true);
    ui->btn_confirmar_personaje->setEnabled(true);
    ui->stackedWidget->setCurrentIndex(1);
}

void PantallaPrincipal::preparar_retomar_partida() {
    vaciar_tarjetas_partidas();

    try {
        conexion.enviar_comando(ListarPartidas{});
    } catch (const std::exception& e) {
        std::cerr << "Error de conexión al listar partidas: " << e.what() << "\n";
        DialogosMenu::mostrar_mensaje(this, "Se perdio la conexion con el servidor.");
        return;
    }

    bool ok = esperar_respuesta_o_error("listar partidas", [this](const EventoServidor& evento) {
        if (std::holds_alternative<ListaPartidas>(evento)) {
            llenar_lista_partidas(std::get<ListaPartidas>(evento));
            return true;
        }
        return false;
    });
    if (!ok) {
        return;
    }

    ui->stackedWidget->setCurrentIndex(2);
}

void PantallaPrincipal::vaciar_tarjetas_partidas() {
    codigo_partida_seleccionada.clear();
    for (TarjetaPartida* tarjeta : tarjetas_partidas) {
        ui->layout_tarjetas_partidas->removeWidget(tarjeta);
        tarjeta->hide();
        tarjeta->deleteLater();
    }
    tarjetas_partidas.clear();
    ui->scrollbar_partidas->setVisible(false);
}

void PantallaPrincipal::llenar_lista_partidas(const ListaPartidas& lista) {
    vaciar_tarjetas_partidas();

    if (lista.partidas.empty()) {
        ui->label_sin_partidas->setVisible(true);
        ui->scroll_area_partidas->setVisible(false);
        ui->scrollbar_partidas->setVisible(false);
        return;
    }

    ui->label_sin_partidas->setVisible(false);
    ui->scroll_area_partidas->setVisible(true);

    for (int i = 0; i < static_cast<int>(lista.partidas.size()); ++i) {
        const auto& partida = lista.partidas[i];
        auto* tarjeta =
            new TarjetaPartida(partida, i + 1, compositor_personaje, ui->contenido_scroll_partidas);

        connect(
            tarjeta,
            &TarjetaPartida::partidaSeleccionada,
            this,
            &PantallaPrincipal::seleccionar_partida);
        connect(
            tarjeta,
            &TarjetaPartida::partidaDobleClic,
            this,
            &PantallaPrincipal::ejecutar_partida);
        connect(
            tarjeta,
            &TarjetaPartida::partidaEliminarSolicitada,
            this,
            &PantallaPrincipal::eliminar_partida);

        ui->layout_tarjetas_partidas->addWidget(tarjeta);
        tarjetas_partidas.push_back(tarjeta);
    }

    ui->scrollbar_partidas->setVisible(tarjetas_partidas.size() > MAX_PARTIDAS_VISIBLES_SIN_SCROLL);
}

void PantallaPrincipal::seleccionar_partida(const QString& codigo_partida) {
    codigo_partida_seleccionada = codigo_partida.toStdString();
    actualizar_seleccion_tarjetas();
}

void PantallaPrincipal::actualizar_seleccion_tarjetas() {
    for (const auto& tarjeta : tarjetas_partidas) {
        tarjeta->establecer_seleccionada(
            tarjeta->obtener_codigo_partida() == codigo_partida_seleccionada);
    }
}

void PantallaPrincipal::ejecutar_partida(const QString& codigo_partida) {
    std::string codigo = codigo_partida.trimmed().toStdString();
    if (codigo.empty()) {
        return;
    }

    es_modo_unirse = true;
    try {
        conexion.enviar_comando(RetomarPartida{codigo});
        while (!procesar_evento_ingreso(conexion.esperar_evento())) {
        }
    } catch (const std::exception& e) {
        std::cerr << "Error al retomar la partida: " << e.what() << "\n";
        DialogosMenu::mostrar_mensaje(this, "Se perdio la conexion con el servidor.");
    }
}

void PantallaPrincipal::eliminar_partida(const QString& codigo_partida) {
    std::string codigo = codigo_partida.trimmed().toStdString();
    if (codigo.empty()) {
        return;
    }

    try {
        conexion.enviar_comando(EliminarPartida{codigo});
    } catch (const std::exception& e) {
        std::cerr << "Error de conexión al eliminar la partida: " << e.what() << "\n";
        DialogosMenu::mostrar_mensaje(this, "Se perdio la conexion con el servidor.");
        return;
    }

    esperar_respuesta_o_error("eliminar partida", [this](const EventoServidor& evento) {
        if (std::holds_alternative<ListaPartidas>(evento)) {
            llenar_lista_partidas(std::get<ListaPartidas>(evento));
            return true;
        }
        return false;
    });
}

void PantallaPrincipal::preparar_unirse_partida() {
    std::optional<QString> codigo = DialogosMenu::pedir_codigo_invitacion(this);
    if (!codigo.has_value()) {
        return;
    }

    try {
        conexion.enviar_comando(VerificarCodigoPartida{codigo->toStdString()});
    } catch (const std::exception& e) {
        std::cerr << "Error de conexion al verificar codigo: " << e.what() << "\n";
        DialogosMenu::mostrar_mensaje(this, "Se perdio la conexion con el servidor.");
        return;
    }

    bool ok = esperar_respuesta_o_error("verificar codigo", [](const EventoServidor& evento) {
        return std::holds_alternative<CodigoPartidaDisponible>(evento);
    });
    if (!ok) {
        return;
    }

    es_modo_unirse = true;
    codigo_partida_a_unirse = codigo->toStdString();
    configurar_formulario_granja(false);
    ui->btn_confirmar_personaje->setEnabled(true);
    ui->stackedWidget->setCurrentIndex(1);
}
