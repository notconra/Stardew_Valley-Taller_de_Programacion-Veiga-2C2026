#ifndef EDITOR_DE_PERSONAJE_H
#define EDITOR_DE_PERSONAJE_H

#include <QLabel>
#include <QObject>
#include <QPushButton>
#include <QSlider>
#include <random>

#include "../configuracion/configuracion_cliente_datos.h"
#include "compositor_personaje.h"

struct SelectorCiclicoPersonaje {
    QPushButton* boton_anterior = nullptr;
    QPushButton* boton_siguiente = nullptr;
    QLabel* etiqueta_valor = nullptr;
};

struct GrupoSlidersColor {
    QSlider* slider_matiz = nullptr;
    QSlider* slider_saturacion = nullptr;
    QSlider* slider_luminosidad = nullptr;
    QLabel* etiqueta_matiz = nullptr;
    QLabel* etiqueta_saturacion = nullptr;
    QLabel* etiqueta_luminosidad = nullptr;
};

struct ControlesPersonaje {
    QPushButton* boton_randomizar = nullptr;
    QPushButton* boton_genero_masculino = nullptr;
    QPushButton* boton_genero_femenino = nullptr;
    QLabel* etiqueta_previsualizacion = nullptr;
    SelectorCiclicoPersonaje piel;
    SelectorCiclicoPersonaje sombrero;
    SelectorCiclicoPersonaje pelo;
    SelectorCiclicoPersonaje remera;
    SelectorCiclicoPersonaje pantalon;
    GrupoSlidersColor color_ojos;
    GrupoSlidersColor color_pelo;
    GrupoSlidersColor color_pantalon;
};

class EditorDePersonaje {
private:
    static constexpr const char* RUTA_CUERPO_MASCULINO = "Assets/Characters/Farmer/farmer_base.png";
    static constexpr const char* RUTA_CUERPO_FEMENINO =
        "Assets/Characters/Farmer/farmer_girl_base.png";
    static constexpr const char* RUTA_PANTALON_DEFECTO = "Assets/Characters/Farmer/pants.png";
    static constexpr const char* RUTA_PELO_DEFECTO = "Assets/Characters/Farmer/hairstyles.png";
    static constexpr const char* RUTA_SOMBRERO_DEFECTO = "Assets/Characters/Farmer/hats.png";
    static constexpr const char* RUTA_REMERA_DEFECTO = "Assets/Characters/Farmer/shirts.png";

    static constexpr int CANTIDAD_PIELES = 24;
    static constexpr int CANTIDAD_PEINADOS = 56;
    static constexpr int CANTIDAD_REMERAS = 112;
    static constexpr int CANTIDAD_SOMBREROS = 122;
    static constexpr int CANTIDAD_TIPOS_PANTALON = 16;

    static constexpr int MAX_MATIZ_HSV = 359;
    static constexpr int MAX_CANAL_COLOR = 255;
    static constexpr int MAX_VALOR_SLIDER_HSV = 100;
    static constexpr int MIN_SATURACION_ALEATORIA = 20;
    static constexpr int MIN_LUMINOSIDAD_ALEATORIA = 20;
    static constexpr int FACTOR_ESCALA_PREVIEW = 4;

    const CompositorPersonaje& compositor;
    ControlesPersonaje controles;
    ConfiguracionJugador configuracion_base;

    int indice_piel = 0;
    int indice_pelo = 0;
    int indice_remera = 0;
    int indice_pantalon = 0;
    int indice_sombrero = -1;
    ColorRGB color_ojos = {104, 43, 15};
    ColorRGB color_pelo = {193, 90, 33};
    ColorRGB color_pantalon = {45, 60, 140};
    bool es_femenino = false;
    std::mt19937 generador_azar{std::random_device{}()};

    void configurar_iconos();
    void cargar_estado_inicial(ConfiguracionJugador& configuracion_inicial);
    void conectar_selector_ciclico(
        QObject* contexto, const SelectorCiclicoPersonaje& selector, int& indice, int cantidad);
    void conectar_selector_sombrero(QObject* contexto);
    void conectar_grupo_sliders(
        QObject* contexto, const GrupoSlidersColor& grupo, ColorRGB& destino);
    void sincronizar_todos_los_sliders();
    ColorRGB generar_color_aleatorio_hsv();
    void actualizar_previsualizacion();

    static ColorRGB convertir_hsv_a_rgb(
        int matiz_porcentaje, int saturacion_porcentaje, int luminosidad_porcentaje);
    static ColorRGB leer_color_desde_sliders(const GrupoSlidersColor& grupo);
    static void sincronizar_canal_slider(QSlider* slider, QLabel* etiqueta_valor, int valor);
    static void sincronizar_grupo_hsv(const ColorRGB& color_rgb, const GrupoSlidersColor& grupo);

public:
    explicit EditorDePersonaje(const CompositorPersonaje& compositor_personaje);

    void configurar(
        QObject* contexto, const ControlesPersonaje& controles_ui,
        ConfiguracionJugador& configuracion_inicial);
    void randomizar();

    ConfiguracionJugador construir_configuracion() const;
    AparienciaPersonaje construir_apariencia() const;
};

#endif  // EDITOR_DE_PERSONAJE_H
