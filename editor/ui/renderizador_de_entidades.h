#ifndef RENDERIZADOR_DE_ENTIDADES_H
#define RENDERIZADOR_DE_ENTIDADES_H

#include <QColor>
#include <QPainter>
#include <QPixmap>
#include <QRect>
#include <map>

#include "direccion.h"
#include "entidad_del_mapa.h"
#include "tipo_entidad.h"

class MapaEditable;
class RenderizadorDeLienzo;

class RenderizadorDeEntidades {
private:
    struct DefinicionVisualEntidad {
        const QPixmap* pixmap;
        QRect rectangulo_origen;
    };

    struct IndicadorPuerta {
        int columna_relativa;
        int fila_relativa;
        bool usa_fila_inferior;
        int ancho;
    };

    static constexpr const char* RUTA_SPRITE_CABANIA = "Assets/Buildings/houses.png";
    static constexpr const char* RUTA_SPRITE_CAVERNA = "Assets/Maps/Mines/mine.png";
    static constexpr const char* RUTA_SPRITE_PUEBLO = "Assets/Maps/spring_town.png";

    static constexpr int ALFA_COLOR_FONDO_ENTIDAD = 45;
    static constexpr int ALFA_COLOR_TRANSLUCIDO_ENTIDAD = 95;
    static constexpr int ALFA_COLOR_FONDO_ETIQUETA = 175;
    static constexpr int ALFA_COLOR_PREVISUALIZACION_PUESTO = 60;
    static constexpr int GROSOR_BORDE_SELECCIONADO = 3;
    static constexpr int GROSOR_BORDE_NORMAL = 2;
    static constexpr int GROSOR_BORDE_PUERTA = 2;

    static constexpr int COLUMNA_PUERTA_CABANIA = 5;
    static constexpr int FILA_PUERTA_CABANIA = 7;
    static constexpr int COLUMNA_PUERTA_CENTRO_COMUNITARIO = 5;
    static constexpr int ANCHO_PUERTA_CENTRO_COMUNITARIO = 2;
    static constexpr int COLUMNA_PUERTA_MERCADO = 5;
    static constexpr int ANCHO_PUERTA_MERCADO = 2;

    QPixmap pixmap_cabania;
    QPixmap pixmap_caverna_entidades;
    QPixmap pixmap_pueblo_entidades;
    QPixmap pixmap_mercado;
    std::map<TipoEntidad, DefinicionVisualEntidad> mapa_visual_entidades;

    static QColor obtener_color_entidad(TipoEntidad tipo);
    void inicializar_catalogo_visual();

    void dibujar_visual_entidad(
        QPainter& pintor, const RenderizadorDeLienzo& renderizador_tiles, const MapaEditable* mapa,
        TipoEntidad tipo_entidad, int origen_columna, int origen_fila,
        const QRect& rectangulo_destino, int tamano_casilla_px) const;
    static void dibujar_flecha_orientacion(
        QPainter& pintor, const QRect& rectangulo, Direccion orientacion, int tamano_casilla_px);
    static void dibujar_indicador_puerta(
        QPainter& pintor, TipoEntidad tipo_entidad, int origen_columna, int origen_fila,
        int alto_casillas, int tamano_casilla_px);
    static void dibujar_casilla_interaccion_puesto(
        QPainter& pintor, const MapaEditable& mapa, int columna, int fila, Direccion orientacion,
        int tamano_casilla_px, const QColor& color_borde, bool mostrar_etiqueta_venta);
    static void dibujar_puesto_colocado(
        QPainter& pintor, const MapaEditable& mapa, TipoEntidad tipo_entidad, int columna, int fila,
        Direccion orientacion, const QRect& rectangulo, int tamano_casilla_px,
        bool es_seleccionada);
    static void dibujar_previsualizacion_puesto(
        QPainter& pintor, const MapaEditable& mapa, int columna, int fila, Direccion orientacion,
        const QRect& rectangulo, int tamano_casilla_px, bool ubicable);
    static void dibujar_etiqueta_entidad(
        QPainter& pintor, TipoEntidad tipo_entidad, const QRect& rectangulo_entidad,
        int tamano_casilla_px);

public:
    RenderizadorDeEntidades();

    static void ajustar_posicion_entidad(
        const MapaEditable& mapa, TipoEntidad tipo_entidad, int& columna, int& fila, int& ancho,
        int& alto);

    void dibujar_entidad(
        QPainter& pintor, const RenderizadorDeLienzo& renderizador_tiles, const MapaEditable& mapa,
        const EntidadDelMapa& entidad, const QRect& rectangulo_entidad, bool es_seleccionada,
        int tamano_casilla_px) const;
    void dibujar_previsualizacion_entidad(
        QPainter& pintor, const RenderizadorDeLienzo& renderizador_tiles, const MapaEditable& mapa,
        TipoEntidad tipo_entidad, int columna, int fila, int ancho, int alto, Direccion orientacion,
        int tamano_casilla_px, bool ubicable, int alfa_relleno) const;
};

#endif  // RENDERIZADOR_DE_ENTIDADES_H
