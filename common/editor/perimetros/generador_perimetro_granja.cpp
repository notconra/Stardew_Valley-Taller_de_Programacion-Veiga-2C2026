#include "generador_perimetro_granja.h"

#include <array>

#include "editor/catalogo_de_estampas.h"
#include "editor/mapa_editable.h"
#include "propiedad_de_casilla.h"

bool GeneradorPerimetroGranja::fila_tiene_transicion(
    const MapaEditable& mapa, int fila, bool es_oeste) {
    return es_oeste ? mapa.fila_ocupada_por_transicion_oeste(fila)
                    : mapa.fila_ocupada_por_transicion_este(fila);
}

void GeneradorPerimetroGranja::elegir_tiles_laterales(
    const MapaEditable& mapa, int fila, int fila_sur, bool es_oeste, const TilesBordeLateral& tiles,
    uint32_t& tile_a, uint32_t& tile_b) {
    if (fila == 0) {
        tile_a = tiles.inicio;
        tile_b = tiles.inicio;
    } else if (fila + 1 < fila_sur && fila_tiene_transicion(mapa, fila + 1, es_oeste)) {
        tile_a = tiles.roca;
        tile_b = tiles.roca;
    } else if (fila + 2 < fila_sur && fila_tiene_transicion(mapa, fila + 2, es_oeste)) {
        tile_a = tiles.pared;
        tile_b = tiles.pared;
    } else if (fila + 3 < fila_sur && fila_tiene_transicion(mapa, fila + 3, es_oeste)) {
        tile_a = tiles.fin;
        tile_b = tiles.fin;
    } else if (fila > 0 && fila_tiene_transicion(mapa, fila - 1, es_oeste)) {
        tile_a = tiles.inicio;
        tile_b = tiles.inicio;
    } else {
        tile_a = tiles.alterno_a;
        tile_b = tiles.alterno_b;
    }
}

void GeneradorPerimetroGranja::pintar_casilla_lateral(
    MapaEditable& mapa, int columna, int fila_lateral, uint32_t tile_a, uint32_t tile_b,
    uint32_t tile_paso_lateral) {
    if (tile_paso_lateral != 0) {
        abrir_paso_libre(
            mapa,
            columna,
            fila_lateral,
            tile_paso_lateral,
            PropiedadDeCasilla::DECORABLE);
        return;
    }
    uint32_t tile_lateral = (fila_lateral % 2 == 0) ? tile_a : tile_b;
    pintar_pared_bloqueante(
        mapa,
        columna,
        fila_lateral,
        CatalogoDeEstampas::TILE_PASTO_OSCURO_PERIMETRAL,
        PropiedadDeCasilla::DECORABLE,
        tile_lateral);
}

void GeneradorPerimetroGranja::generar_muro_norte(MapaEditable& mapa, int cantidad_de_columnas) {
    static constexpr std::array<uint32_t, 4> TILES_IZQUIERDA = {
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_IZQ_0,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_IZQ_1,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_IZQ_2,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_IZQ_3};
    static constexpr std::array<uint32_t, 4> TILES_CENTRO = {
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_FILA_0,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_FILA_1,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_FILA_2,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_FILA_3};
    static constexpr std::array<uint32_t, 4> TILES_DERECHA = {
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_DER_0,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_DER_1,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_DER_2,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_DER_3};

    for (int columna = 0; columna < cantidad_de_columnas; ++columna) {
        bool abierta_por_transicion = mapa.columna_ocupada_por_transicion_norte(columna);
        for (int fila = 0; fila < MapaEditable::ALTO_VALLA_NORTE_CASILLAS; ++fila) {
            if (abierta_por_transicion) {
                abrir_paso_libre(
                    mapa,
                    columna,
                    fila,
                    CatalogoDeEstampas::TILE_PASO_MADERA_GRANJA,
                    PropiedadDeCasilla::DECORABLE);
                continue;
            }
            uint32_t tile_muro = TILES_CENTRO[fila];
            if (columna == 0) {
                tile_muro = TILES_IZQUIERDA[fila];
            } else if (columna == cantidad_de_columnas - 1) {
                tile_muro = TILES_DERECHA[fila];
            }
            pintar_pared_bloqueante(
                mapa,
                columna,
                fila,
                CatalogoDeEstampas::TILE_PASTO_OSCURO_PERIMETRAL,
                PropiedadDeCasilla::DECORABLE,
                tile_muro);
        }
    }
}

void GeneradorPerimetroGranja::generar_muro_sur(
    MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas) {
    int fila_sur = cantidad_de_filas - 1;
    for (int columna = 0; columna < cantidad_de_columnas; ++columna) {
        bool abierta_por_transicion =
            mapa.columna_ocupada_por_transicion_sur(columna) ||
            (columna == 0 && mapa.fila_ocupada_por_transicion_oeste(fila_sur)) ||
            (columna == cantidad_de_columnas - 1 &&
             mapa.fila_ocupada_por_transicion_este(fila_sur));
        if (abierta_por_transicion) {
            abrir_paso_libre(
                mapa,
                columna,
                fila_sur,
                CatalogoDeEstampas::TILE_PASO_MADERA_GRANJA,
                PropiedadDeCasilla::DECORABLE);
            continue;
        }
        uint32_t tile_borde_sur = CatalogoDeEstampas::TILE_BORDE_SUR_BORDE_GRANJA;
        if (columna == 0) {
            tile_borde_sur = CatalogoDeEstampas::TILE_BORDE_SUR_ESQUINA_IZQ;
        } else if (columna == cantidad_de_columnas - 1) {
            tile_borde_sur = CatalogoDeEstampas::TILE_BORDE_SUR_ESQUINA_DER;
        }
        pintar_pared_bloqueante(
            mapa,
            columna,
            fila_sur,
            CatalogoDeEstampas::TILE_BORDE_SUR_TIERRA_GRANJA,
            PropiedadDeCasilla::DECORABLE,
            tile_borde_sur);
    }
}

void GeneradorPerimetroGranja::generar_muros_laterales(
    MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas) {
    static constexpr TilesBordeLateral TILES_OESTE = {
        CatalogoDeEstampas::TILE_ACANTILADO_OESTE_INICIO,
        CatalogoDeEstampas::TILE_ACANTILADO_OESTE_ROCA,
        CatalogoDeEstampas::TILE_ACANTILADO_OESTE_PARED,
        CatalogoDeEstampas::TILE_ACANTILADO_OESTE_FIN,
        CatalogoDeEstampas::TILE_ACANTILADO_OESTE_A,
        CatalogoDeEstampas::TILE_ACANTILADO_OESTE_B};
    static constexpr TilesBordeLateral TILES_ESTE = {
        CatalogoDeEstampas::TILE_ACANTILADO_ESTE_INICIO,
        CatalogoDeEstampas::TILE_ACANTILADO_ESTE_ROCA,
        CatalogoDeEstampas::TILE_ACANTILADO_ESTE_PARED,
        CatalogoDeEstampas::TILE_ACANTILADO_ESTE_FIN,
        CatalogoDeEstampas::TILE_ACANTILADO_ESTE_A,
        CatalogoDeEstampas::TILE_ACANTILADO_ESTE_B};

    int fila_sur = cantidad_de_filas - 1;
    for (int fila = 0; fila < fila_sur; ++fila) {
        uint32_t tile_paso_oeste = fila_tiene_transicion(mapa, fila, true)
                                       ? CatalogoDeEstampas::TILE_PASO_TIERRA_GRANJA
                                       : 0;
        uint32_t tile_paso_este = fila_tiene_transicion(mapa, fila, false)
                                      ? CatalogoDeEstampas::TILE_PASO_TIERRA_GRANJA
                                      : 0;

        uint32_t tile_oeste_a = 0;
        uint32_t tile_oeste_b = 0;
        if (tile_paso_oeste == 0) {
            elegir_tiles_laterales(
                mapa,
                fila,
                fila_sur,
                true,
                TILES_OESTE,
                tile_oeste_a,
                tile_oeste_b);
        }

        uint32_t tile_este_a = 0;
        uint32_t tile_este_b = 0;
        if (tile_paso_este == 0) {
            elegir_tiles_laterales(
                mapa,
                fila,
                fila_sur,
                false,
                TILES_ESTE,
                tile_este_a,
                tile_este_b);
        }

        pintar_casilla_lateral(mapa, 0, fila, tile_oeste_a, tile_oeste_b, tile_paso_oeste);
        pintar_casilla_lateral(
            mapa,
            cantidad_de_columnas - 1,
            fila,
            tile_este_a,
            tile_este_b,
            tile_paso_este);
    }
}

void GeneradorPerimetroGranja::generar(MapaEditable& mapa) const {
    int cantidad_de_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_de_filas = mapa.obtener_cantidad_de_filas();
    if (cantidad_de_filas <
            (MapaEditable::ALTO_VALLA_NORTE_CASILLAS + MapaEditable::ALTO_VALLA_SUR_CASILLAS) ||
        cantidad_de_columnas <
            (MapaEditable::ANCHO_VALLA_OESTE_CASILLAS + MapaEditable::ANCHO_VALLA_ESTE_CASILLAS)) {
        return;
    }

    generar_muro_norte(mapa, cantidad_de_columnas);
    generar_muro_sur(mapa, cantidad_de_columnas, cantidad_de_filas);
    generar_muros_laterales(mapa, cantidad_de_columnas, cantidad_de_filas);
}
