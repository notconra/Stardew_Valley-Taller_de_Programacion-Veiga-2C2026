#include "editor_de_personaje.h"

#include <QColor>
#include <QLabel>
#include <QObject>
#include <QPixmap>
#include <QPushButton>
#include <QSlider>
#include <QString>
#include <algorithm>
#include <array>
#include <cstdint>
#include <random>

#include "../configuracion/configuracion_cliente_datos.h"
#include "recursos_ui.h"

EditorDePersonaje::EditorDePersonaje(const CompositorPersonaje& compositor_personaje)
    : compositor(compositor_personaje) {
}

ColorRGB EditorDePersonaje::convertir_hsv_a_rgb(
    int matiz_porcentaje, int saturacion_porcentaje, int luminosidad_porcentaje) {
    int matiz_grados = matiz_porcentaje * MAX_MATIZ_HSV / MAX_VALOR_SLIDER_HSV;
    int saturacion_hsv = saturacion_porcentaje * MAX_CANAL_COLOR / MAX_VALOR_SLIDER_HSV;
    int luminosidad_hsv = luminosidad_porcentaje * MAX_CANAL_COLOR / MAX_VALOR_SLIDER_HSV;
    QColor color = QColor::fromHsv(matiz_grados, saturacion_hsv, luminosidad_hsv);
    return {
        static_cast<uint8_t>(color.red()),
        static_cast<uint8_t>(color.green()),
        static_cast<uint8_t>(color.blue())};
}

ColorRGB EditorDePersonaje::leer_color_desde_sliders(const GrupoSlidersColor& grupo) {
    int matiz = grupo.slider_matiz->value();
    int saturacion = grupo.slider_saturacion->value();
    int luminosidad = grupo.slider_luminosidad->value();

    grupo.etiqueta_matiz->setText(QString::number(matiz));
    grupo.etiqueta_saturacion->setText(QString::number(saturacion));
    grupo.etiqueta_luminosidad->setText(QString::number(luminosidad));

    return convertir_hsv_a_rgb(matiz, saturacion, luminosidad);
}

void EditorDePersonaje::sincronizar_canal_slider(
    QSlider* slider, QLabel* etiqueta_valor, int valor) {
    slider->blockSignals(true);
    slider->setValue(valor);
    slider->blockSignals(false);
    etiqueta_valor->setText(QString::number(valor));
}

void EditorDePersonaje::sincronizar_grupo_hsv(
    const ColorRGB& color_rgb, const GrupoSlidersColor& grupo) {
    QColor color(color_rgb.rojo, color_rgb.verde, color_rgb.azul);
    int matiz_grados = color.hsvHue();
    int porcentaje_matiz = (matiz_grados < 0)
                               ? 0
                               : std::clamp(
                                     matiz_grados * MAX_VALOR_SLIDER_HSV / MAX_MATIZ_HSV,
                                     0,
                                     MAX_VALOR_SLIDER_HSV);
    int porcentaje_saturacion = std::clamp(
        color.hsvSaturation() * MAX_VALOR_SLIDER_HSV / MAX_CANAL_COLOR,
        0,
        MAX_VALOR_SLIDER_HSV);
    int porcentaje_luminosidad =
        std::clamp(color.value() * MAX_VALOR_SLIDER_HSV / MAX_CANAL_COLOR, 0, MAX_VALOR_SLIDER_HSV);

    sincronizar_canal_slider(grupo.slider_matiz, grupo.etiqueta_matiz, porcentaje_matiz);
    sincronizar_canal_slider(
        grupo.slider_saturacion,
        grupo.etiqueta_saturacion,
        porcentaje_saturacion);
    sincronizar_canal_slider(
        grupo.slider_luminosidad,
        grupo.etiqueta_luminosidad,
        porcentaje_luminosidad);
}

void EditorDePersonaje::sincronizar_todos_los_sliders() {
    sincronizar_grupo_hsv(color_ojos, controles.color_ojos);
    sincronizar_grupo_hsv(color_pelo, controles.color_pelo);
    sincronizar_grupo_hsv(color_pantalon, controles.color_pantalon);
}

void EditorDePersonaje::configurar_iconos() {
    RecursosUI& recursos = RecursosUI::instancia();
    recursos.configurar_boton_dado(controles.boton_randomizar);
    recursos.configurar_boton_masculino(controles.boton_genero_masculino);
    recursos.configurar_boton_femenino(controles.boton_genero_femenino);

    const std::array<SelectorCiclicoPersonaje, 5> selectores =
        {controles.piel, controles.sombrero, controles.pelo, controles.remera, controles.pantalon};
    for (const SelectorCiclicoPersonaje& selector : selectores) {
        recursos.configurar_boton_flecha_izquierda(selector.boton_anterior);
        recursos.configurar_boton_flecha_derecha(selector.boton_siguiente);
    }
}

void EditorDePersonaje::cargar_estado_inicial(ConfiguracionJugador& configuracion_inicial) {
    configuracion_base = configuracion_inicial;
    es_femenino = (configuracion_inicial.ruta_cuerpo == RUTA_CUERPO_FEMENINO);

    configuracion_inicial.offset_y_remera =
        es_femenino ? OFFSET_Y_REMERA_FEMENINO : OFFSET_Y_REMERA_MASCULINO;
    configuracion_inicial.offset_y_pelo =
        es_femenino ? OFFSET_Y_PELO_FEMENINO : OFFSET_Y_PELO_MASCULINO;
    configuracion_inicial.offset_y_sombrero =
        es_femenino ? OFFSET_Y_SOMBRERO_FEMENINO : OFFSET_Y_SOMBRERO_MASCULINO;

    indice_piel = (configuracion_inicial.indice_piel >= 0 &&
                   configuracion_inicial.indice_piel < CANTIDAD_PIELES)
                      ? configuracion_inicial.indice_piel
                      : 0;
    indice_pelo = configuracion_inicial.indice_pelo;
    indice_remera = configuracion_inicial.indice_remera;
    indice_pantalon = (configuracion_inicial.indice_pantalon >= 0)
                          ? (configuracion_inicial.indice_pantalon % CANTIDAD_TIPOS_PANTALON)
                          : 0;
    indice_sombrero = configuracion_inicial.indice_sombrero;
    if (indice_sombrero < -1 || indice_sombrero >= CANTIDAD_SOMBREROS) {
        indice_sombrero = -1;
    }

    color_ojos = configuracion_inicial.color_ojos;
    color_pelo = configuracion_inicial.color_pelo;
    color_pantalon = configuracion_inicial.color_pantalon;
}

void EditorDePersonaje::conectar_selector_ciclico(
    QObject* contexto, const SelectorCiclicoPersonaje& selector, int& indice, int cantidad) {
    QObject::connect(
        selector.boton_anterior,
        &QPushButton::clicked,
        contexto,
        [this, &indice, cantidad]() {
            indice = (indice - 1 + cantidad) % cantidad;
            actualizar_previsualizacion();
        });
    QObject::connect(
        selector.boton_siguiente,
        &QPushButton::clicked,
        contexto,
        [this, &indice, cantidad]() {
            indice = (indice + 1) % cantidad;
            actualizar_previsualizacion();
        });
}

void EditorDePersonaje::conectar_selector_sombrero(QObject* contexto) {
    QObject::connect(controles.sombrero.boton_anterior, &QPushButton::clicked, contexto, [this]() {
        if (indice_sombrero <= -1) {
            indice_sombrero = CANTIDAD_SOMBREROS - 1;
        } else {
            indice_sombrero--;
        }
        actualizar_previsualizacion();
    });
    QObject::connect(controles.sombrero.boton_siguiente, &QPushButton::clicked, contexto, [this]() {
        if (indice_sombrero >= CANTIDAD_SOMBREROS - 1) {
            indice_sombrero = -1;
        } else {
            indice_sombrero++;
        }
        actualizar_previsualizacion();
    });
}

void EditorDePersonaje::conectar_grupo_sliders(
    QObject* contexto, const GrupoSlidersColor& grupo, ColorRGB& destino) {
    const std::array<QSlider*, 3> sliders = {
        grupo.slider_matiz,
        grupo.slider_saturacion,
        grupo.slider_luminosidad};
    for (QSlider* slider : sliders) {
        QObject::connect(slider, &QSlider::valueChanged, contexto, [this, grupo, &destino]() {
            destino = leer_color_desde_sliders(grupo);
            actualizar_previsualizacion();
        });
    }
}

void EditorDePersonaje::configurar(
    QObject* contexto, const ControlesPersonaje& controles_ui,
    ConfiguracionJugador& configuracion_inicial) {
    controles = controles_ui;
    configurar_iconos();
    cargar_estado_inicial(configuracion_inicial);
    sincronizar_todos_los_sliders();

    QObject::connect(controles.boton_randomizar, &QPushButton::clicked, contexto, [this]() {
        randomizar();
    });
    QObject::connect(controles.boton_genero_masculino, &QPushButton::clicked, contexto, [this]() {
        es_femenino = false;
        actualizar_previsualizacion();
    });
    QObject::connect(controles.boton_genero_femenino, &QPushButton::clicked, contexto, [this]() {
        es_femenino = true;
        actualizar_previsualizacion();
    });

    conectar_selector_ciclico(contexto, controles.piel, indice_piel, CANTIDAD_PIELES);
    conectar_selector_sombrero(contexto);
    conectar_selector_ciclico(contexto, controles.pelo, indice_pelo, CANTIDAD_PEINADOS);
    conectar_selector_ciclico(contexto, controles.remera, indice_remera, CANTIDAD_REMERAS);
    conectar_selector_ciclico(
        contexto,
        controles.pantalon,
        indice_pantalon,
        CANTIDAD_TIPOS_PANTALON);

    conectar_grupo_sliders(contexto, controles.color_ojos, color_ojos);
    conectar_grupo_sliders(contexto, controles.color_pelo, color_pelo);
    conectar_grupo_sliders(contexto, controles.color_pantalon, color_pantalon);

    actualizar_previsualizacion();
}

ColorRGB EditorDePersonaje::generar_color_aleatorio_hsv() {
    std::uniform_int_distribution<int> dist_matiz(0, MAX_VALOR_SLIDER_HSV);
    std::uniform_int_distribution<int> dist_saturacion(
        MIN_SATURACION_ALEATORIA,
        MAX_VALOR_SLIDER_HSV);
    std::uniform_int_distribution<int> dist_luminosidad(
        MIN_LUMINOSIDAD_ALEATORIA,
        MAX_VALOR_SLIDER_HSV);
    return convertir_hsv_a_rgb(
        dist_matiz(generador_azar),
        dist_saturacion(generador_azar),
        dist_luminosidad(generador_azar));
}

void EditorDePersonaje::randomizar() {
    std::uniform_int_distribution<int> dist_genero(0, 1);
    std::uniform_int_distribution<int> dist_piel(0, CANTIDAD_PIELES - 1);
    std::uniform_int_distribution<int> dist_pelo(0, CANTIDAD_PEINADOS - 1);
    std::uniform_int_distribution<int> dist_remera(0, CANTIDAD_REMERAS - 1);
    std::uniform_int_distribution<int> dist_pantalon(0, CANTIDAD_TIPOS_PANTALON - 1);
    std::uniform_int_distribution<int> dist_sombrero(-1, CANTIDAD_SOMBREROS - 1);

    es_femenino = (dist_genero(generador_azar) == 1);
    indice_piel = dist_piel(generador_azar);
    indice_pelo = dist_pelo(generador_azar);
    indice_remera = dist_remera(generador_azar);
    indice_pantalon = dist_pantalon(generador_azar);
    indice_sombrero = dist_sombrero(generador_azar);

    color_ojos = generar_color_aleatorio_hsv();
    color_pelo = generar_color_aleatorio_hsv();
    color_pantalon = generar_color_aleatorio_hsv();

    sincronizar_todos_los_sliders();
    actualizar_previsualizacion();
}

ConfiguracionJugador EditorDePersonaje::construir_configuracion() const {
    ConfiguracionJugador jugador = configuracion_base;
    jugador.ruta_cuerpo = es_femenino ? RUTA_CUERPO_FEMENINO : RUTA_CUERPO_MASCULINO;
    if (jugador.ruta_pantalon.empty()) {
        jugador.ruta_pantalon = RUTA_PANTALON_DEFECTO;
    }
    if (jugador.ruta_pelo.empty()) {
        jugador.ruta_pelo = RUTA_PELO_DEFECTO;
    }
    if (jugador.ruta_sombrero.empty()) {
        jugador.ruta_sombrero = RUTA_SOMBRERO_DEFECTO;
    }
    if (jugador.ruta_remera.empty()) {
        jugador.ruta_remera = RUTA_REMERA_DEFECTO;
    }
    jugador.offset_y_remera = es_femenino ? OFFSET_Y_REMERA_FEMENINO : OFFSET_Y_REMERA_MASCULINO;
    jugador.offset_y_pelo = es_femenino ? OFFSET_Y_PELO_FEMENINO : OFFSET_Y_PELO_MASCULINO;
    jugador.offset_y_sombrero =
        es_femenino ? OFFSET_Y_SOMBRERO_FEMENINO : OFFSET_Y_SOMBRERO_MASCULINO;
    jugador.indice_pelo = indice_pelo;
    jugador.color_ojos = color_ojos;
    jugador.color_pelo = color_pelo;
    jugador.indice_remera = indice_remera;
    jugador.color_pantalon = color_pantalon;
    jugador.indice_pantalon = indice_pantalon;
    jugador.indice_sombrero = indice_sombrero;
    jugador.indice_piel = indice_piel;
    return jugador;
}

AparienciaPersonaje EditorDePersonaje::construir_apariencia() const {
    AparienciaPersonaje apariencia;
    apariencia.es_femenino = es_femenino;
    apariencia.indice_piel = static_cast<uint8_t>(indice_piel);
    apariencia.color_ojos = color_ojos;
    apariencia.indice_pelo = static_cast<uint8_t>(indice_pelo);
    apariencia.color_pelo = color_pelo;
    apariencia.indice_remera = static_cast<uint8_t>(indice_remera);
    apariencia.indice_pantalon = static_cast<uint8_t>(indice_pantalon);
    apariencia.color_pantalon = color_pantalon;
    apariencia.indice_sombrero = static_cast<int16_t>(indice_sombrero);
    return apariencia;
}

void EditorDePersonaje::actualizar_previsualizacion() {
    controles.piel.etiqueta_valor->setText(QString::number(indice_piel + 1));
    controles.sombrero.etiqueta_valor->setText(
        indice_sombrero < 0 ? "Ninguno" : QString::number(indice_sombrero + 1));
    controles.pelo.etiqueta_valor->setText(QString::number(indice_pelo + 1));
    controles.remera.etiqueta_valor->setText(QString::number(indice_remera + 1));
    controles.pantalon.etiqueta_valor->setText(QString::number(indice_pantalon + 1));

    controles.boton_genero_masculino->setChecked(!es_femenino);
    controles.boton_genero_femenino->setChecked(es_femenino);

    QPixmap sprite = compositor.componer(construir_configuracion(), FACTOR_ESCALA_PREVIEW, true);
    controles.etiqueta_previsualizacion->setPixmap(sprite);
}
