#ifndef RENDERIZADOR_DE_LIENZO_H
#define RENDERIZADOR_DE_LIENZO_H

#include <QPainter>
#include <QPixmap>
#include <QRect>
#include <cstdint>
#include <vector>

#include "capa_del_mapa.h"
#include "catalogo_de_estampas.h"
#include "catalogo_de_terrenos.h"
#include "direccion.h"
#include "mapa_editable.h"
#include "renderizador_de_entidades.h"
#include "tipo_entidad.h"
#include "tipo_herramienta_editor.h"

struct EntradaTilesetLienzo {
    QPixmap pixmap;
    uint32_t primer_identificador_global;
    int cantidad_de_columnas;
    int ancho_tile;
    int alto_tile;
};

struct EstadoPrevisualizacionLienzo {
    SectorActual sector = SectorActual::GRANJA;
    int tamano_casilla_px = 28;
    int margen_visible = 0;
    ModoEditor modo = ModoEditor::TERRENO;
    uint32_t id_tile_actual = 0;
    TipoEntidad entidad_a_colocar = TipoEntidad::CABANIA;
    TipoEstampa estampa_a_colocar = TipoEstampa::ESTANQUE_NATURAL;
    Direccion orientacion_entidad_a_colocar = Direccion::ABAJO;
    int id_entidad_seleccionada = -1;
    bool arrastrando_entidad = false;
    int columna_arrastre_actual = 0;
    int fila_arrastre_actual = 0;
    bool cursor_activo = false;
    int columna_cursor = 0;
    int fila_cursor = 0;
};

class RenderizadorDeLienzo {
private:
    static constexpr int ALFA_COLOR_ESTAMPA = 120;
    static constexpr int ALFA_COLOR_PREVISUALIZACION = 110;
    static constexpr int ALFA_COLOR_ARRASTRE = 130;
    static constexpr int GROSOR_BORDE_NORMAL = 2;

    static constexpr uint32_t MASCARA_ID_TILE = 0x1FFFFFFF;
    static constexpr uint32_t MASCARA_ESPEJO_HORIZONTAL = 0x80000000;
    static constexpr uint32_t MASCARA_ESPEJO_VERTICAL = 0x40000000;

    std::vector<EntradaTilesetLienzo> lista_tilesets_actuales;
    SectorActual sector_tilesets_cargado;
    bool tilesets_cargados;
    RenderizadorDeEntidades renderizador_entidades;

    static bool cursor_en_area_editable(
        const MapaEditable& mapa, const EstadoPrevisualizacionLienzo& estado);

    void dibujar_capa_de_tiles(
        QPainter& pintor, const MapaEditable& mapa, TipoCapa tipo_capa,
        int tamano_casilla_px) const;
    static void dibujar_grilla(
        QPainter& pintor, int cantidad_columnas, int cantidad_filas, int margen,
        int tamano_casilla_px);

    void dibujar_previsualizacion_terreno(
        QPainter& pintor, const EstadoPrevisualizacionLienzo& estado) const;
    void dibujar_previsualizacion_estampa(
        QPainter& pintor, const MapaEditable& mapa,
        const EstadoPrevisualizacionLienzo& estado) const;
    static void dibujar_previsualizacion_borrar(
        QPainter& pintor, const MapaEditable& mapa, const EstadoPrevisualizacionLienzo& estado);
    void dibujar_previsualizacion_colocacion(
        QPainter& pintor, const MapaEditable& mapa,
        const EstadoPrevisualizacionLienzo& estado) const;
    void dibujar_previsualizacion_arrastre(
        QPainter& pintor, const MapaEditable& mapa,
        const EstadoPrevisualizacionLienzo& estado) const;
    void dibujar_previsualizacion(
        QPainter& pintor, const MapaEditable& mapa,
        const EstadoPrevisualizacionLienzo& estado) const;

public:
    RenderizadorDeLienzo();

    void cargar_tilesets_de_sector(SectorActual sector);
    void dibujar_tile(
        QPainter& pintor, uint32_t gid_tmx, int columna, int fila, int tamano_casilla_px) const;
    void renderizar(
        QPainter& pintor, const QRect& rectangulo_widget, const MapaEditable* mapa,
        const EstadoPrevisualizacionLienzo& estado) const;
};

#endif  // RENDERIZADOR_DE_LIENZO_H
