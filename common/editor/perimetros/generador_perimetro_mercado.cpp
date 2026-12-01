#include "generador_perimetro_mercado.h"

#include <map>
#include <unordered_set>

#include "editor/capa_del_mapa.h"
#include "editor/catalogo_de_terrenos.h"
#include "editor/mapa_editable.h"
#include "propiedad_de_casilla.h"

bool GeneradorPerimetroMercado::es_tile_perimetro(uint32_t id_tile) {
    static const std::unordered_set<uint32_t> TILES_PERIMETRO = {
        1,    22,   113,  162,  163,  164,  166,  167,  2177, 2179, 2186, 2188,
        2241, 2245, 2273, 2307, 2337, 2338, 2339, 2340, 2342, 2343, 2344, 4385};
    return TILES_PERIMETRO.contains(id_tile);
}

void GeneradorPerimetroMercado::limpiar_casilla_si_es_perimetro(
    MapaEditable& mapa, TipoCapa capa, int columna, int fila) {
    uint32_t id_tile = mapa.obtener_casilla_en_capa(capa, columna, fila).obtener_id_tile();
    if (es_tile_perimetro(id_tile)) {
        mapa.borrar_en_capa(capa, columna, fila);
    }
}

void GeneradorPerimetroMercado::limpiar_perimetro_anterior(
    MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas) {
    uint32_t tile_suelo_mercado = CatalogoDeTerrenos::obtener_tile_base(SectorActual::MERCADO);
    for (int fila = 0; fila < cantidad_de_filas; ++fila) {
        for (int columna = 0; columna < cantidad_de_columnas; ++columna) {
            bool es_muro_norte = (fila < 4);
            bool es_lateral = (columna == 0 || columna == cantidad_de_columnas - 1);
            bool es_muro_sur = (fila == cantidad_de_filas - 1);

            if (!es_muro_norte && !es_lateral && !es_muro_sur) {
                uint32_t tile_suelo =
                    mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila).obtener_id_tile();
                if (tile_suelo == 0 || es_tile_perimetro(tile_suelo)) {
                    mapa.pintar_en_capa(
                        TipoCapa::SUELO,
                        columna,
                        fila,
                        tile_suelo_mercado,
                        PropiedadDeCasilla::DECORABLE);
                }
                limpiar_casilla_si_es_perimetro(mapa, TipoCapa::ESTRUCTURAS, columna, fila);
                limpiar_casilla_si_es_perimetro(mapa, TipoCapa::FRENTE, columna, fila);
            } else if (
                fila >= 1 && fila <= 4 && columna >= 1 && columna < cantidad_de_columnas - 1) {
                limpiar_casilla_si_es_perimetro(mapa, TipoCapa::ESTRUCTURAS, columna, fila);
                limpiar_casilla_si_es_perimetro(mapa, TipoCapa::FRENTE, columna, fila);
            }
        }
    }
}

void GeneradorPerimetroMercado::generar_muro_norte(MapaEditable& mapa, int cantidad_de_columnas) {
    pintar_pared_bloqueante(
        mapa,
        0,
        0,
        0,
        PropiedadDeCasilla::BLOQUEA,
        TILE_TECHO_ESQUINA_NOROESTE);
    pintar_pared_bloqueante(
        mapa,
        cantidad_de_columnas - 1,
        0,
        0,
        PropiedadDeCasilla::BLOQUEA,
        TILE_TECHO_ESQUINA_NORESTE);
    for (int columna = 1; columna < cantidad_de_columnas - 1; ++columna) {
        pintar_pared_bloqueante(mapa, columna, 0, 0, PropiedadDeCasilla::BLOQUEA, TILE_TECHO_NORTE);
    }

    for (int fila = 1; fila <= 2; ++fila) {
        mapa.pintar_en_capa(TipoCapa::SUELO, 0, fila, 0, PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            0,
            fila,
            TILE_PARED_LATERAL_OESTE,
            PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::SUELO,
            cantidad_de_columnas - 1,
            fila,
            0,
            PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            cantidad_de_columnas - 1,
            fila,
            TILE_PARED_LATERAL_ESTE,
            PropiedadDeCasilla::BLOQUEA);
        for (int columna = 1; columna < cantidad_de_columnas - 1; ++columna) {
            mapa.pintar_en_capa(
                TipoCapa::SUELO,
                columna,
                fila,
                TILE_PIEDRA_PARED_NORTE,
                PropiedadDeCasilla::BLOQUEA);
        }
    }

    mapa.pintar_en_capa(TipoCapa::SUELO, 0, 3, 0, PropiedadDeCasilla::BLOQUEA);
    mapa.pintar_en_capa(
        TipoCapa::ESTRUCTURAS,
        0,
        3,
        TILE_PARED_LATERAL_OESTE,
        PropiedadDeCasilla::BLOQUEA);
    mapa.pintar_en_capa(
        TipoCapa::SUELO,
        cantidad_de_columnas - 1,
        3,
        0,
        PropiedadDeCasilla::BLOQUEA);
    mapa.pintar_en_capa(
        TipoCapa::ESTRUCTURAS,
        cantidad_de_columnas - 1,
        3,
        TILE_PARED_LATERAL_ESTE,
        PropiedadDeCasilla::BLOQUEA);
    for (int columna = 1; columna < cantidad_de_columnas - 1; ++columna) {
        mapa.pintar_en_capa(
            TipoCapa::SUELO,
            columna,
            3,
            TILE_MOLDURA_PARED_NORTE,
            PropiedadDeCasilla::BLOQUEA);
        mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna, 3);
    }
}

void GeneradorPerimetroMercado::generar_muros_laterales(
    MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas) {
    for (int fila = 4; fila < cantidad_de_filas - 2; ++fila) {
        mapa.pintar_en_capa(TipoCapa::SUELO, 0, fila, 0, PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            0,
            fila,
            TILE_PARED_LATERAL_OESTE,
            PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::SUELO,
            cantidad_de_columnas - 1,
            fila,
            0,
            PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            cantidad_de_columnas - 1,
            fila,
            TILE_PARED_LATERAL_ESTE,
            PropiedadDeCasilla::BLOQUEA);
    }
}

void GeneradorPerimetroMercado::generar_muro_sur(
    MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas) {
    int columna_puerta = cantidad_de_columnas / 2;
    int fila_zocalo = cantidad_de_filas - 2;
    int fila_inferior = cantidad_de_filas - 1;
    uint32_t tile_suelo_mercado = CatalogoDeTerrenos::obtener_tile_base(SectorActual::MERCADO);

    std::map<int, TilesColumnaSur> tiles_por_columna;
    tiles_por_columna.emplace(
        0,
        TilesColumnaSur{TILE_ZOCALO_SUR_ESQUINA_OESTE, TILE_BASE_SUR_POR_DEFECTO, 0});
    tiles_por_columna.emplace(
        columna_puerta - 1,
        TilesColumnaSur{
            TILE_ZOCALO_SUR_MARCO_PUERTA_IZQ,
            TILE_BASE_SUR_PUERTA_IZQ,
            TILE_FRENTE_ZOCALO_PUERTA_IZQ});
    tiles_por_columna.emplace(
        columna_puerta + 1,
        TilesColumnaSur{
            TILE_ZOCALO_SUR_MARCO_PUERTA_DER,
            TILE_BASE_SUR_PUERTA_DER,
            TILE_FRENTE_ZOCALO_PUERTA_DER});
    tiles_por_columna.emplace(
        cantidad_de_columnas - 1,
        TilesColumnaSur{TILE_ZOCALO_SUR_ESQUINA_ESTE, TILE_BASE_SUR_POR_DEFECTO, 0});
    tiles_por_columna.emplace(
        1,
        TilesColumnaSur{
            TILE_ZOCALO_SUR_POR_DEFECTO,
            TILE_BASE_SUR_POR_DEFECTO,
            TILE_FRENTE_ZOCALO_IZQ_1});
    tiles_por_columna.emplace(
        cantidad_de_columnas - 2,
        TilesColumnaSur{
            TILE_ZOCALO_SUR_POR_DEFECTO,
            TILE_BASE_SUR_POR_DEFECTO,
            TILE_FRENTE_ZOCALO_DER_1});

    for (int columna = 0; columna < cantidad_de_columnas; ++columna) {
        if (columna == columna_puerta) {
            abrir_paso_libre(
                mapa,
                columna,
                fila_zocalo,
                tile_suelo_mercado,
                PropiedadDeCasilla::DECORABLE);
            mapa.pintar_en_capa(
                TipoCapa::SUELO,
                columna,
                fila_inferior,
                tile_suelo_mercado,
                PropiedadDeCasilla::DECORABLE);
            mapa.pintar_en_capa(
                TipoCapa::ESTRUCTURAS,
                columna,
                fila_inferior,
                TILE_ZOCALO_SUR_POR_DEFECTO,
                PropiedadDeCasilla::NINGUNA);
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna, fila_inferior);
            continue;
        }

        TilesColumnaSur tiles{
            TILE_ZOCALO_SUR_POR_DEFECTO,
            TILE_BASE_SUR_POR_DEFECTO,
            TILE_FRENTE_ZOCALO_POR_DEFECTO};
        auto iterador = tiles_por_columna.find(columna);
        if (iterador != tiles_por_columna.end()) {
            tiles = iterador->second;
        }

        if (columna == 0 || columna == cantidad_de_columnas - 1) {
            mapa.pintar_en_capa(
                TipoCapa::SUELO,
                columna,
                fila_zocalo,
                0,
                PropiedadDeCasilla::BLOQUEA);
            mapa.pintar_en_capa(
                TipoCapa::ESTRUCTURAS,
                columna,
                fila_zocalo,
                tiles.zocalo,
                PropiedadDeCasilla::BLOQUEA);
        } else {
            uint32_t tile_suelo_zocalo =
                mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila_zocalo)
                    .obtener_id_tile();
            if (tile_suelo_zocalo == 0 || es_tile_perimetro(tile_suelo_zocalo)) {
                mapa.pintar_en_capa(
                    TipoCapa::SUELO,
                    columna,
                    fila_zocalo,
                    tile_suelo_mercado,
                    PropiedadDeCasilla::DECORABLE);
            }
            limpiar_casilla_si_es_perimetro(mapa, TipoCapa::ESTRUCTURAS, columna, fila_zocalo);
        }

        mapa.pintar_en_capa(
            TipoCapa::SUELO,
            columna,
            fila_inferior,
            0,
            PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            columna,
            fila_inferior,
            tiles.base,
            PropiedadDeCasilla::BLOQUEA);
        if (tiles.frente > 0) {
            mapa.pintar_en_capa(TipoCapa::FRENTE, columna, fila_zocalo, tiles.frente, 0);
        } else {
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna, fila_zocalo);
        }
        mapa.borrar_en_capa(TipoCapa::FRENTE, columna, fila_inferior);
    }
}

void GeneradorPerimetroMercado::generar(MapaEditable& mapa) const {
    int cantidad_de_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_de_filas = mapa.obtener_cantidad_de_filas();
    if (cantidad_de_columnas < 4 || cantidad_de_filas < 6) {
        return;
    }

    limpiar_perimetro_anterior(mapa, cantidad_de_columnas, cantidad_de_filas);
    generar_muro_norte(mapa, cantidad_de_columnas);
    generar_muros_laterales(mapa, cantidad_de_columnas, cantidad_de_filas);
    generar_muro_sur(mapa, cantidad_de_columnas, cantidad_de_filas);
}
