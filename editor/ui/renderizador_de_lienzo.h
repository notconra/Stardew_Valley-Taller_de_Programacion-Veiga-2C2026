#ifndef RENDERIZADOR_DE_LIENZO_H
#define RENDERIZADOR_DE_LIENZO_H

#include <QColor>
#include <QPainter>
#include <QPixmap>
#include <QRect>
#include <cstdint>
#include <map>
#include <vector>

#include "capa_del_mapa.h"
#include "catalogo_de_estampas.h"
#include "catalogo_de_terrenos.h"
#include "direccion.h"
#include "entidad_del_mapa.h"
#include "mapa_editable.h"
#include "tipo_entidad.h"
#include "tipo_herramienta_editor.h"

struct DefinicionVisualEntidad {
    const QPixmap* pixmap;
    QRect rectangulo_origen;
};

struct EntradaTilesetLienzo {
    QPixmap pixmap;
    uint32_t primer_identificador_global;
    int cantidad_de_columnas;
    int ancho_tile;
    int alto_tile;
};

struct EstadoPreviewLienzo {
    SectorActual sector = SectorActual::GRANJA;
    int tamano_casilla_px = 28;
    int margen_visible = 0;
    ModoEditor modo = ModoEditor::TERRENO;
    uint32_t id_tile_actual = 0;
    TipoEntidad entidad_a_colocar = TipoEntidad::CABANIA;
    TipoEstampa estampa_a_colocar = TipoEstampa::ESTANQUE_NATURAL;
    Direccion orientacion_entidad_a_colocar = Direccion::ABAJO;
    int identificador_entidad_seleccionada = -1;
    bool arrastrando_entidad = false;
    int columna_arrastre_actual = 0;
    int fila_arrastre_actual = 0;
    bool hover_activo = false;
    int columna_hover = 0;
    int fila_hover = 0;
};

class RenderizadorDeLienzo {
private:
    static constexpr const char* RUTA_SPRITE_CABANIA = "Assets/Buildings/houses.png";
    static constexpr const char* RUTA_SPRITE_CAVERNA = "Assets/Maps/Mines/mine.png";
    static constexpr const char* RUTA_SPRITE_PUEBLO = "Assets/Maps/spring_town.png";
    static constexpr const char* RUTA_RETRATO_MARNIE = "Assets/Portraits/Marnie.png";
    static constexpr const char* RUTA_RETRATO_CLINT = "Assets/Portraits/Clint.png";
    static constexpr const char* RUTA_RETRATO_PIERRE = "Assets/Portraits/Pierre.png";
    static constexpr const char* RUTA_RETRATO_ROBIN = "Assets/Portraits/Robin.png";

    std::vector<EntradaTilesetLienzo> lista_tilesets_actuales;
    SectorActual sector_tilesets_cargado;
    bool tilesets_cargados;

    QPixmap pixmap_cabania;
    QPixmap pixmap_caverna_entidades;
    QPixmap pixmap_pueblo_entidades;
    QPixmap pixmap_mercado;
    QPixmap pixmap_retrato_marnie;
    QPixmap pixmap_retrato_clint;
    QPixmap pixmap_retrato_pierre;
    QPixmap pixmap_retrato_robin;

    std::map<TipoEntidad, DefinicionVisualEntidad> mapa_visual_entidades;

    static QColor obtener_color_entidad(TipoEntidad tipo);
    void inicializar_catalogo_visual_entidades();
    void dibujar_tile(
        QPainter& pintor, uint32_t valor_crudo, int columna, int fila, int tamano_casilla_px) const;
    void dibujar_capa_de_tiles(
        QPainter& pintor, const MapaEditable& mapa, TipoCapa tipo_capa,
        int tamano_casilla_px) const;
    void dibujar_visual_entidad(
        QPainter& pintor, const MapaEditable* mapa, TipoEntidad tipo_entidad, int origen_columna,
        int origen_fila, const QRect& rectangulo_destino, int tamano_casilla_px) const;
    void dibujar_flecha_orientacion(
        QPainter& pintor, const QRect& rectangulo, Direccion orientacion,
        int tamano_casilla_px) const;
    void dibujar_overlay_puesto_comerciante(
        QPainter& pintor, const MapaEditable& mapa, TipoEntidad tipo_entidad, int columna, int fila,
        Direccion orientacion, const QRect& rectangulo, int tamano_casilla_px, bool es_preview,
        bool estado_positivo) const;
    void dibujar_entidad(
        QPainter& pintor, const MapaEditable& mapa, const EntidadDelMapa& entidad,
        const QRect& rectangulo_entidad, bool es_seleccionada, int tamano_casilla_px) const;
    void dibujar_grilla(
        QPainter& pintor, int cantidad_columnas, int cantidad_filas, int margen,
        int tamano_casilla_px) const;
    void dibujar_previsualizacion(
        QPainter& pintor, const MapaEditable& mapa, const EstadoPreviewLienzo& estado) const;

public:
    RenderizadorDeLienzo();

    void cargar_tilesets_de_sector(SectorActual sector);
    void renderizar(
        QPainter& pintor, const QRect& rectangulo_widget, const MapaEditable* mapa,
        const EstadoPreviewLienzo& estado) const;
};

#endif  // RENDERIZADOR_DE_LIENZO_H
