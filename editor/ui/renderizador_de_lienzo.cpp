#include "renderizador_de_lienzo.h"

#include <QColor>
#include <QImage>
#include <QPen>
#include <QString>
#include <cstddef>
#include <exception>
#include <set>
#include <utility>

#include "casilla_del_mapa.h"
#include "entidad_del_mapa.h"

RenderizadorDeLienzo::RenderizadorDeLienzo()
    : lista_tilesets_actuales(),
      sector_tilesets_cargado(SectorActual::GRANJA),
      tilesets_cargados(false),
      renderizador_entidades() {
    cargar_tilesets_de_sector(SectorActual::GRANJA);
}

void RenderizadorDeLienzo::cargar_tilesets_de_sector(SectorActual sector) {
    if (tilesets_cargados && sector == sector_tilesets_cargado) {
        return;
    }

    lista_tilesets_actuales.clear();
    if (sector == SectorActual::MERCADO) {
        EntradaTilesetLienzo tileset_interior;
        tileset_interior.pixmap.load("Assets/Maps/townInterior.png");
        tileset_interior.primer_identificador_global = 1;
        tileset_interior.cantidad_de_columnas = 32;
        tileset_interior.ancho_tile = 16;
        tileset_interior.alto_tile = 16;
        lista_tilesets_actuales.push_back(tileset_interior);

        EntradaTilesetLienzo tileset_interior_secundario;
        tileset_interior_secundario.pixmap = tileset_interior.pixmap;
        tileset_interior_secundario.primer_identificador_global = 2177;
        tileset_interior_secundario.cantidad_de_columnas = 32;
        tileset_interior_secundario.ancho_tile = 16;
        tileset_interior_secundario.alto_tile = 16;
        lista_tilesets_actuales.push_back(tileset_interior_secundario);

        EntradaTilesetLienzo tileset_paredes_suelos;
        tileset_paredes_suelos.pixmap.load("Assets/Maps/walls_and_floors.png");
        tileset_paredes_suelos.primer_identificador_global = 4353;
        tileset_paredes_suelos.cantidad_de_columnas = 16;
        tileset_paredes_suelos.ancho_tile = 16;
        tileset_paredes_suelos.alto_tile = 16;
        lista_tilesets_actuales.push_back(tileset_paredes_suelos);
    } else {
        const DefinicionTilesetTMX& tileset_base =
            CatalogoDeTerrenos::obtener_tileset_sector(sector);
        EntradaTilesetLienzo entrada;
        entrada.pixmap.load(QString::fromStdString(tileset_base.ruta_imagen));
        entrada.primer_identificador_global = tileset_base.primer_identificador_global;
        entrada.cantidad_de_columnas = tileset_base.cantidad_de_columnas;
        entrada.ancho_tile = tileset_base.ancho_tile;
        entrada.alto_tile = tileset_base.alto_tile;
        lista_tilesets_actuales.push_back(entrada);
    }

    sector_tilesets_cargado = sector;
    tilesets_cargados = true;
}

void RenderizadorDeLienzo::dibujar_tile(
    QPainter& pintor, uint32_t gid_tmx, int columna, int fila, int tamano_casilla_px) const {
    if (gid_tmx == 0) {
        return;
    }
    uint32_t id_tile = gid_tmx & MASCARA_ID_TILE;
    bool espejo_horizontal = (gid_tmx & MASCARA_ESPEJO_HORIZONTAL) != 0;
    bool espejo_vertical = (gid_tmx & MASCARA_ESPEJO_VERTICAL) != 0;

    const EntradaTilesetLienzo* tileset_elegido = nullptr;
    for (const EntradaTilesetLienzo& candidato : lista_tilesets_actuales) {
        if (id_tile >= candidato.primer_identificador_global &&
            (tileset_elegido == nullptr || candidato.primer_identificador_global >
                                               tileset_elegido->primer_identificador_global)) {
            tileset_elegido = &candidato;
        }
    }

    if (tileset_elegido == nullptr || tileset_elegido->pixmap.isNull() ||
        tileset_elegido->cantidad_de_columnas <= 0) {
        return;
    }

    uint32_t indice_local = id_tile - tileset_elegido->primer_identificador_global;
    int columna_sprite = static_cast<int>(
        indice_local % static_cast<uint32_t>(tileset_elegido->cantidad_de_columnas));
    int fila_sprite = static_cast<int>(
        indice_local / static_cast<uint32_t>(tileset_elegido->cantidad_de_columnas));

    QRect rectangulo_origen(
        columna_sprite * tileset_elegido->ancho_tile,
        fila_sprite * tileset_elegido->alto_tile,
        tileset_elegido->ancho_tile,
        tileset_elegido->alto_tile);
    if (rectangulo_origen.right() >= tileset_elegido->pixmap.width() ||
        rectangulo_origen.bottom() >= tileset_elegido->pixmap.height()) {
        return;
    }

    QRect rectangulo_destino(
        columna * tamano_casilla_px,
        fila * tamano_casilla_px,
        tamano_casilla_px,
        tamano_casilla_px);

    if (!espejo_horizontal && !espejo_vertical) {
        pintor.drawPixmap(rectangulo_destino, tileset_elegido->pixmap, rectangulo_origen);
    } else {
        QImage imagen_espejada = tileset_elegido->pixmap.copy(rectangulo_origen)
                                     .toImage()
                                     .mirrored(espejo_horizontal, espejo_vertical);
        pintor.drawImage(rectangulo_destino, imagen_espejada);
    }
}

void RenderizadorDeLienzo::dibujar_capa_de_tiles(
    QPainter& pintor, const MapaEditable& mapa, TipoCapa tipo_capa, int tamano_casilla_px) const {
    int cantidad_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_filas = mapa.obtener_cantidad_de_filas();
    for (int fila = 0; fila < cantidad_filas; ++fila) {
        for (int columna = 0; columna < cantidad_columnas; ++columna) {
            uint32_t gid_tmx =
                mapa.obtener_casilla_en_capa(tipo_capa, columna, fila).obtener_id_tile();
            if (gid_tmx > 0) {
                dibujar_tile(pintor, gid_tmx, columna, fila, tamano_casilla_px);
            }
        }
    }
}

void RenderizadorDeLienzo::dibujar_grilla(
    QPainter& pintor, int cantidad_columnas, int cantidad_filas, int margen,
    int tamano_casilla_px) {
    pintor.setPen(QColor(0, 0, 0, 45));
    for (int columna = -margen; columna <= cantidad_columnas + margen; ++columna) {
        int x_posicion = columna * tamano_casilla_px;
        pintor.drawLine(
            x_posicion,
            -margen * tamano_casilla_px,
            x_posicion,
            (cantidad_filas + margen) * tamano_casilla_px);
    }
    for (int fila = -margen; fila <= cantidad_filas + margen; ++fila) {
        int y_posicion = fila * tamano_casilla_px;
        pintor.drawLine(
            -margen * tamano_casilla_px,
            y_posicion,
            (cantidad_columnas + margen) * tamano_casilla_px,
            y_posicion);
    }
    if (margen > 0) {
        pintor.setPen(QPen(QColor(100, 140, 180, 110), 1, Qt::DashLine));
        pintor.drawRect(
            0,
            0,
            cantidad_columnas * tamano_casilla_px,
            cantidad_filas * tamano_casilla_px);
    }
}

bool RenderizadorDeLienzo::cursor_en_area_editable(
    const MapaEditable& mapa, const EstadoPrevisualizacionLienzo& estado) {
    if (!estado.cursor_activo) {
        return false;
    }
    if (estado.sector != SectorActual::CAVERNA) {
        return mapa.esta_dentro(estado.columna_cursor, estado.fila_cursor);
    }
    int cantidad_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_filas = mapa.obtener_cantidad_de_filas();
    return estado.columna_cursor >= -estado.margen_visible &&
           estado.columna_cursor < cantidad_columnas + estado.margen_visible &&
           estado.fila_cursor >= -estado.margen_visible &&
           estado.fila_cursor < cantidad_filas + estado.margen_visible;
}

void RenderizadorDeLienzo::dibujar_previsualizacion_terreno(
    QPainter& pintor, const EstadoPrevisualizacionLienzo& estado) const {
    int tamano_casilla_px = estado.tamano_casilla_px;
    if (estado.id_tile_actual > 0) {
        pintor.save();
        pintor.setOpacity(0.65);
        dibujar_tile(
            pintor,
            estado.id_tile_actual,
            estado.columna_cursor,
            estado.fila_cursor,
            tamano_casilla_px);
        pintor.restore();
    }
    QRect rectangulo_cursor(
        estado.columna_cursor * tamano_casilla_px,
        estado.fila_cursor * tamano_casilla_px,
        tamano_casilla_px,
        tamano_casilla_px);
    pintor.setPen(QPen(QColor(255, 255, 255, 220), GROSOR_BORDE_NORMAL));
    pintor.drawRect(rectangulo_cursor);
}

void RenderizadorDeLienzo::dibujar_previsualizacion_estampa(
    QPainter& pintor, const MapaEditable& mapa, const EstadoPrevisualizacionLienzo& estado) const {
    int cantidad_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_filas = mapa.obtener_cantidad_de_filas();
    int tamano_casilla_px = estado.tamano_casilla_px;

    try {
        const DefinicionEstampa& estampa =
            CatalogoDeEstampas::obtener_estampa(estado.estampa_a_colocar);
        if (estampa.ancho_casillas <= 0 || estampa.alto_casillas <= 0) {
            return;
        }
        bool puede_colocarse = (estado.sector == SectorActual::CAVERNA &&
                                !mapa.esta_dentro(estado.columna_cursor, estado.fila_cursor))
                                   ? false
                                   : mapa.estampa_puede_colocarse_en(
                                         estampa,
                                         estado.columna_cursor,
                                         estado.fila_cursor);
        if (estado.sector == SectorActual::CAVERNA &&
            (estado.columna_cursor < 1 || estado.fila_cursor < 1 ||
             estado.columna_cursor + estampa.ancho_casillas > cantidad_columnas - 1 ||
             estado.fila_cursor + estampa.alto_casillas > cantidad_filas - 1)) {
            bool tiene_obstaculo_base = false;
            for (const CasillaEstampa& casilla : estampa.casillas) {
                if (casilla.capa == TipoCapa::ESTRUCTURAS) {
                    tiene_obstaculo_base = true;
                    break;
                }
            }
            puede_colocarse = !tiene_obstaculo_base;
        }

        pintor.save();
        pintor.setOpacity(0.70);
        for (const CasillaEstampa& casilla : estampa.casillas) {
            dibujar_tile(
                pintor,
                casilla.id_tile,
                estado.columna_cursor + casilla.desplazamiento_columna,
                estado.fila_cursor + casilla.desplazamiento_fila,
                tamano_casilla_px);
        }
        pintor.restore();

        QColor color_estampa = puede_colocarse ? QColor(0, 191, 255, ALFA_COLOR_ESTAMPA)
                                               : QColor(255, 0, 0, ALFA_COLOR_ESTAMPA);
        QPen lapiz_borde(
            puede_colocarse ? QColor(0, 191, 255) : QColor(255, 0, 0),
            GROSOR_BORDE_NORMAL,
            Qt::DashLine);
        pintor.setPen(lapiz_borde);

        std::set<std::pair<int, int>> casillas_unicas;
        for (const CasillaEstampa& casilla : estampa.casillas) {
            casillas_unicas.insert({casilla.desplazamiento_columna, casilla.desplazamiento_fila});
        }
        for (const std::pair<int, int>& desplazamiento : casillas_unicas) {
            QRect rectangulo_casilla(
                (estado.columna_cursor + desplazamiento.first) * tamano_casilla_px,
                (estado.fila_cursor + desplazamiento.second) * tamano_casilla_px,
                tamano_casilla_px,
                tamano_casilla_px);
            pintor.fillRect(rectangulo_casilla, color_estampa);
            pintor.drawRect(rectangulo_casilla);
        }
    } catch (const std::exception&) {
        return;
    }
}

void RenderizadorDeLienzo::dibujar_previsualizacion_borrar(
    QPainter& pintor, const MapaEditable& mapa, const EstadoPrevisualizacionLienzo& estado) {
    if (!estado.cursor_activo || !mapa.esta_dentro(estado.columna_cursor, estado.fila_cursor)) {
        return;
    }
    int tamano_casilla_px = estado.tamano_casilla_px;
    const EstampaUbicada* estampa_bajo_cursor =
        mapa.buscar_estampa_en_casilla(estado.columna_cursor, estado.fila_cursor);
    if (estampa_bajo_cursor != nullptr) {
        QRect rectangulo_borrar(
            estampa_bajo_cursor->columna * tamano_casilla_px,
            estampa_bajo_cursor->fila * tamano_casilla_px,
            estampa_bajo_cursor->ancho * tamano_casilla_px,
            estampa_bajo_cursor->alto * tamano_casilla_px);
        pintor.fillRect(rectangulo_borrar, QColor(255, 69, 0, 100));
        pintor.setPen(QPen(QColor(255, 69, 0), GROSOR_BORDE_NORMAL, Qt::DashLine));
        pintor.drawRect(rectangulo_borrar);
        return;
    }

    QRect rectangulo_cursor(
        estado.columna_cursor * tamano_casilla_px,
        estado.fila_cursor * tamano_casilla_px,
        tamano_casilla_px,
        tamano_casilla_px);
    pintor.setPen(QPen(QColor(255, 0, 0, 220), GROSOR_BORDE_NORMAL));
    pintor.drawRect(rectangulo_cursor);
}

void RenderizadorDeLienzo::dibujar_previsualizacion_colocacion(
    QPainter& pintor, const MapaEditable& mapa, const EstadoPrevisualizacionLienzo& estado) const {
    int ancho_defecto = 1;
    int alto_defecto = 1;
    ConfiguracionEntidadesEditor::consultar_dimensiones_por_defecto(
        estado.entidad_a_colocar,
        ancho_defecto,
        alto_defecto);
    int columna_destino = estado.columna_cursor;
    int fila_destino = estado.fila_cursor;
    RenderizadorDeEntidades::ajustar_posicion_entidad(
        mapa,
        estado.entidad_a_colocar,
        columna_destino,
        fila_destino,
        ancho_defecto,
        alto_defecto);

    bool ubicable = mapa.entidad_puede_ubicarse_en(
        estado.entidad_a_colocar,
        columna_destino,
        fila_destino,
        ancho_defecto,
        alto_defecto,
        0);
    renderizador_entidades.dibujar_previsualizacion_entidad(
        pintor,
        *this,
        mapa,
        estado.entidad_a_colocar,
        columna_destino,
        fila_destino,
        ancho_defecto,
        alto_defecto,
        estado.orientacion_entidad_a_colocar,
        estado.tamano_casilla_px,
        ubicable,
        ALFA_COLOR_PREVISUALIZACION);
}

void RenderizadorDeLienzo::dibujar_previsualizacion_arrastre(
    QPainter& pintor, const MapaEditable& mapa, const EstadoPrevisualizacionLienzo& estado) const {
    if (!estado.arrastrando_entidad || estado.id_entidad_seleccionada < 0) {
        return;
    }
    uint32_t id_seleccionada = static_cast<uint32_t>(estado.id_entidad_seleccionada);
    const EntidadDelMapa* entidad_seleccionada = nullptr;
    for (const EntidadDelMapa& entidad : mapa.listar_todas_las_entidades()) {
        if (entidad.obtener_identificador() == id_seleccionada) {
            entidad_seleccionada = &entidad;
            break;
        }
    }
    if (entidad_seleccionada == nullptr) {
        return;
    }

    int ancho_entidad = 0;
    int alto_entidad = 0;
    entidad_seleccionada->consultar_dimensiones(ancho_entidad, alto_entidad);
    TipoEntidad tipo_entidad = entidad_seleccionada->obtener_tipo();

    int columna_destino = estado.columna_arrastre_actual;
    int fila_destino = estado.fila_arrastre_actual;
    RenderizadorDeEntidades::ajustar_posicion_entidad(
        mapa,
        tipo_entidad,
        columna_destino,
        fila_destino,
        ancho_entidad,
        alto_entidad);

    bool ubicable = mapa.entidad_puede_ubicarse_en(
        tipo_entidad,
        columna_destino,
        fila_destino,
        ancho_entidad,
        alto_entidad,
        id_seleccionada);
    if (!ubicable && ConfiguracionEntidadesEditor::es_puesto_comerciante(tipo_entidad)) {
        const EntidadDelMapa* otra_entidad =
            mapa.buscar_entidad_en_casilla(columna_destino, fila_destino);
        if (otra_entidad != nullptr && otra_entidad->obtener_identificador() != id_seleccionada &&
            ConfiguracionEntidadesEditor::es_puesto_comerciante(otra_entidad->obtener_tipo())) {
            ubicable = true;
        }
    }

    renderizador_entidades.dibujar_previsualizacion_entidad(
        pintor,
        *this,
        mapa,
        tipo_entidad,
        columna_destino,
        fila_destino,
        ancho_entidad,
        alto_entidad,
        entidad_seleccionada->obtener_orientacion(),
        estado.tamano_casilla_px,
        ubicable,
        ALFA_COLOR_ARRASTRE);
}

void RenderizadorDeLienzo::dibujar_previsualizacion(
    QPainter& pintor, const MapaEditable& mapa, const EstadoPrevisualizacionLienzo& estado) const {
    if (estado.modo == ModoEditor::SELECCIONAR_MOVER) {
        dibujar_previsualizacion_arrastre(pintor, mapa, estado);
        return;
    }
    if (estado.modo == ModoEditor::BORRAR) {
        dibujar_previsualizacion_borrar(pintor, mapa, estado);
        return;
    }
    if (!cursor_en_area_editable(mapa, estado)) {
        return;
    }

    if (estado.modo == ModoEditor::TERRENO) {
        dibujar_previsualizacion_terreno(pintor, estado);
    } else if (estado.modo == ModoEditor::ESTAMPAR) {
        dibujar_previsualizacion_estampa(pintor, mapa, estado);
    } else if (estado.modo == ModoEditor::COLOCAR_ENTIDAD) {
        dibujar_previsualizacion_colocacion(pintor, mapa, estado);
    }
}

void RenderizadorDeLienzo::renderizar(
    QPainter& pintor, const QRect& rectangulo_widget, const MapaEditable* mapa,
    const EstadoPrevisualizacionLienzo& estado) const {
    pintor.setRenderHint(QPainter::Antialiasing, false);

    if (mapa == nullptr) {
        pintor.fillRect(rectangulo_widget, QColor(30, 30, 30));
        pintor.setPen(Qt::white);
        pintor.drawText(rectangulo_widget, Qt::AlignCenter, "Sin mapa cargado");
        return;
    }

    int cantidad_columnas = mapa->obtener_cantidad_de_columnas();
    int cantidad_filas = mapa->obtener_cantidad_de_filas();
    int tamano_casilla_px = estado.tamano_casilla_px;
    int margen = estado.margen_visible;

    pintor.fillRect(rectangulo_widget, QColor(25, 25, 25));

    pintor.save();
    pintor.translate(margen * tamano_casilla_px, margen * tamano_casilla_px);

    dibujar_capa_de_tiles(pintor, *mapa, TipoCapa::SUELO, tamano_casilla_px);
    dibujar_capa_de_tiles(pintor, *mapa, TipoCapa::ESTRUCTURAS, tamano_casilla_px);

    for (const EntidadDelMapa& entidad : mapa->listar_todas_las_entidades()) {
        int origen_columna = 0;
        int origen_fila = 0;
        int ancho_casillas = 0;
        int alto_casillas = 0;
        entidad.consultar_origen(origen_columna, origen_fila);
        entidad.consultar_dimensiones(ancho_casillas, alto_casillas);

        QRect rectangulo_entidad(
            origen_columna * tamano_casilla_px,
            origen_fila * tamano_casilla_px,
            ancho_casillas * tamano_casilla_px,
            alto_casillas * tamano_casilla_px);

        bool es_seleccionada =
            (estado.id_entidad_seleccionada >= 0 &&
             static_cast<uint32_t>(estado.id_entidad_seleccionada) ==
                 entidad.obtener_identificador());
        renderizador_entidades.dibujar_entidad(
            pintor,
            *this,
            *mapa,
            entidad,
            rectangulo_entidad,
            es_seleccionada,
            tamano_casilla_px);
    }

    dibujar_capa_de_tiles(pintor, *mapa, TipoCapa::FRENTE, tamano_casilla_px);
    dibujar_grilla(pintor, cantidad_columnas, cantidad_filas, margen, tamano_casilla_px);
    dibujar_previsualizacion(pintor, *mapa, estado);

    pintor.restore();
}
