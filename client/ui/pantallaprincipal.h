#ifndef PANTALLAPRINCIPAL_H
#define PANTALLAPRINCIPAL_H

#include <QKeyEvent>
#include <QMainWindow>
#include <QPaintEvent>
#include <QPixmap>
#include <QString>
#include <QTimer>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "../configuracion/configuracion_cliente_datos.h"
#include "../red/conexion_con_servidor.h"
#include "botones_menu.h"
#include "compositor_personaje.h"
#include "editor_de_personaje.h"
#include "fondo_animado.h"
#include "tarjeta_partida.h"

namespace Ui {
class PantallaPrincipal;
}

class PantallaPrincipal : public QMainWindow {
    Q_OBJECT

public:
    PantallaPrincipal(
        ConexionConServidor& conexion, EntradaExitosaAPartida& partida_actual,
        ConfiguracionJugador& configuracion_jugador, QWidget* parent = nullptr);
    ~PantallaPrincipal() override;

    std::string mundo_seleccionado() const;

protected:
    void paintEvent(QPaintEvent* evento) override;
    void keyPressEvent(QKeyEvent* evento) override;

private slots:
    void preparar_nueva_partida();
    void preparar_retomar_partida();
    void preparar_unirse_partida();

    void confirmar_personaje();
    void seleccionar_partida(const QString& codigo_partida);
    void ejecutar_partida(const QString& codigo_partida);
    void eliminar_partida(const QString& codigo_partida);
    void actualizar_animacion();
    // Le pide al servidor sus mundos del editor y deja elegir uno.
    void seleccionar_mundo();
    void restablecer_mundo();

private:
    static constexpr const char* RUTA_FUENTE_STARDEW =
        "Assets/Fonts/stardew-valley.ttf/stardew-valley.ttf";
    static constexpr const char* RUTA_FUENTE_DIALOGO = "Assets/fuentes/Stardew_Valley_Dialogue.ttf";
    static constexpr const char* RUTA_LOGO = "Assets/LooseSprites/logo.png";
    static constexpr const char* MUNDO_ESTANDAR = "Mundo Estandar";

    static constexpr int ANCHO_MINIMO_VENTANA = 800;
    static constexpr int ALTO_MINIMO_VENTANA = 600;
    static constexpr int ANCHO_INICIAL_VENTANA = 1024;
    static constexpr int ALTO_INICIAL_VENTANA = 768;
    static constexpr int LIMITE_TAMANO_QT = 16777215;
    static constexpr int ANCHO_LOGO_ESCALADO = 660;
    static constexpr int ALTO_LOGO_ESCALADO = 363;
    static constexpr int ANCHO_MARCO_RETOMAR = 880;
    static constexpr int ALTO_MARCO_RETOMAR = 452;
    static constexpr int ANCHO_SCROLLBAR = 24;
    static constexpr int INTERVALO_ANIMACION_MS = 33;
    static constexpr size_t MAX_PARTIDAS_VISIBLES_SIN_SCROLL = 4;
    static constexpr int PASO_SCROLL_POR_TARJETA = 108;

    std::unique_ptr<Ui::PantallaPrincipal> ui;

    void conectar_senales_menu();
    void configurar_ventana();
    ControlesPersonaje recopilar_controles_personaje() const;
    void volver_al_menu();
    void vaciar_tarjetas_partidas();
    void actualizar_seleccion_tarjetas();
    void configurar_formulario_granja(bool visible);
    void llenar_lista_partidas(const ListaPartidas& lista);
    bool procesar_evento_ingreso(const EventoServidor& evento);
    bool esperar_respuesta_o_error(
        const char* contexto_error,
        const std::function<bool(const EventoServidor&)>& manejar_evento);
    QString describir_error(const ErrorServidor& error) const;

    static const std::unordered_map<CodigoError, QString>& obtener_mensajes_error();

    ConexionConServidor& conexion;
    EntradaExitosaAPartida& partida_actual;
    bool es_modo_unirse = false;
    std::string codigo_partida_a_unirse;
    std::string codigo_partida_seleccionada;
    // Propiedad de ui->contenido_scroll_partidas via parent-child de Qt.
    std::vector<TarjetaPartida*> tarjetas_partidas;
    ConfiguracionJugador& configuracion_jugador;
    CompositorPersonaje compositor_personaje;
    EditorDePersonaje editor_personaje;
    QString mundo_personalizado;  // nombre de un mundo del servidor, vacío para el estándar

    FondoAnimado fondo_animado;
    BotonesMenu botones_menu;
    QPixmap logo_original;
    QPixmap logo_escalado;
    QTimer temporizador_animacion;
    float tiempo_animacion = 0.0f;
};

#endif  // PANTALLAPRINCIPAL_H
