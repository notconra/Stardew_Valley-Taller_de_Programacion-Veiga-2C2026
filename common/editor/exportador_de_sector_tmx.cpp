#include "exportador_de_sector_tmx.h"

#include <algorithm>
#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "../llegadas.h"
#include "capa_del_mapa.h"
#include "entidad_del_mapa.h"
#include "escritor_de_estructuras_tmx.h"
#include "gestor_de_entidades.h"
#include "propiedad_de_casilla.h"
#include "tipo_entidad.h"

const std::map<TipoEntidad, const char*>& ExportadorDeSectorTMX::obtener_puestos_por_tipo() {
    static const std::map<TipoEntidad, const char*> PUESTOS_POR_TIPO = {
        {TipoEntidad::PUESTO_MARNIE, "marnie"},
        {TipoEntidad::PUESTO_CLINT, "clint"},
        {TipoEntidad::PUESTO_PIERRE, "pierre"},
        {TipoEntidad::PUESTO_ROBIN, "robin"}};
    return PUESTOS_POR_TIPO;
}

const std::map<TipoEntidad, ExportadorDeSectorTMX::ZonaPuertaTMX>&
ExportadorDeSectorTMX::obtener_zonas_puerta_por_tipo() {
    static const std::map<TipoEntidad, ZonaPuertaTMX> ZONAS_PUERTA = {
        {TipoEntidad::CABANIA, {5, 6, 1, 2}},
        {TipoEntidad::ENTRADA_CAVERNA, {1, 2, 1, 2}},
        {TipoEntidad::CENTRO_COMUNITARIO, {5, 8, 2, 2}},
        {TipoEntidad::MERCADO, {5, 8, 2, 2}}};
    return ZONAS_PUERTA;
}

uint32_t ExportadorDeSectorTMX::traducir_tile_pueblo_para_exportar(uint32_t gid_tmx) {
    if (gid_tmx == 0) {
        return 0;
    }
    uint32_t bits_espejado = gid_tmx & MASCARA_ESPEJADO_TMX;
    uint32_t id_tile = gid_tmx & MASCARA_ID_TILE;
    if (id_tile == CatalogoDeTerrenos::obtener_tile_base(SectorActual::PUEBLO)) {
        return bits_espejado | GID_PASTO_LANDSCAPE_PUEBLO;
    }
    return bits_espejado | (id_tile + FIRST_GID_PUEBLO - 1);
}

ExportadorDeSectorTMX::ExportadorDeSectorTMX(
    SectorActual sector_actual, const MapaEditable& mapa_sector,
    const DestinosDeTransicion& destinos_transicion)
    : escritor(
          mapa_sector.obtener_cantidad_de_columnas(), mapa_sector.obtener_cantidad_de_filas(),
          ANCHO_TILE_PIXELES, ALTO_TILE_PIXELES),
      sector(sector_actual),
      destinos(destinos_transicion) {
    configurar_tileset();
    exportar_capas_de_tiles(mapa_sector);
    exportar_entidades(mapa_sector);
}

void ExportadorDeSectorTMX::configurar_tilesets_mercado() {
    DefinicionTilesetTMX tileset_dummy;
    tileset_dummy.nombre = "dummy";
    tileset_dummy.ruta_imagen = "Assets/Maps/townInterior.png";
    tileset_dummy.primer_identificador_global = 1;
    tileset_dummy.ancho_tile = ANCHO_TILE_PIXELES;
    tileset_dummy.alto_tile = ALTO_TILE_PIXELES;
    tileset_dummy.cantidad_de_columnas = 32;
    tileset_dummy.cantidad_de_tiles = 2176;
    tileset_dummy.ancho_imagen = 512;
    tileset_dummy.alto_imagen = 1088;
    escritor.agregar_tileset(tileset_dummy);

    DefinicionTilesetTMX tileset_untitled;
    tileset_untitled.nombre = "untitled tile sheet";
    tileset_untitled.ruta_imagen = "Assets/Maps/townInterior.png";
    tileset_untitled.primer_identificador_global = 2177;
    tileset_untitled.ancho_tile = ANCHO_TILE_PIXELES;
    tileset_untitled.alto_tile = ALTO_TILE_PIXELES;
    tileset_untitled.cantidad_de_columnas = 32;
    tileset_untitled.cantidad_de_tiles = 2176;
    tileset_untitled.ancho_imagen = 512;
    tileset_untitled.alto_imagen = 1088;
    escritor.agregar_tileset(tileset_untitled);

    DefinicionTilesetTMX tileset_walls;
    tileset_walls.nombre = "walls_and_floors";
    tileset_walls.ruta_imagen = "Assets/Maps/walls_and_floors.png";
    tileset_walls.primer_identificador_global = 4353;
    tileset_walls.ancho_tile = ANCHO_TILE_PIXELES;
    tileset_walls.alto_tile = ALTO_TILE_PIXELES;
    tileset_walls.cantidad_de_columnas = 16;
    tileset_walls.cantidad_de_tiles = 688;
    tileset_walls.ancho_imagen = 256;
    tileset_walls.alto_imagen = 688;
    escritor.agregar_tileset(tileset_walls);
}

void ExportadorDeSectorTMX::configurar_tilesets_granja() {
    DefinicionTilesetTMX tileset_extra;
    tileset_extra.nombre = "extra_tiles";
    tileset_extra.ruta_imagen = "Assets/Maps/spring_outdoorTileSheet_extra.png";
    tileset_extra.primer_identificador_global = 1;
    tileset_extra.ancho_tile = ANCHO_TILE_PIXELES;
    tileset_extra.alto_tile = ALTO_TILE_PIXELES;
    tileset_extra.cantidad_de_columnas = 8;
    tileset_extra.cantidad_de_tiles = 64;
    tileset_extra.ancho_imagen = 128;
    tileset_extra.alto_imagen = 128;
    escritor.agregar_tileset(tileset_extra);

    DefinicionTilesetTMX tileset_exteriores = CatalogoDeTerrenos::obtener_tileset_sector(sector);
    tileset_exteriores.propiedades_de_tiles[587]["Diggable"] = "T";
    escritor.agregar_tileset(tileset_exteriores);

    DefinicionTilesetTMX tileset_casas;
    tileset_casas.nombre = NOMBRE_TILESET_HOUSES;
    tileset_casas.ruta_imagen = RUTA_TILESET_HOUSES;
    tileset_casas.primer_identificador_global = FIRST_GID_HOUSES;
    tileset_casas.ancho_tile = ANCHO_TILE_PIXELES;
    tileset_casas.alto_tile = ALTO_TILE_PIXELES;
    tileset_casas.cantidad_de_columnas = COLUMNAS_TILESET_HOUSES;
    tileset_casas.cantidad_de_tiles = TOTAL_TILES_HOUSES;
    tileset_casas.ancho_imagen = ANCHO_IMAGEN_HOUSES;
    tileset_casas.alto_imagen = ALTO_IMAGEN_HOUSES;
    escritor.agregar_tileset(tileset_casas);
}

void ExportadorDeSectorTMX::configurar_tilesets_pueblo() {
    DefinicionTilesetTMX tileset_paisaje;
    tileset_paisaje.nombre = "Landscape";
    tileset_paisaje.ruta_imagen = "Assets/Maps/spring_outdoorsTileSheet.png";
    tileset_paisaje.primer_identificador_global = 1;
    tileset_paisaje.ancho_tile = ANCHO_TILE_PIXELES;
    tileset_paisaje.alto_tile = ALTO_TILE_PIXELES;
    tileset_paisaje.cantidad_de_columnas = 25;
    tileset_paisaje.cantidad_de_tiles = 1975;
    tileset_paisaje.ancho_imagen = 400;
    tileset_paisaje.alto_imagen = 1264;
    escritor.agregar_tileset(tileset_paisaje);

    DefinicionTilesetTMX tileset_pueblo = CatalogoDeTerrenos::obtener_tileset_sector(sector);
    tileset_pueblo.primer_identificador_global = FIRST_GID_PUEBLO;
    escritor.agregar_tileset(tileset_pueblo);
}

void ExportadorDeSectorTMX::configurar_tileset() {
    if (sector == SectorActual::MERCADO) {
        configurar_tilesets_mercado();
    } else if (sector == SectorActual::GRANJA) {
        configurar_tilesets_granja();
    } else if (sector == SectorActual::PUEBLO) {
        configurar_tilesets_pueblo();
    } else {
        escritor.agregar_tileset(CatalogoDeTerrenos::obtener_tileset_sector(sector));
    }
}

void ExportadorDeSectorTMX::exportar_capas_de_tiles(const MapaEditable& mapa) {
    std::vector<uint32_t> tiles_suelo = mapa.exportar_tiles_de_capa(TipoCapa::SUELO);
    std::vector<uint32_t> tiles_estructuras = mapa.exportar_tiles_de_capa(TipoCapa::ESTRUCTURAS);
    std::vector<uint32_t> tiles_frente = mapa.exportar_tiles_de_capa(TipoCapa::FRENTE);
    int total_columnas = mapa.obtener_cantidad_de_columnas();
    int total_filas = mapa.obtener_cantidad_de_filas();
    size_t total_casillas = static_cast<size_t>(total_columnas) * static_cast<size_t>(total_filas);

    if (sector == SectorActual::PUEBLO) {
        for (size_t indice = 0; indice < total_casillas; ++indice) {
            tiles_suelo[indice] = traducir_tile_pueblo_para_exportar(tiles_suelo[indice]);
            tiles_estructuras[indice] =
                traducir_tile_pueblo_para_exportar(tiles_estructuras[indice]);
            tiles_frente[indice] = traducir_tile_pueblo_para_exportar(tiles_frente[indice]);
        }
    }

    std::vector<uint32_t> tiles_colisiones(total_casillas, 0);
    for (size_t indice_casilla = 0; indice_casilla < total_casillas; ++indice_casilla) {
        int fila = static_cast<int>(indice_casilla / static_cast<size_t>(total_columnas));
        int columna = static_cast<int>(indice_casilla % static_cast<size_t>(total_columnas));

        CasillaDelMapa casilla_suelo = mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila);
        CasillaDelMapa casilla_estructuras =
            mapa.obtener_casilla_en_capa(TipoCapa::ESTRUCTURAS, columna, fila);
        CasillaDelMapa casilla_frente =
            mapa.obtener_casilla_en_capa(TipoCapa::FRENTE, columna, fila);

        bool bloquea_por_propiedad =
            casilla_suelo.tiene_propiedad(PropiedadDeCasilla::BLOQUEA) ||
            casilla_estructuras.tiene_propiedad(PropiedadDeCasilla::BLOQUEA) ||
            casilla_frente.tiene_propiedad(PropiedadDeCasilla::BLOQUEA);
        bool bloquea_por_tile_estructura =
            (sector != SectorActual::MERCADO && tiles_estructuras[indice_casilla] != 0);
        if (bloquea_por_propiedad || bloquea_por_tile_estructura) {
            tiles_colisiones[indice_casilla] = 1;
        }
    }

    CapasDeExportacionTMX capas{
        total_columnas,
        total_filas,
        tiles_suelo,
        tiles_estructuras,
        tiles_frente,
        tiles_colisiones};
    EscritorDeEstructurasTMX::escribir_entidades_del_sector(sector, mapa, capas);

    escritor.definir_capa_de_tiles(CAPA_SUELO_TMX, std::move(tiles_suelo));
    escritor.definir_capa_de_tiles(CAPA_ESTRUCTURAS_TMX, std::move(tiles_estructuras));
    escritor.definir_capa_de_tiles(CAPA_FRENTE_TMX, std::move(tiles_frente));
    if (sector != SectorActual::MERCADO) {
        std::vector<uint32_t> capa_vacia(total_casillas, 0);
        escritor.definir_capa_de_tiles(CAPA_ALWAYS_FRONT_TMX, capa_vacia);
        escritor.definir_capa_de_tiles(CAPA_ALWAYS_FRONT_2_TMX, std::move(capa_vacia));
    }
    escritor.definir_capa_de_tiles(CAPA_COLISIONES_TMX, std::move(tiles_colisiones));
}

void ExportadorDeSectorTMX::casilla_delante_de_la_puerta(
    const MapaEditable& mapa, int posicion_x, int posicion_y, int ancho, int alto, int& columna,
    int& fila) const {
    const int primera_columna = posicion_x / ANCHO_TILE_PIXELES;
    const int primera_fila = posicion_y / ALTO_TILE_PIXELES;
    const int columnas = ancho / ANCHO_TILE_PIXELES;
    const int filas = alto / ALTO_TILE_PIXELES;
    columna = primera_columna;
    fila = (posicion_y + alto) / ALTO_TILE_PIXELES;
    if (primera_columna <= 0) {
        columna = primera_columna + columnas;
        fila = primera_fila;
    } else if (primera_columna + columnas >= mapa.obtener_cantidad_de_columnas()) {
        columna = primera_columna - 1;
        fila = primera_fila;
    } else if (primera_fila <= 0) {
        fila = 1;
    } else if (primera_fila + filas >= mapa.obtener_cantidad_de_filas()) {
        fila = std::max(0, primera_fila - 2);
    }
}

std::map<TipoEntidad, ExportadorDeSectorTMX::DefinicionTransicionTMX>
ExportadorDeSectorTMX::construir_transiciones_por_tipo() const {
    return {
        {TipoEntidad::CABANIA,
         {DESTINO_CABANIA,
          COLUMNA_SPAWN_CASA,
          FILA_SPAWN_CASA,
          LLEGADA_ENTRADA,
          LLEGADA_PUERTA_DE_LA_CASA}},
        {TipoEntidad::CENTRO_COMUNITARIO,
         {DESTINO_CENTRO_COMUNITARIO,
          COLUMNA_SPAWN_CENTRO,
          FILA_SPAWN_CENTRO,
          LLEGADA_ENTRADA,
          LLEGADA_PUERTA_DEL_CENTRO}},
        {TipoEntidad::MERCADO,
         {DESTINO_MERCADO,
          destinos.columna_destino_mercado,
          destinos.fila_destino_mercado,
          LLEGADA_ENTRADA,
          LLEGADA_PUERTA_DEL_MERCADO}},
        {TipoEntidad::TRANSICION_PUEBLO,
         {DESTINO_PUEBLO,
          destinos.columna_destino_pueblo,
          destinos.fila_destino_pueblo,
          LLEGADA_DESDE_LA_GRANJA,
          LLEGADA_DESDE_EL_PUEBLO}},
        {TipoEntidad::TRANSICION_GRANJA,
         {DESTINO_GRANJA,
          destinos.columna_destino_granja,
          destinos.fila_destino_granja,
          LLEGADA_DESDE_EL_PUEBLO,
          LLEGADA_DESDE_LA_GRANJA}},
        {TipoEntidad::ENTRADA_CAVERNA,
         {DESTINO_CAVERNA,
          destinos.columna_destino_caverna,
          destinos.fila_destino_caverna,
          "",
          LLEGADA_CUEVA}},
        {TipoEntidad::SALIDA_CAVERNA,
         {DESTINO_GRANJA,
          destinos.columna_salida_caverna,
          destinos.fila_salida_caverna,
          LLEGADA_CUEVA,
          ""}},
        {TipoEntidad::ESCALERA_NIVEL, {DESTINO_SIGUIENTE_NIVEL, 0, 0, "", ""}}};
}

void ExportadorDeSectorTMX::exportar_transicion_entidad(
    const MapaEditable& mapa, const EntidadDelMapa& entidad,
    const DefinicionTransicionTMX& definicion) {
    int columna = 0;
    int fila = 0;
    int ancho_casillas = 0;
    int alto_casillas = 0;
    entidad.consultar_origen(columna, fila);
    entidad.consultar_dimensiones(ancho_casillas, alto_casillas);

    int columna_zona = columna;
    int fila_zona = fila;
    int ancho_zona = ancho_casillas;
    int alto_zona = alto_casillas;

    const auto& zonas_puerta = obtener_zonas_puerta_por_tipo();
    auto iterador_zona = zonas_puerta.find(entidad.obtener_tipo());
    if (iterador_zona != zonas_puerta.end()) {
        columna_zona = columna + iterador_zona->second.desplazamiento_columna;
        fila_zona = fila + iterador_zona->second.desplazamiento_fila;
        ancho_zona = iterador_zona->second.ancho_casillas;
        alto_zona = iterador_zona->second.alto_casillas;
    } else if (MapaEditable::es_transicion_de_borde(entidad.obtener_tipo()) && fila == 0) {
        alto_zona = 2;
    }

    int posicion_x_pixeles = columna_zona * ANCHO_TILE_PIXELES;
    int posicion_y_pixeles = fila_zona * ALTO_TILE_PIXELES;
    int ancho_pixeles = ancho_zona * ANCHO_TILE_PIXELES;
    int alto_pixeles = alto_zona * ALTO_TILE_PIXELES;

    escritor.agregar_transicion(
        CAPA_TRANSICIONES_TMX,
        posicion_x_pixeles,
        posicion_y_pixeles,
        ancho_pixeles,
        alto_pixeles,
        definicion.mapa_destino,
        definicion.columna_destino,
        definicion.fila_destino,
        definicion.llegada);

    const std::string llegada_propia = definicion.llegada_propia;
    if (!llegada_propia.empty()) {
        int columna_llegada = 0;
        int fila_llegada = 0;
        casilla_delante_de_la_puerta(
            mapa,
            posicion_x_pixeles,
            posicion_y_pixeles,
            ancho_pixeles,
            alto_pixeles,
            columna_llegada,
            fila_llegada);
        escritor
            .agregar_llegada(CAPA_TRANSICIONES_TMX, llegada_propia, columna_llegada, fila_llegada);
    }
}

void ExportadorDeSectorTMX::exportar_puesto_comerciante(
    const MapaEditable& mapa, const EntidadDelMapa& entidad, const char* id_puesto) {
    int columna = 0;
    int fila = 0;
    entidad.consultar_origen(columna, fila);

    int columna_atencion = columna;
    int fila_atencion = fila;
    bool tiene_atencion = false;
    entidad.consultar_punto_de_atencion(columna_atencion, fila_atencion, tiene_atencion);

    int columna_interaccion = 0;
    int fila_interaccion = 0;
    int columna_calculada = 0;
    int fila_calculada = 0;
    mapa.calcular_interaccion_puesto(
        columna,
        fila,
        entidad.obtener_orientacion(),
        columna_interaccion,
        fila_interaccion,
        columna_calculada,
        fila_calculada);

    if (!tiene_atencion) {
        columna_atencion = columna_calculada;
        fila_atencion = fila_calculada;
    }

    escritor.agregar_puesto(
        CAPA_INTERACCIONES_TMX,
        columna_interaccion * ANCHO_TILE_PIXELES,
        fila_interaccion * ALTO_TILE_PIXELES,
        ANCHO_TILE_PIXELES,
        ALTO_TILE_PIXELES,
        id_puesto,
        columna_atencion,
        fila_atencion,
        columna,
        fila,
        entidad.obtener_orientacion(),
        true);
}

void ExportadorDeSectorTMX::exportar_salida_mercado(const MapaEditable& mapa) {
    int columna_puerta = mapa.obtener_cantidad_de_columnas() / 2;
    int fila_puerta = mapa.obtener_cantidad_de_filas() - 1;
    escritor.agregar_transicion(
        CAPA_TRANSICIONES_TMX,
        columna_puerta * ANCHO_TILE_PIXELES,
        fila_puerta * ALTO_TILE_PIXELES,
        ANCHO_TILE_PIXELES,
        ALTO_TRANSICION_SALIDA_MERCADO_PIXELES,
        DESTINO_PUEBLO,
        destinos.columna_destino_pueblo,
        destinos.fila_destino_pueblo,
        LLEGADA_PUERTA_DEL_MERCADO);
    escritor
        .agregar_llegada(CAPA_TRANSICIONES_TMX, LLEGADA_ENTRADA, columna_puerta, fila_puerta - 2);
}

void ExportadorDeSectorTMX::exportar_entidades(const MapaEditable& mapa) {
    const auto& puestos_por_tipo = obtener_puestos_por_tipo();
    const std::map<TipoEntidad, DefinicionTransicionTMX> transiciones_por_tipo =
        construir_transiciones_por_tipo();

    const std::vector<EntidadDelMapa>& entidades = mapa.listar_todas_las_entidades();
    for (const EntidadDelMapa& entidad : entidades) {
        TipoEntidad tipo = entidad.obtener_tipo();
        auto iterador_transicion = transiciones_por_tipo.find(tipo);
        if (iterador_transicion != transiciones_por_tipo.end()) {
            exportar_transicion_entidad(mapa, entidad, iterador_transicion->second);
            continue;
        }

        if (GestorDeEntidades::es_puesto_comerciante(tipo)) {
            auto iterador_puesto = puestos_por_tipo.find(tipo);
            if (iterador_puesto != puestos_por_tipo.end()) {
                exportar_puesto_comerciante(mapa, entidad, iterador_puesto->second);
            }
        }
    }

    if (sector == SectorActual::MERCADO) {
        exportar_salida_mercado(mapa);
    }
}

bool ExportadorDeSectorTMX::exportar_a_archivo(const std::string& ruta_archivo_destino) const {
    return escritor.guardar(ruta_archivo_destino);
}
