#include "ventana_principal_editor.h"

#include <QAbstractButton>
#include <QAction>
#include <QComboBox>
#include <QDialog>
#include <QDir>
#include <QDockWidget>
#include <QFileDialog>
#include <QInputDialog>
#include <QLabel>
#include <QLayout>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QShortcut>
#include <QSignalBlocker>
#include <QStatusBar>
#include <QString>
#include <QToolBar>
#include <cstddef>
#include <exception>
#include <filesystem>
#include <map>
#include <string>
#include <utility>

#include "cargador_de_mundo_tmx.h"
#include "catalogo_de_terrenos.h"
#include "definicion_de_mundo.h"
#include "dialogo_redimensionar_sector.h"
#include "exportador_de_mundo_tmx.h"
#include "mapa_editable.h"
#include "tipo_entidad.h"
#include "tipo_herramienta_editor.h"
#include "validador_de_mundo.h"

static constexpr int DURACION_MENSAJE_ESTADO_MS = 2000;
static constexpr int MARGEN_ANCHO_PANEL_PX = 16;
static constexpr int PASO_ZOOM_PX = 4;
static constexpr int TAMANO_CASILLA_BASE_ZOOM_PX = 28;
static constexpr int INDICE_SECTOR_GRANJA = 0;
static constexpr int INDICE_SECTOR_PUEBLO = 1;
static constexpr int INDICE_SECTOR_MERCADO = 2;
static constexpr int INDICE_PRIMER_NIVEL_MAZMORRA = 3;

VentanaPrincipalEditor::VentanaPrincipalEditor(QWidget* padre)
    : QMainWindow(padre),
      mundo_actual(DefinicionDeMundo::crear_mundo_por_defecto("Mundo Inicial")),
      historial(mundo_actual),
      ruta_archivo_actual(""),
      hay_cambios_sin_guardar(false),
      accion_deshacer(nullptr),
      accion_rehacer(nullptr),
      lienzo(nullptr),
      paleta(nullptr),
      panel_validacion(nullptr),
      dock_paleta(nullptr),
      dock_validacion(nullptr),
      area_desplazamiento(nullptr),
      combo_sectores(nullptr),
      etiqueta_coordenadas(nullptr),
      etiqueta_nombre_mundo(nullptr),
      etiqueta_dimensiones(nullptr),
      etiqueta_zoom(nullptr) {
    setWindowTitle("Stardew Valley - Editor de Mapas y Mundos");
    setMinimumSize(960, 600);

    inicializar_interfaz();
    inicializar_menu();
    inicializar_barra_de_herramientas();
    inicializar_barra_de_estado();
    conectar_senales();

    actualizar_sector_en_pantalla();
    ejecutar_validacion();
}

VentanaPrincipalEditor::~VentanaPrincipalEditor() {
    if (lienzo != nullptr) {
        lienzo->establecer_mapa(nullptr, SectorActual::GRANJA);
    }
}

SectorActual VentanaPrincipalEditor::sector_desde_indice(int indice) {
    static const std::map<int, SectorActual> SECTORES_POR_INDICE = {
        {INDICE_SECTOR_GRANJA, SectorActual::GRANJA},
        {INDICE_SECTOR_PUEBLO, SectorActual::PUEBLO},
        {INDICE_SECTOR_MERCADO, SectorActual::MERCADO},
    };
    auto iterador = SECTORES_POR_INDICE.find(indice);
    if (iterador != SECTORES_POR_INDICE.end()) {
        return iterador->second;
    }
    return SectorActual::CAVERNA;
}

bool VentanaPrincipalEditor::es_nombre_carpeta_mundo_valido(const std::string& nombre) {
    if (nombre.empty() || nombre == "." || nombre == "..") {
        return false;
    }
    if (nombre.find('/') != std::string::npos || nombre.find('\\') != std::string::npos) {
        return false;
    }
    std::filesystem::path ruta(nombre);
    return !ruta.is_absolute() && ruta.filename().string() == nombre;
}

void VentanaPrincipalEditor::inicializar_interfaz() {
    lienzo = new LienzoDeEdicion(this);

    area_desplazamiento = new QScrollArea(this);
    area_desplazamiento->setObjectName("area_desplazamiento");
    area_desplazamiento->setWidget(lienzo);
    area_desplazamiento->setWidgetResizable(false);
    area_desplazamiento->setAlignment(Qt::AlignCenter);
    setCentralWidget(area_desplazamiento);

    // Dock lateral izquierdo: Paleta de Herramientas
    dock_paleta = new QDockWidget("Paleta de Herramientas", this);
    dock_paleta->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    paleta = new PaletaDeHerramientas(dock_paleta);
    dock_paleta->setWidget(paleta);
    addDockWidget(Qt::LeftDockWidgetArea, dock_paleta);

    // Dock lateral derecho: Panel de Validación
    dock_validacion = new QDockWidget("Panel de Validación", this);
    dock_validacion->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    panel_validacion = new PanelDeValidacion(dock_validacion);
    dock_validacion->setWidget(panel_validacion);
    addDockWidget(Qt::RightDockWidgetArea, dock_validacion);
}

void VentanaPrincipalEditor::inicializar_menu() {
    QMenuBar* barra_menu = menuBar();

    QMenu* menu_archivo = barra_menu->addMenu("&Archivo");
    QAction* accion_nuevo = menu_archivo->addAction("&Nuevo Mundo");
    accion_nuevo->setShortcut(QKeySequence::New);
    connect(accion_nuevo, &QAction::triggered, this, &VentanaPrincipalEditor::nuevo_mundo);

    QAction* accion_abrir = menu_archivo->addAction("&Abrir Mundo...");
    accion_abrir->setShortcut(QKeySequence::Open);
    connect(accion_abrir, &QAction::triggered, this, &VentanaPrincipalEditor::abrir_mundo);

    QAction* accion_guardar = menu_archivo->addAction("&Guardar Mundo");
    accion_guardar->setShortcut(QKeySequence::Save);
    connect(accion_guardar, &QAction::triggered, this, &VentanaPrincipalEditor::guardar_mundo);

    QAction* accion_guardar_como = menu_archivo->addAction("Guardar Mundo &Como...");
    accion_guardar_como->setShortcut(QKeySequence::SaveAs);
    connect(
        accion_guardar_como,
        &QAction::triggered,
        this,
        &VentanaPrincipalEditor::guardar_mundo_como);

    menu_archivo->addSeparator();
    QAction* accion_salir = menu_archivo->addAction("&Salir");
    accion_salir->setShortcut(QKeySequence::Quit);
    connect(accion_salir, &QAction::triggered, this, &QWidget::close);

    QMenu* menu_editar = barra_menu->addMenu("&Editar");
    accion_deshacer = menu_editar->addAction("&Deshacer");
    accion_deshacer->setShortcut(QKeySequence::Undo);
    accion_deshacer->setEnabled(false);
    connect(accion_deshacer, &QAction::triggered, this, &VentanaPrincipalEditor::deshacer);

    accion_rehacer = menu_editar->addAction("&Rehacer");
    accion_rehacer->setShortcut(QKeySequence::Redo);
    accion_rehacer->setEnabled(false);
    connect(accion_rehacer, &QAction::triggered, this, &VentanaPrincipalEditor::rehacer);

    QMenu* menu_ver = barra_menu->addMenu("&Ver");
    QAction* accion_zoom_in = menu_ver->addAction("Acercar Zoom (+)");
    accion_zoom_in->setShortcut(QKeySequence::ZoomIn);
    connect(accion_zoom_in, &QAction::triggered, this, &VentanaPrincipalEditor::aumentar_zoom);

    QAction* accion_zoom_out = menu_ver->addAction("Alejar Zoom (-)");
    accion_zoom_out->setShortcut(QKeySequence::ZoomOut);
    connect(accion_zoom_out, &QAction::triggered, this, &VentanaPrincipalEditor::disminuir_zoom);

    QMenu* menu_herramientas = barra_menu->addMenu("&Herramientas");
    QAction* accion_redimensionar = menu_herramientas->addAction("&Redimensionar Sector...");
    accion_redimensionar->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_R));
    connect(
        accion_redimensionar,
        &QAction::triggered,
        this,
        &VentanaPrincipalEditor::abrir_dialogo_redimensionar);
}

void VentanaPrincipalEditor::inicializar_barra_de_herramientas() {
    QToolBar* barra = addToolBar("Herramientas Principales");
    barra->setMovable(false);

    etiqueta_nombre_mundo = new QLabel(barra);
    etiqueta_nombre_mundo->setObjectName("etiqueta_nombre_mundo");
    actualizar_etiqueta_nombre_mundo();
    barra->addWidget(etiqueta_nombre_mundo);

    barra->addSeparator();

    QLabel* etiqueta_sector = new QLabel(" Sector Activo: ", barra);
    barra->addWidget(etiqueta_sector);

    combo_sectores = new QComboBox(barra);
    combo_sectores->addItem("Granja");
    combo_sectores->addItem("Pueblo");
    combo_sectores->addItem("Mercado");
    size_t cantidad_niveles = mundo_actual.obtener_cantidad_de_niveles_mazmorra();
    for (size_t nivel = 1; nivel <= cantidad_niveles; ++nivel) {
        combo_sectores->addItem(QString("Caverna - Nivel %1").arg(nivel));
    }
    connect(
        combo_sectores,
        QOverload<int>::of(&QComboBox::currentIndexChanged),
        this,
        &VentanaPrincipalEditor::cambiar_sector);
    barra->addWidget(combo_sectores);

    barra->addSeparator();

    etiqueta_dimensiones = new QLabel(" Dimensiones: <b>35 x 35</b> ", barra);
    etiqueta_dimensiones->setObjectName("etiqueta_dimensiones");
    barra->addWidget(etiqueta_dimensiones);

    QPushButton* boton_redimensionar = new QPushButton("Cambiar Tamaño...", barra);
    boton_redimensionar->setObjectName("boton_redimensionar");
    connect(
        boton_redimensionar,
        &QPushButton::clicked,
        this,
        &VentanaPrincipalEditor::abrir_dialogo_redimensionar);
    barra->addWidget(boton_redimensionar);

    barra->addSeparator();

    QPushButton* boton_zoom_menos = new QPushButton(" - ", barra);
    connect(boton_zoom_menos, &QPushButton::clicked, this, &VentanaPrincipalEditor::disminuir_zoom);
    barra->addWidget(boton_zoom_menos);

    etiqueta_zoom = new QLabel("100%", barra);
    etiqueta_zoom->setAlignment(Qt::AlignCenter);
    etiqueta_zoom->setMinimumWidth(44);
    barra->addWidget(etiqueta_zoom);

    QPushButton* boton_zoom_mas = new QPushButton(" + ", barra);
    connect(boton_zoom_mas, &QPushButton::clicked, this, &VentanaPrincipalEditor::aumentar_zoom);
    barra->addWidget(boton_zoom_mas);

    barra->addSeparator();

    QPushButton* boton_guardar_rapido = new QPushButton("Guardar", barra);
    boton_guardar_rapido->setObjectName("boton_guardar_rapido");
    connect(
        boton_guardar_rapido,
        &QPushButton::clicked,
        this,
        &VentanaPrincipalEditor::guardar_mundo);
    barra->addWidget(boton_guardar_rapido);

    QPushButton* boton_guardar_como = new QPushButton("Guardar como...", barra);
    connect(
        boton_guardar_como,
        &QPushButton::clicked,
        this,
        &VentanaPrincipalEditor::guardar_mundo_como);
    barra->addWidget(boton_guardar_como);
}

void VentanaPrincipalEditor::inicializar_barra_de_estado() {
    QStatusBar* barra_estado = statusBar();
    etiqueta_coordenadas = new QLabel("Columna: 0 | Fila: 0", barra_estado);
    barra_estado->addPermanentWidget(etiqueta_coordenadas);
    barra_estado->showMessage("Listo para editar el mundo.", 3000);
}

void VentanaPrincipalEditor::conectar_senales() {
    connect(
        lienzo,
        &LienzoDeEdicion::casilla_apuntada,
        this,
        &VentanaPrincipalEditor::actualizar_coordenadas);
    connect(lienzo, &LienzoDeEdicion::mapa_modificado, this, [this]() {
        marcar_cambios_sin_guardar();
        if (!lienzo->esta_pintando_con_mouse()) {
            registrar_estado_en_historial();
        }
        ejecutar_validacion();
    });
    connect(lienzo, &LienzoDeEdicion::trazo_finalizado, this, [this]() {
        registrar_estado_en_historial();
    });
    connect(
        lienzo,
        &LienzoDeEdicion::mapa_expandido,
        this,
        [this](int columnas_izquierda, int filas_arriba) {
            int paso = lienzo->obtener_tamano_casilla();
            if (columnas_izquierda > 0 && area_desplazamiento->horizontalScrollBar() != nullptr) {
                QScrollBar* barra_horizontal = area_desplazamiento->horizontalScrollBar();
                barra_horizontal->setValue(barra_horizontal->value() + columnas_izquierda * paso);
            }
            if (filas_arriba > 0 && area_desplazamiento->verticalScrollBar() != nullptr) {
                QScrollBar* barra_vertical = area_desplazamiento->verticalScrollBar();
                barra_vertical->setValue(barra_vertical->value() + filas_arriba * paso);
            }
            actualizar_etiqueta_dimensiones();
        });
    connect(lienzo, &LienzoDeEdicion::entidad_seleccionada_cambio, this, [this](int id) {
        panel_validacion->habilitar_boton_eliminar(id >= 0);
    });

    connect(paleta, &PaletaDeHerramientas::modo_cambiado, this, [this](ModoEditor modo) {
        lienzo->establecer_modo(modo);
        panel_validacion->desmarcar_entidades();
    });
    connect(
        paleta,
        &PaletaDeHerramientas::tile_seleccionado,
        lienzo,
        &LienzoDeEdicion::establecer_tile);
    connect(
        paleta,
        &PaletaDeHerramientas::estampa_seleccionada,
        lienzo,
        &LienzoDeEdicion::establecer_estampa_a_colocar);
    connect(
        paleta,
        &PaletaDeHerramientas::generar_perimetro_solicitado,
        this,
        &VentanaPrincipalEditor::generar_perimetro_sector_activo);
    connect(panel_validacion, &PanelDeValidacion::entidad_cambiada, this, [this](TipoEntidad tipo) {
        lienzo->establecer_entidad_a_colocar(tipo);
        lienzo->establecer_modo(ModoEditor::COLOCAR_ENTIDAD);
        paleta->desmarcar_todo();
    });
    connect(
        panel_validacion,
        &PanelDeValidacion::eliminar_solicitado,
        lienzo,
        &LienzoDeEdicion::eliminar_entidad_seleccionada);
    connect(panel_validacion, &PanelDeValidacion::sector_solicitado, this, [this](int indice) {
        if (indice >= 0 && indice < combo_sectores->count()) {
            combo_sectores->setCurrentIndex(indice);
        }
    });

    QShortcut* atajo_rotar = new QShortcut(QKeySequence(Qt::Key_R), this);
    connect(atajo_rotar, &QShortcut::activated, lienzo, &LienzoDeEdicion::rotar_elemento_actual);

    connect(
        lienzo,
        &LienzoDeEdicion::estampa_rotada,
        paleta,
        &PaletaDeHerramientas::sincronizar_rotacion_estampa);
    connect(
        lienzo,
        &LienzoDeEdicion::tile_rotado,
        paleta,
        &PaletaDeHerramientas::sincronizar_rotacion_tile);
}

void VentanaPrincipalEditor::refrescar_mapa_en_lienzo() {
    MapaEditable* mapa = obtener_mapa_activo();
    if (mapa == nullptr) {
        return;
    }
    SectorActual sector = sector_desde_indice(combo_sectores->currentIndex());
    lienzo->establecer_mapa(mapa, sector);
    actualizar_etiqueta_dimensiones();
}

void VentanaPrincipalEditor::actualizar_sector_en_pantalla() {
    MapaEditable* mapa = obtener_mapa_activo();
    if (mapa == nullptr) {
        return;
    }
    SectorActual sector = sector_desde_indice(combo_sectores->currentIndex());
    lienzo->establecer_mapa(mapa, sector);
    paleta->actualizar_sector(sector);
    panel_validacion->actualizar_sector(sector);
    actualizar_etiqueta_dimensiones();
    ajustar_ancho_paneles();
}

void VentanaPrincipalEditor::ajustar_ancho_paneles() {
    if (paleta == nullptr || panel_validacion == nullptr || dock_paleta == nullptr ||
        dock_validacion == nullptr) {
        return;
    }
    if (paleta->layout() != nullptr) {
        paleta->layout()->activate();
    }
    if (panel_validacion->layout() != nullptr) {
        panel_validacion->layout()->activate();
    }
    int ancho_paleta = paleta->sizeHint().width() + MARGEN_ANCHO_PANEL_PX;
    int ancho_validacion = panel_validacion->sizeHint().width() + MARGEN_ANCHO_PANEL_PX;
    resizeDocks({dock_paleta, dock_validacion}, {ancho_paleta, ancho_validacion}, Qt::Horizontal);
}

void VentanaPrincipalEditor::establecer_mundo_cargado(
    DefinicionDeMundo mundo, const std::string& ruta, const QString& mensaje_estado) {
    mundo_actual = std::move(mundo);
    ruta_archivo_actual = ruta;
    hay_cambios_sin_guardar = false;
    historial.reiniciar(mundo_actual);
    actualizar_acciones_historial();
    actualizar_etiqueta_nombre_mundo();
    {
        QSignalBlocker bloqueador(combo_sectores);
        combo_sectores->setCurrentIndex(INDICE_SECTOR_GRANJA);
    }
    actualizar_sector_en_pantalla();
    ejecutar_validacion();
    statusBar()->showMessage(mensaje_estado, 3000);
}

void VentanaPrincipalEditor::nuevo_mundo() {
    if (!confirmar_descartar_cambios_si_es_necesario()) {
        return;
    }
    establecer_mundo_cargado(
        DefinicionDeMundo::crear_mundo_por_defecto("Nuevo Mundo"),
        "",
        "Nuevo mundo creado.");
}

void VentanaPrincipalEditor::abrir_mundo() {
    if (!confirmar_descartar_cambios_si_es_necesario()) {
        return;
    }
    try {
        std::filesystem::create_directories("mundos");
    } catch (const std::exception& error) {
        QMessageBox::critical(this, "Error al Cargar Mundo", QString::fromStdString(error.what()));
        return;
    }

    QString directorio_mundos = QDir::current().absoluteFilePath("mundos");
    QString ruta_directorio = QFileDialog::getExistingDirectory(
        this,
        "Seleccionar Carpeta de Mundo TMX",
        directorio_mundos,
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);

    if (ruta_directorio.isEmpty()) {
        return;
    }
    try {
        std::string ruta = ruta_directorio.toStdString();
        establecer_mundo_cargado(
            CargadorDeMundoTMX::cargar_mundo(ruta),
            ruta,
            "Mundo TMX cargado exitosamente.");
    } catch (const std::exception& error) {
        QMessageBox::critical(this, "Error al Cargar Mundo", QString::fromStdString(error.what()));
    }
}

bool VentanaPrincipalEditor::guardar_en_ruta(
    const std::string& ruta_destino, const std::string& nombre_mundo) {
    std::string nombre_anterior = mundo_actual.obtener_nombre();
    mundo_actual.establecer_nombre(nombre_mundo);
    try {
        ExportadorDeMundoTMX::exportar_mundo_completo(ruta_destino, mundo_actual);
        ruta_archivo_actual = ruta_destino;
        hay_cambios_sin_guardar = false;
        actualizar_etiqueta_nombre_mundo();
        statusBar()->showMessage(
            QString("Mundo guardado en %1").arg(QString::fromStdString(ruta_archivo_actual)),
            4000);
        return true;
    } catch (const std::exception& error) {
        mundo_actual.establecer_nombre(nombre_anterior);
        QMessageBox::critical(this, "Error al Guardar Mundo", QString::fromStdString(error.what()));
        return false;
    }
}

void VentanaPrincipalEditor::guardar_mundo() {
    if (!validar_antes_de_guardar()) {
        return;
    }
    if (ruta_archivo_actual.empty()) {
        guardar_mundo_como();
        return;
    }
    guardar_en_ruta(ruta_archivo_actual, mundo_actual.obtener_nombre());
}

void VentanaPrincipalEditor::guardar_mundo_como() {
    if (!validar_antes_de_guardar()) {
        return;
    }
    try {
        std::filesystem::create_directories("mundos");
    } catch (const std::exception& error) {
        QMessageBox::critical(this, "Error al Guardar Mundo", QString::fromStdString(error.what()));
        return;
    }

    QString nombre_sugerido = QString::fromStdString(mundo_actual.obtener_nombre());
    QInputDialog dialogo(this);
    dialogo.setWindowTitle("Guardar Mundo TMX");
    dialogo.setLabelText("Nombre de la carpeta del mundo (dentro de mundos/):");
    dialogo.setTextValue(nombre_sugerido);
    dialogo.setOkButtonText("Aceptar");
    dialogo.setCancelButtonText("Cancelar");

    if (dialogo.exec() == QDialog::Accepted) {
        std::string nombre_carpeta_limpio = dialogo.textValue().trimmed().toStdString();
        if (!es_nombre_carpeta_mundo_valido(nombre_carpeta_limpio)) {
            QMessageBox::warning(
                this,
                "Nombre Inválido",
                "Ingresá un nombre de carpeta válido sin '/', '\\' ni '..'.");
            return;
        }
        std::filesystem::path ruta_destino =
            std::filesystem::path("mundos") / nombre_carpeta_limpio;
        guardar_en_ruta(ruta_destino.string(), nombre_carpeta_limpio);
    }
}

void VentanaPrincipalEditor::actualizar_etiqueta_nombre_mundo() {
    QString nombre = QString::fromStdString(mundo_actual.obtener_nombre());
    if (ruta_archivo_actual.empty()) {
        etiqueta_nombre_mundo->setText(QString("Mundo: <b>%1 (sin guardar)</b>").arg(nombre));
        return;
    }
    etiqueta_nombre_mundo->setText(QString("Mundo: <b>%1</b>").arg(nombre));
}

void VentanaPrincipalEditor::marcar_cambios_sin_guardar() {
    hay_cambios_sin_guardar = true;
}

void VentanaPrincipalEditor::registrar_estado_en_historial() {
    historial.registrar(mundo_actual);
    actualizar_acciones_historial();
}

void VentanaPrincipalEditor::actualizar_acciones_historial() {
    if (accion_deshacer != nullptr) {
        accion_deshacer->setEnabled(historial.puede_deshacer());
    }
    if (accion_rehacer != nullptr) {
        accion_rehacer->setEnabled(historial.puede_rehacer());
    }
}

void VentanaPrincipalEditor::aplicar_cambio_de_historial(
    bool aplicado, const QString& mensaje_estado) {
    if (!aplicado) {
        return;
    }
    marcar_cambios_sin_guardar();
    refrescar_mapa_en_lienzo();
    ejecutar_validacion();
    actualizar_acciones_historial();
    statusBar()->showMessage(mensaje_estado, DURACION_MENSAJE_ESTADO_MS);
}

void VentanaPrincipalEditor::deshacer() {
    aplicar_cambio_de_historial(historial.deshacer(mundo_actual), "Acción deshecha.");
}

void VentanaPrincipalEditor::rehacer() {
    aplicar_cambio_de_historial(historial.rehacer(mundo_actual), "Acción rehecha.");
}

bool VentanaPrincipalEditor::confirmar_descartar_cambios_si_es_necesario() {
    if (!hay_cambios_sin_guardar) {
        return true;
    }
    QMessageBox dialogo(this);
    dialogo.setIcon(QMessageBox::Question);
    dialogo.setWindowTitle("Cambios sin guardar");
    dialogo.setText(
        "Hay cambios sin guardar en el mundo actual. ¿Querés guardarlos antes de continuar?");
    QPushButton* boton_guardar = dialogo.addButton("Guardar", QMessageBox::AcceptRole);
    QPushButton* boton_descartar = dialogo.addButton("Descartar", QMessageBox::DestructiveRole);
    QPushButton* boton_cancelar = dialogo.addButton("Cancelar", QMessageBox::RejectRole);
    dialogo.setDefaultButton(boton_guardar);
    dialogo.exec();

    QAbstractButton* boton_presionado = dialogo.clickedButton();
    if (boton_presionado == nullptr || boton_presionado == boton_cancelar) {
        return false;
    }
    if (boton_presionado == boton_descartar) {
        return true;
    }
    guardar_mundo();
    return !hay_cambios_sin_guardar;
}

void VentanaPrincipalEditor::closeEvent(QCloseEvent* evento) {
    if (!confirmar_descartar_cambios_si_es_necesario()) {
        evento->ignore();
        return;
    }
    evento->accept();
}

bool VentanaPrincipalEditor::validar_antes_de_guardar() {
    ResultadoValidacion resultado = ValidadorDeMundo::validar(mundo_actual);
    panel_validacion->actualizar_resultado(resultado);
    if (resultado.es_valido) {
        return true;
    }
    QString detalle_errores = "No se puede guardar un mundo inválido.\n\nErrores encontrados:";
    for (const ErrorValidacion& error : resultado.errores) {
        detalle_errores += QString("\n- %1").arg(QString::fromStdString(error.mensaje));
    }
    QMessageBox::warning(this, "Mundo Inválido", detalle_errores);
    return false;
}

void VentanaPrincipalEditor::cambiar_sector(int indice) {
    (void)indice;
    actualizar_sector_en_pantalla();
}

void VentanaPrincipalEditor::ajustar_zoom(int delta_px) {
    int tamano = lienzo->obtener_tamano_casilla();
    lienzo->establecer_tamano_casilla(tamano + delta_px);
    actualizar_etiqueta_zoom();
}

void VentanaPrincipalEditor::aumentar_zoom() {
    ajustar_zoom(PASO_ZOOM_PX);
}

void VentanaPrincipalEditor::disminuir_zoom() {
    ajustar_zoom(-PASO_ZOOM_PX);
}

void VentanaPrincipalEditor::actualizar_etiqueta_zoom() {
    if (etiqueta_zoom != nullptr && lienzo != nullptr) {
        int porcentaje = (lienzo->obtener_tamano_casilla() * 100) / TAMANO_CASILLA_BASE_ZOOM_PX;
        etiqueta_zoom->setText(QString("%1%").arg(porcentaje));
    }
}

void VentanaPrincipalEditor::actualizar_coordenadas(int columna, int fila) {
    etiqueta_coordenadas->setText(QString("Columna: %1 | Fila: %2").arg(columna).arg(fila));
}

void VentanaPrincipalEditor::ejecutar_validacion() {
    ResultadoValidacion resultado = ValidadorDeMundo::validar(mundo_actual);
    panel_validacion->actualizar_resultado(resultado);
}

MapaEditable* VentanaPrincipalEditor::obtener_mapa_activo() {
    int indice = combo_sectores->currentIndex();
    if (indice == INDICE_SECTOR_GRANJA) {
        return &mundo_actual.obtener_sector_granja_modificable();
    }
    if (indice == INDICE_SECTOR_PUEBLO) {
        return &mundo_actual.obtener_sector_pueblo_modificable();
    }
    if (indice == INDICE_SECTOR_MERCADO) {
        return &mundo_actual.obtener_sector_mercado_modificable();
    }
    if (indice >= INDICE_PRIMER_NIVEL_MAZMORRA) {
        size_t indice_mazmorra = static_cast<size_t>(indice - INDICE_PRIMER_NIVEL_MAZMORRA);
        if (indice_mazmorra < mundo_actual.obtener_cantidad_de_niveles_mazmorra()) {
            return &mundo_actual.obtener_nivel_mazmorra_modificable(indice_mazmorra);
        }
    }
    return nullptr;
}

void VentanaPrincipalEditor::actualizar_etiqueta_dimensiones() {
    MapaEditable* mapa = obtener_mapa_activo();
    if (mapa != nullptr && etiqueta_dimensiones != nullptr) {
        etiqueta_dimensiones->setText(QString(" Dimensiones: <b>%1 x %2</b> ")
                                          .arg(mapa->obtener_cantidad_de_columnas())
                                          .arg(mapa->obtener_cantidad_de_filas()));
    }
}

void VentanaPrincipalEditor::abrir_dialogo_redimensionar() {
    MapaEditable* mapa_actual_sector = obtener_mapa_activo();
    if (mapa_actual_sector == nullptr) {
        return;
    }

    DialogoRedimensionarSector dialogo(*mapa_actual_sector, combo_sectores->currentText(), this);
    if (dialogo.exec() != QDialog::Accepted) {
        return;
    }

    int nuevas_columnas = dialogo.columnas_totales();
    int nuevas_filas = dialogo.filas_totales();
    if (nuevas_columnas == mapa_actual_sector->obtener_cantidad_de_columnas() &&
        nuevas_filas == mapa_actual_sector->obtener_cantidad_de_filas()) {
        return;
    }

    mapa_actual_sector->redimensionar_sector(nuevas_columnas, nuevas_filas);
    lienzo->actualizar_tamano_del_lienzo();
    lienzo->update();
    actualizar_etiqueta_dimensiones();
    marcar_cambios_sin_guardar();
    registrar_estado_en_historial();
    ejecutar_validacion();
    statusBar()->showMessage(
        QString("Dimensiones actualizadas a %1 x %2 casillas.")
            .arg(nuevas_columnas)
            .arg(nuevas_filas),
        4000);
}

void VentanaPrincipalEditor::generar_perimetro_sector_activo() {
    MapaEditable* mapa_actual_sector = obtener_mapa_activo();
    if (mapa_actual_sector == nullptr) {
        return;
    }

    mapa_actual_sector->regenerar_perimetro();
    if (mapa_actual_sector->obtener_sector() == SectorActual::CAVERNA) {
        lienzo->actualizar_tamano_del_lienzo();
        actualizar_etiqueta_dimensiones();
    }
    lienzo->update();
    marcar_cambios_sin_guardar();
    registrar_estado_en_historial();
    ejecutar_validacion();

    static const std::map<SectorActual, QString> MENSAJES_POR_SECTOR = {
        {SectorActual::GRANJA, "Perímetro de acantilados generado con éxito."},
        {SectorActual::PUEBLO, "Perímetro de vallas urbanas generado con éxito."},
        {SectorActual::MERCADO, "Perímetro del mercado restaurado con éxito."},
        {SectorActual::CAVERNA, "Muros de mina generados con éxito."},
    };
    auto iterador = MENSAJES_POR_SECTOR.find(mapa_actual_sector->obtener_sector());
    if (iterador != MENSAJES_POR_SECTOR.end()) {
        statusBar()->showMessage(iterador->second, 3000);
    }
}
