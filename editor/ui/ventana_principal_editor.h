#ifndef VENTANA_PRINCIPAL_EDITOR_H
#define VENTANA_PRINCIPAL_EDITOR_H

#include <QAction>
#include <QCloseEvent>
#include <QComboBox>
#include <QDockWidget>
#include <QLabel>
#include <QMainWindow>
#include <QScrollArea>
#include <QString>
#include <string>

#include "catalogo_de_terrenos.h"
#include "definicion_de_mundo.h"
#include "historial_de_mundo.h"
#include "lienzo_de_edicion.h"
#include "paleta_de_herramientas.h"
#include "panel_de_validacion.h"

class VentanaPrincipalEditor : public QMainWindow {
    Q_OBJECT

private:
    DefinicionDeMundo mundo_actual;
    HistorialDeMundo historial;
    std::string ruta_archivo_actual;
    bool hay_cambios_sin_guardar;

    QAction* accion_deshacer;
    QAction* accion_rehacer;
    LienzoDeEdicion* lienzo;
    PaletaDeHerramientas* paleta;
    PanelDeValidacion* panel_validacion;
    QDockWidget* dock_paleta;
    QDockWidget* dock_validacion;
    QScrollArea* area_desplazamiento;
    QComboBox* combo_sectores;
    QLabel* etiqueta_coordenadas;
    QLabel* etiqueta_nombre_mundo;
    QLabel* etiqueta_dimensiones;
    QLabel* etiqueta_zoom;

    static SectorActual sector_desde_indice(int indice);
    static bool es_nombre_carpeta_mundo_valido(const std::string& nombre);

    void inicializar_interfaz();
    void inicializar_menu();
    void inicializar_barra_de_herramientas();
    void inicializar_barra_de_estado();
    void conectar_senales();
    void actualizar_sector_en_pantalla();
    void refrescar_mapa_en_lienzo();
    void actualizar_etiqueta_dimensiones();
    void actualizar_etiqueta_nombre_mundo();
    void actualizar_etiqueta_zoom();
    void ajustar_ancho_paneles();
    void ajustar_zoom(int delta_px);
    void marcar_cambios_sin_guardar();
    void registrar_estado_en_historial();
    void actualizar_acciones_historial();
    void aplicar_cambio_de_historial(bool aplicado, const QString& mensaje_estado);
    void establecer_mundo_cargado(
        DefinicionDeMundo mundo, const std::string& ruta, const QString& mensaje_estado);
    bool confirmar_descartar_cambios_si_es_necesario();
    bool validar_antes_de_guardar();
    bool guardar_en_ruta(const std::string& ruta_destino, const std::string& nombre_mundo);
    MapaEditable* obtener_mapa_activo();

protected:
    void closeEvent(QCloseEvent* evento) override;

private slots:
    void nuevo_mundo();
    void abrir_mundo();
    void guardar_mundo();
    void guardar_mundo_como();
    void deshacer();
    void rehacer();
    void cambiar_sector(int indice);
    void aumentar_zoom();
    void disminuir_zoom();
    void actualizar_coordenadas(int columna, int fila);
    void ejecutar_validacion();
    void abrir_dialogo_redimensionar();
    void generar_perimetro_sector_activo();

public:
    explicit VentanaPrincipalEditor(QWidget* padre = nullptr);
    ~VentanaPrincipalEditor() override;
};

#endif  // VENTANA_PRINCIPAL_EDITOR_H
