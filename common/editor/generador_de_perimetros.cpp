#include "generador_de_perimetros.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <vector>

#include "capa_del_mapa.h"
#include "casilla_del_mapa.h"
#include "catalogo_de_estampas.h"
#include "catalogo_de_terrenos.h"
#include "entidad_del_mapa.h"
#include "mapa_editable.h"
#include "propiedad_de_casilla.h"

void GeneradorDePerimetros::pintar_borde_lateral_granja(
    MapaEditable& mapa, int columna, int fila_lateral, uint32_t tile_a, uint32_t tile_b,
    uint32_t tile_paso_lateral) {
    if (tile_paso_lateral != 0) {
        mapa.pintar_en_capa(
            TipoCapa::SUELO,
            columna,
            fila_lateral,
            tile_paso_lateral,
            PropiedadDeCasilla::DECORABLE);
        mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna, fila_lateral);
        mapa.borrar_en_capa(TipoCapa::FRENTE, columna, fila_lateral);
        return;
    }
    uint32_t tile_lateral = (fila_lateral % 2 == 0) ? tile_a : tile_b;
    mapa.pintar_en_capa(
        TipoCapa::SUELO,
        columna,
        fila_lateral,
        CatalogoDeEstampas::TILE_PASTO_OSCURO_PERIMETRAL,
        PropiedadDeCasilla::DECORABLE);
    mapa.pintar_en_capa(
        TipoCapa::ESTRUCTURAS,
        columna,
        fila_lateral,
        tile_lateral,
        PropiedadDeCasilla::BLOQUEA);
    mapa.borrar_en_capa(TipoCapa::FRENTE, columna, fila_lateral);
}

void GeneradorDePerimetros::generar_muro_perimetral_granja(MapaEditable& mapa) {
    uint8_t propiedad_bloqueo = PropiedadDeCasilla::BLOQUEA;
    uint8_t propiedad_suelo_pasto = PropiedadDeCasilla::DECORABLE;
    uint32_t tile_pasto = CatalogoDeEstampas::TILE_PASTO_OSCURO_PERIMETRAL;
    uint32_t tile_paso_madera = CatalogoDeEstampas::TILE_PASO_MADERA_GRANJA;

    int cantidad_de_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_de_filas = mapa.obtener_cantidad_de_filas();

    if (cantidad_de_filas <
            (MapaEditable::ALTO_VALLA_NORTE_CASILLAS + MapaEditable::ALTO_VALLA_SUR_CASILLAS) ||
        cantidad_de_columnas <
            (MapaEditable::ANCHO_VALLA_OESTE_CASILLAS + MapaEditable::ANCHO_VALLA_ESTE_CASILLAS)) {
        return;
    }

    // 1. Muro de Acantilado Norte (4 filas: 0..3) con esquinas redondeadas
    uint32_t tiles_acantilado_izq[4] = {
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_IZQ_0,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_IZQ_1,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_IZQ_2,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_IZQ_3};
    uint32_t tiles_acantilado_centro[4] = {
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_FILA_0,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_FILA_1,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_FILA_2,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_FILA_3};
    uint32_t tiles_acantilado_der[4] = {
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_DER_0,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_DER_1,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_DER_2,
        CatalogoDeEstampas::TILE_ACANTILADO_NORTE_DER_3};

    int columna_norte = 0;
    while (columna_norte < cantidad_de_columnas) {
        bool abierta_por_transicion = mapa.columna_ocupada_por_transicion_norte(columna_norte);
        int fila_norte = 0;
        while (fila_norte < MapaEditable::ALTO_VALLA_NORTE_CASILLAS) {
            if (abierta_por_transicion) {
                mapa.pintar_en_capa(
                    TipoCapa::SUELO,
                    columna_norte,
                    fila_norte,
                    tile_paso_madera,
                    propiedad_suelo_pasto);
                mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_norte, fila_norte);
                mapa.borrar_en_capa(TipoCapa::FRENTE, columna_norte, fila_norte);
            } else {
                uint32_t tile_muro = tiles_acantilado_centro[fila_norte];
                if (columna_norte == 0) {
                    tile_muro = tiles_acantilado_izq[fila_norte];
                } else if (columna_norte == cantidad_de_columnas - 1) {
                    tile_muro = tiles_acantilado_der[fila_norte];
                }
                mapa.pintar_en_capa(
                    TipoCapa::SUELO,
                    columna_norte,
                    fila_norte,
                    tile_pasto,
                    propiedad_suelo_pasto);
                mapa.pintar_en_capa(
                    TipoCapa::ESTRUCTURAS,
                    columna_norte,
                    fila_norte,
                    tile_muro,
                    propiedad_bloqueo);
                mapa.borrar_en_capa(TipoCapa::FRENTE, columna_norte, fila_norte);
            }
            fila_norte++;
        }
        columna_norte++;
    }

    // 2. Borde Sur (1 fila: cantidad_de_filas - 1)
    int fila_sur = cantidad_de_filas - 1;
    int columna_sur = 0;
    while (columna_sur < cantidad_de_columnas) {
        bool abierta_por_transicion =
            mapa.columna_ocupada_por_transicion_sur(columna_sur) ||
            (columna_sur == 0 && mapa.fila_ocupada_por_transicion_oeste(fila_sur)) ||
            (columna_sur == cantidad_de_columnas - 1 &&
             mapa.fila_ocupada_por_transicion_este(fila_sur));
        if (abierta_por_transicion) {
            mapa.pintar_en_capa(
                TipoCapa::SUELO,
                columna_sur,
                fila_sur,
                tile_paso_madera,
                propiedad_suelo_pasto);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_sur, fila_sur);
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_sur, fila_sur);
        } else {
            uint32_t tile_borde_sur = CatalogoDeEstampas::TILE_BORDE_SUR_BORDE_GRANJA;
            if (columna_sur == 0) {
                tile_borde_sur = CatalogoDeEstampas::TILE_BORDE_SUR_ESQUINA_IZQ;
            } else if (columna_sur == cantidad_de_columnas - 1) {
                tile_borde_sur = CatalogoDeEstampas::TILE_BORDE_SUR_ESQUINA_DER;
            }
            mapa.pintar_en_capa(
                TipoCapa::SUELO,
                columna_sur,
                fila_sur,
                CatalogoDeEstampas::TILE_BORDE_SUR_TIERRA_GRANJA,
                propiedad_suelo_pasto);
            mapa.pintar_en_capa(
                TipoCapa::ESTRUCTURAS,
                columna_sur,
                fila_sur,
                tile_borde_sur,
                propiedad_bloqueo);
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_sur, fila_sur);
        }
        columna_sur++;
    }

    // 3. Bordes Laterales Oeste y Este
    int fila_lateral = 0;
    while (fila_lateral < fila_sur) {
        uint32_t tile_paso_oeste = mapa.fila_ocupada_por_transicion_oeste(fila_lateral)
                                       ? CatalogoDeEstampas::TILE_PASO_TIERRA_GRANJA
                                       : 0;
        uint32_t tile_paso_este = mapa.fila_ocupada_por_transicion_este(fila_lateral)
                                      ? CatalogoDeEstampas::TILE_PASO_TIERRA_GRANJA
                                      : 0;
        uint32_t tile_oeste_a = CatalogoDeEstampas::TILE_ACANTILADO_OESTE_A;
        uint32_t tile_oeste_b = CatalogoDeEstampas::TILE_ACANTILADO_OESTE_B;
        if (tile_paso_oeste == 0) {
            if (fila_lateral == 0) {
                tile_oeste_a = CatalogoDeEstampas::TILE_ACANTILADO_OESTE_INICIO;
                tile_oeste_b = CatalogoDeEstampas::TILE_ACANTILADO_OESTE_INICIO;
            } else if (
                fila_lateral + 1 < fila_sur &&
                mapa.fila_ocupada_por_transicion_oeste(fila_lateral + 1)) {
                tile_oeste_a = CatalogoDeEstampas::TILE_ACANTILADO_OESTE_ROCA;
                tile_oeste_b = CatalogoDeEstampas::TILE_ACANTILADO_OESTE_ROCA;
            } else if (
                fila_lateral + 2 < fila_sur &&
                mapa.fila_ocupada_por_transicion_oeste(fila_lateral + 2)) {
                tile_oeste_a = CatalogoDeEstampas::TILE_ACANTILADO_OESTE_PARED;
                tile_oeste_b = CatalogoDeEstampas::TILE_ACANTILADO_OESTE_PARED;
            } else if (
                fila_lateral + 3 < fila_sur &&
                mapa.fila_ocupada_por_transicion_oeste(fila_lateral + 3)) {
                tile_oeste_a = CatalogoDeEstampas::TILE_ACANTILADO_OESTE_FIN;
                tile_oeste_b = CatalogoDeEstampas::TILE_ACANTILADO_OESTE_FIN;
            } else if (
                fila_lateral > 0 && mapa.fila_ocupada_por_transicion_oeste(fila_lateral - 1)) {
                tile_oeste_a = CatalogoDeEstampas::TILE_ACANTILADO_OESTE_INICIO;
                tile_oeste_b = CatalogoDeEstampas::TILE_ACANTILADO_OESTE_INICIO;
            }
        }
        uint32_t tile_este_a = CatalogoDeEstampas::TILE_ACANTILADO_ESTE_A;
        uint32_t tile_este_b = CatalogoDeEstampas::TILE_ACANTILADO_ESTE_B;
        if (tile_paso_este == 0) {
            if (fila_lateral == 0) {
                tile_este_a = CatalogoDeEstampas::TILE_ACANTILADO_ESTE_INICIO;
                tile_este_b = CatalogoDeEstampas::TILE_ACANTILADO_ESTE_INICIO;
            } else if (
                fila_lateral + 1 < fila_sur &&
                mapa.fila_ocupada_por_transicion_este(fila_lateral + 1)) {
                tile_este_a = CatalogoDeEstampas::TILE_ACANTILADO_ESTE_ROCA;
                tile_este_b = CatalogoDeEstampas::TILE_ACANTILADO_ESTE_ROCA;
            } else if (
                fila_lateral + 2 < fila_sur &&
                mapa.fila_ocupada_por_transicion_este(fila_lateral + 2)) {
                tile_este_a = CatalogoDeEstampas::TILE_ACANTILADO_ESTE_PARED;
                tile_este_b = CatalogoDeEstampas::TILE_ACANTILADO_ESTE_PARED;
            } else if (
                fila_lateral + 3 < fila_sur &&
                mapa.fila_ocupada_por_transicion_este(fila_lateral + 3)) {
                tile_este_a = CatalogoDeEstampas::TILE_ACANTILADO_ESTE_FIN;
                tile_este_b = CatalogoDeEstampas::TILE_ACANTILADO_ESTE_FIN;
            } else if (
                fila_lateral > 0 && mapa.fila_ocupada_por_transicion_este(fila_lateral - 1)) {
                tile_este_a = CatalogoDeEstampas::TILE_ACANTILADO_ESTE_INICIO;
                tile_este_b = CatalogoDeEstampas::TILE_ACANTILADO_ESTE_INICIO;
            }
        }
        pintar_borde_lateral_granja(
            mapa,
            0,
            fila_lateral,
            tile_oeste_a,
            tile_oeste_b,
            tile_paso_oeste);
        pintar_borde_lateral_granja(
            mapa,
            cantidad_de_columnas - 1,
            fila_lateral,
            tile_este_a,
            tile_este_b,
            tile_paso_este);
        fila_lateral++;
    }
}

void GeneradorDePerimetros::generar_muro_perimetral_pueblo(MapaEditable& mapa) {
    uint8_t propiedad_bloqueo = PropiedadDeCasilla::BLOQUEA;
    uint8_t propiedad_frente = PropiedadDeCasilla::NINGUNA;
    int cantidad_de_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_de_filas = mapa.obtener_cantidad_de_filas();

    // 1. Borde Norte: Fila 0 (Puntas en Frente), Fila 1 (Riel y postes en Estructuras)
    if (cantidad_de_filas >= 4) {
        // Esquina Noroeste
        if (mapa.columna_ocupada_por_transicion_norte(0) ||
            mapa.fila_ocupada_por_transicion_oeste(0) ||
            mapa.fila_ocupada_por_transicion_oeste(1)) {
            mapa.borrar_en_capa(TipoCapa::FRENTE, 0, 0);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, 0, 0);
            mapa.borrar_en_capa(TipoCapa::FRENTE, 0, 1);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, 0, 1);
        } else {
            mapa.pintar_en_capa(
                TipoCapa::FRENTE,
                0,
                0,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_PUNTA_NOROESTE,
                propiedad_frente);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, 0, 0);
            mapa.pintar_en_capa(
                TipoCapa::ESTRUCTURAS,
                0,
                1,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_ESQUINA_NOROESTE,
                propiedad_bloqueo);
            mapa.borrar_en_capa(TipoCapa::FRENTE, 0, 1);
        }

        // Esquina Noreste
        int columna_noreste = cantidad_de_columnas - 1;
        if (mapa.columna_ocupada_por_transicion_norte(columna_noreste) ||
            mapa.fila_ocupada_por_transicion_este(0) || mapa.fila_ocupada_por_transicion_este(1)) {
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_noreste, 0);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_noreste, 0);
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_noreste, 1);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_noreste, 1);
        } else {
            mapa.pintar_en_capa(
                TipoCapa::FRENTE,
                columna_noreste,
                0,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_PUNTA_NORESTE,
                propiedad_frente);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_noreste, 0);
            mapa.pintar_en_capa(
                TipoCapa::ESTRUCTURAS,
                columna_noreste,
                1,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_ESQUINA_NORESTE,
                propiedad_bloqueo);
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_noreste, 1);
        }

        // Vallas Horizontales Norte
        int columna_norte = 1;
        while (columna_norte < cantidad_de_columnas - 1) {
            if (mapa.columna_ocupada_por_transicion_norte(columna_norte)) {
                mapa.borrar_en_capa(TipoCapa::FRENTE, columna_norte, 0);
                mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_norte, 0);
                mapa.borrar_en_capa(TipoCapa::FRENTE, columna_norte, 1);
                mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_norte, 1);
            } else {
                mapa.pintar_en_capa(
                    TipoCapa::FRENTE,
                    columna_norte,
                    0,
                    CatalogoDeEstampas::TILE_VALLA_PUEBLO_PUNTAS_NORTE,
                    propiedad_frente);
                mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_norte, 0);
                mapa.pintar_en_capa(
                    TipoCapa::ESTRUCTURAS,
                    columna_norte,
                    1,
                    CatalogoDeEstampas::TILE_VALLA_PUEBLO_RIEL_NORTE,
                    propiedad_bloqueo);
                mapa.borrar_en_capa(TipoCapa::FRENTE, columna_norte, 1);
            }
            columna_norte++;
        }
    }

    // 2. Borde Sur: Fila N-2 (Puntas en Frente), Fila N-1 (Riel y postes en Estructuras)
    if (cantidad_de_filas >= 4) {
        int fila_frente_sur = cantidad_de_filas - 2;
        int fila_base_sur = cantidad_de_filas - 1;

        // Esquina Suroeste
        if (mapa.columna_ocupada_por_transicion_sur(0) ||
            mapa.fila_ocupada_por_transicion_oeste(fila_frente_sur) ||
            mapa.fila_ocupada_por_transicion_oeste(fila_base_sur)) {
            mapa.borrar_en_capa(TipoCapa::FRENTE, 0, fila_frente_sur);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, 0, fila_frente_sur);
            mapa.borrar_en_capa(TipoCapa::FRENTE, 0, fila_base_sur);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, 0, fila_base_sur);
        } else {
            mapa.pintar_en_capa(
                TipoCapa::FRENTE,
                0,
                fila_frente_sur,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_PUNTA_SUDOESTE,
                propiedad_frente);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, 0, fila_frente_sur);
            mapa.pintar_en_capa(
                TipoCapa::ESTRUCTURAS,
                0,
                fila_base_sur,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_ESQUINA_SUDOESTE,
                propiedad_bloqueo);
            mapa.borrar_en_capa(TipoCapa::FRENTE, 0, fila_base_sur);
        }

        // Esquina Sureste
        int columna_sureste = cantidad_de_columnas - 1;
        if (mapa.columna_ocupada_por_transicion_sur(columna_sureste) ||
            mapa.fila_ocupada_por_transicion_este(fila_frente_sur) ||
            mapa.fila_ocupada_por_transicion_este(fila_base_sur)) {
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_sureste, fila_frente_sur);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_sureste, fila_frente_sur);
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_sureste, fila_base_sur);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_sureste, fila_base_sur);
        } else {
            mapa.pintar_en_capa(
                TipoCapa::FRENTE,
                columna_sureste,
                fila_frente_sur,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_PUNTA_SUDESTE,
                propiedad_frente);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_sureste, fila_frente_sur);
            mapa.pintar_en_capa(
                TipoCapa::ESTRUCTURAS,
                columna_sureste,
                fila_base_sur,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_ESQUINA_SUDESTE,
                propiedad_bloqueo);
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_sureste, fila_base_sur);
        }

        // Vallas Horizontales Sur
        int columna_sur = 1;
        while (columna_sur < cantidad_de_columnas - 1) {
            if (mapa.columna_ocupada_por_transicion_sur(columna_sur)) {
                mapa.borrar_en_capa(TipoCapa::FRENTE, columna_sur, fila_frente_sur);
                mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_sur, fila_frente_sur);
                mapa.borrar_en_capa(TipoCapa::FRENTE, columna_sur, fila_base_sur);
                mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_sur, fila_base_sur);
            } else {
                mapa.pintar_en_capa(
                    TipoCapa::FRENTE,
                    columna_sur,
                    fila_frente_sur,
                    CatalogoDeEstampas::TILE_VALLA_PUEBLO_PUNTAS_SUR,
                    propiedad_frente);
                mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_sur, fila_frente_sur);
                mapa.pintar_en_capa(
                    TipoCapa::ESTRUCTURAS,
                    columna_sur,
                    fila_base_sur,
                    CatalogoDeEstampas::TILE_VALLA_PUEBLO_RIEL_SUR,
                    propiedad_bloqueo);
                mapa.borrar_en_capa(TipoCapa::FRENTE, columna_sur, fila_base_sur);
            }
            columna_sur++;
        }
    }

    // 3. Laterales (Oeste y Este): Filas 2 hasta cantidad_de_filas - 3
    int fila_lateral = 2;
    int fila_limite_lateral = cantidad_de_filas - 2;
    int columna_este = cantidad_de_columnas - 1;
    while (fila_lateral < fila_limite_lateral) {
        if (mapa.fila_ocupada_por_transicion_oeste(fila_lateral)) {
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, 0, fila_lateral);
            mapa.borrar_en_capa(TipoCapa::FRENTE, 0, fila_lateral);
        } else {
            mapa.pintar_en_capa(
                TipoCapa::ESTRUCTURAS,
                0,
                fila_lateral,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_POSTE_OESTE,
                propiedad_bloqueo);
            mapa.borrar_en_capa(TipoCapa::FRENTE, 0, fila_lateral);
        }

        if (mapa.fila_ocupada_por_transicion_este(fila_lateral)) {
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_este, fila_lateral);
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_este, fila_lateral);
        } else {
            mapa.pintar_en_capa(
                TipoCapa::ESTRUCTURAS,
                columna_este,
                fila_lateral,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_POSTE_ESTE,
                propiedad_bloqueo);
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_este, fila_lateral);
        }
        fila_lateral++;
    }
}

bool GeneradorDePerimetros::es_tile_perimetro_mercado(uint32_t identificador_tile) {
    switch (identificador_tile) {
        case 1:
        case 22:
        case 113:
        case 162:
        case 163:
        case 164:
        case 166:
        case 167:
        case 2177:
        case 2179:
        case 2186:
        case 2188:
        case 2241:
        case 2245:
        case 2273:
        case 2307:
        case 2337:
        case 2338:
        case 2339:
        case 2340:
        case 2342:
        case 2343:
        case 2344:
        case 4385:
            return true;
        default:
            return false;
    }
}

void GeneradorDePerimetros::reconstruir_perimetro_mercado(MapaEditable& mapa) {
    int cantidad_de_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_de_filas = mapa.obtener_cantidad_de_filas();
    if (cantidad_de_columnas < 4 || cantidad_de_filas < 6) {
        return;
    }

    int fila = 0;
    while (fila < cantidad_de_filas) {
        int columna = 0;
        while (columna < cantidad_de_columnas) {
            bool es_perimetro_norte = (fila < 4);
            bool es_lateral = (columna == 0 || columna == cantidad_de_columnas - 1);
            bool es_perimetro_sur = (fila == cantidad_de_filas - 1);

            if (!es_perimetro_norte && !es_lateral && !es_perimetro_sur) {
                uint32_t identificador_suelo =
                    mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila).obtener_id_tile();
                if (identificador_suelo == 0 || es_tile_perimetro_mercado(identificador_suelo)) {
                    mapa.pintar_en_capa(
                        TipoCapa::SUELO,
                        columna,
                        fila,
                        CatalogoDeTerrenos::obtener_tile_base(SectorActual::MERCADO),
                        PropiedadDeCasilla::DECORABLE);
                }

                uint32_t identificador_estructuras =
                    mapa.obtener_casilla_en_capa(TipoCapa::ESTRUCTURAS, columna, fila)
                        .obtener_id_tile();
                if (es_tile_perimetro_mercado(identificador_estructuras)) {
                    mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna, fila);
                }
                uint32_t identificador_frente =
                    mapa.obtener_casilla_en_capa(TipoCapa::FRENTE, columna, fila).obtener_id_tile();
                if (es_tile_perimetro_mercado(identificador_frente)) {
                    mapa.borrar_en_capa(TipoCapa::FRENTE, columna, fila);
                }
            } else if (
                fila >= 1 && fila <= 4 && columna >= 1 && columna < cantidad_de_columnas - 1) {
                uint32_t identificador_estructuras =
                    mapa.obtener_casilla_en_capa(TipoCapa::ESTRUCTURAS, columna, fila)
                        .obtener_id_tile();
                if (es_tile_perimetro_mercado(identificador_estructuras)) {
                    mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna, fila);
                }
                uint32_t identificador_frente =
                    mapa.obtener_casilla_en_capa(TipoCapa::FRENTE, columna, fila).obtener_id_tile();
                if (es_tile_perimetro_mercado(identificador_frente)) {
                    mapa.borrar_en_capa(TipoCapa::FRENTE, columna, fila);
                }
            }
            columna++;
        }
        fila++;
    }

    // 1. Pared norte:
    // Fila 0: Bloques superiores de piedra
    mapa.pintar_en_capa(TipoCapa::SUELO, 0, 0, 0, PropiedadDeCasilla::BLOQUEA);
    mapa.pintar_en_capa(TipoCapa::ESTRUCTURAS, 0, 0, 2186, PropiedadDeCasilla::BLOQUEA);
    mapa.borrar_en_capa(TipoCapa::FRENTE, 0, 0);
    mapa.pintar_en_capa(
        TipoCapa::SUELO,
        cantidad_de_columnas - 1,
        0,
        0,
        PropiedadDeCasilla::BLOQUEA);
    mapa.pintar_en_capa(
        TipoCapa::ESTRUCTURAS,
        cantidad_de_columnas - 1,
        0,
        2188,
        PropiedadDeCasilla::BLOQUEA);
    mapa.borrar_en_capa(TipoCapa::FRENTE, cantidad_de_columnas - 1, 0);
    int columna_norte = 1;
    while (columna_norte < cantidad_de_columnas - 1) {
        mapa.pintar_en_capa(TipoCapa::SUELO, columna_norte, 0, 0, PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            columna_norte,
            0,
            2179,
            PropiedadDeCasilla::BLOQUEA);
        mapa.borrar_en_capa(TipoCapa::FRENTE, columna_norte, 0);
        columna_norte++;
    }

    // Filas 1 y 2: Pared norte (piedra original)
    int fila_norte = 1;
    while (fila_norte <= 2) {
        mapa.pintar_en_capa(TipoCapa::SUELO, 0, fila_norte, 0, PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            0,
            fila_norte,
            2241,
            PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::SUELO,
            cantidad_de_columnas - 1,
            fila_norte,
            0,
            PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            cantidad_de_columnas - 1,
            fila_norte,
            2245,
            PropiedadDeCasilla::BLOQUEA);
        int columna_norte_suelo = 1;
        while (columna_norte_suelo < cantidad_de_columnas - 1) {
            mapa.pintar_en_capa(
                TipoCapa::SUELO,
                columna_norte_suelo,
                fila_norte,
                22,
                PropiedadDeCasilla::BLOQUEA);
            columna_norte_suelo++;
        }
        fila_norte++;
    }

    // Fila 3: Zocalo inferior de madera de la pared norte
    mapa.pintar_en_capa(TipoCapa::SUELO, 0, 3, 0, PropiedadDeCasilla::BLOQUEA);
    mapa.pintar_en_capa(TipoCapa::ESTRUCTURAS, 0, 3, 2241, PropiedadDeCasilla::BLOQUEA);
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
        2245,
        PropiedadDeCasilla::BLOQUEA);
    int columna_viga = 1;
    while (columna_viga < cantidad_de_columnas - 1) {
        mapa.pintar_en_capa(TipoCapa::SUELO, columna_viga, 3, 113, PropiedadDeCasilla::BLOQUEA);
        mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_viga, 3);
        columna_viga++;
    }

    // 2. Paredes laterales (oeste y este) desde fila 4 hasta fila zócalo - 1
    int fila_lateral = 4;
    while (fila_lateral < cantidad_de_filas - 2) {
        mapa.pintar_en_capa(TipoCapa::SUELO, 0, fila_lateral, 0, PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            0,
            fila_lateral,
            2241,
            PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::SUELO,
            cantidad_de_columnas - 1,
            fila_lateral,
            0,
            PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            cantidad_de_columnas - 1,
            fila_lateral,
            2245,
            PropiedadDeCasilla::BLOQUEA);
        fila_lateral++;
    }

    // 3. Pared Sur y Puerta Centrada
    int columna_puerta = cantidad_de_columnas / 2;
    int fila_zocalo = cantidad_de_filas - 2;
    int fila_inferior = cantidad_de_filas - 1;

    int columna_sur = 0;
    while (columna_sur < cantidad_de_columnas) {
        if (columna_sur == columna_puerta) {
            mapa.pintar_en_capa(
                TipoCapa::SUELO,
                columna_sur,
                fila_zocalo,
                CatalogoDeTerrenos::obtener_tile_base(SectorActual::MERCADO),
                PropiedadDeCasilla::DECORABLE);
            mapa.pintar_en_capa(
                TipoCapa::SUELO,
                columna_sur,
                fila_inferior,
                CatalogoDeTerrenos::obtener_tile_base(SectorActual::MERCADO),
                PropiedadDeCasilla::DECORABLE);
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_sur, fila_zocalo);
            mapa.pintar_en_capa(
                TipoCapa::ESTRUCTURAS,
                columna_sur,
                fila_inferior,
                2342,
                PropiedadDeCasilla::NINGUNA);
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_sur, fila_zocalo);
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_sur, fila_inferior);
        } else {
            uint32_t tile_zocalo = 2342;
            uint32_t tile_base = 2177;
            uint32_t tile_frente = 166;

            if (columna_sur == 0) {
                tile_zocalo = 2337;
                tile_frente = 0;
            } else if (columna_sur == columna_puerta - 1) {
                tile_zocalo = 2339;
                tile_base = 2273;
                tile_frente = 163;
            } else if (columna_sur == columna_puerta + 1) {
                tile_zocalo = 2340;
                tile_base = 2307;
                tile_frente = 164;
            } else if (columna_sur == cantidad_de_columnas - 1) {
                tile_zocalo = 2344;
                tile_frente = 0;
            } else if (columna_sur == 1) {
                tile_frente = 162;
            } else if (columna_sur == cantidad_de_columnas - 2) {
                tile_frente = 167;
            }

            if (columna_sur == 0 || columna_sur == cantidad_de_columnas - 1) {
                mapa.pintar_en_capa(
                    TipoCapa::SUELO,
                    columna_sur,
                    fila_zocalo,
                    0,
                    PropiedadDeCasilla::BLOQUEA);
                mapa.pintar_en_capa(
                    TipoCapa::ESTRUCTURAS,
                    columna_sur,
                    fila_zocalo,
                    tile_zocalo,
                    PropiedadDeCasilla::BLOQUEA);
            } else {
                uint32_t tile_suelo_zocalo =
                    mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna_sur, fila_zocalo)
                        .obtener_id_tile();
                if (tile_suelo_zocalo == 0 || es_tile_perimetro_mercado(tile_suelo_zocalo)) {
                    mapa.pintar_en_capa(
                        TipoCapa::SUELO,
                        columna_sur,
                        fila_zocalo,
                        CatalogoDeTerrenos::obtener_tile_base(SectorActual::MERCADO),
                        PropiedadDeCasilla::DECORABLE);
                }
                uint32_t tile_estructuras_zocalo =
                    mapa.obtener_casilla_en_capa(TipoCapa::ESTRUCTURAS, columna_sur, fila_zocalo)
                        .obtener_id_tile();
                if (es_tile_perimetro_mercado(tile_estructuras_zocalo)) {
                    mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_sur, fila_zocalo);
                }
            }
            mapa.pintar_en_capa(
                TipoCapa::SUELO,
                columna_sur,
                fila_inferior,
                0,
                PropiedadDeCasilla::BLOQUEA);
            mapa.pintar_en_capa(
                TipoCapa::ESTRUCTURAS,
                columna_sur,
                fila_inferior,
                tile_base,
                PropiedadDeCasilla::BLOQUEA);
            if (tile_frente > 0) {
                mapa.pintar_en_capa(TipoCapa::FRENTE, columna_sur, fila_zocalo, tile_frente, 0);
            } else {
                mapa.borrar_en_capa(TipoCapa::FRENTE, columna_sur, fila_zocalo);
            }
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_sur, fila_inferior);
        }
        columna_sur++;
    }
}

bool GeneradorDePerimetros::es_tile_muro_caverna(uint32_t identificador_tile) {
    static constexpr std::array<uint32_t, 47> TILES_MURO_CAVERNA = {
        69,  72,  73,  74,  75,  76,  77,  78,  85,  88,  89,  90,  91,  92,  93,  101,
        104, 105, 106, 107, 108, 109, 112, 117, 120, 121, 122, 123, 124, 125, 128, 133,
        144, 149, 160, 165, 176, 181, 192, 197, 207, 214, 215, 216, 222, 233, 237};
    return std::binary_search(
        TILES_MURO_CAVERNA.begin(),
        TILES_MURO_CAVERNA.end(),
        identificador_tile);
}

uint32_t GeneradorDePerimetros::tile_acantilado_norte_caverna(
    int distancia_desde_piso, int columna) {
    static constexpr uint32_t ACANTILADO_NORTE[4][4] = {
        {74, 75, 76, 77},
        {90, 91, 92, 93},
        {106, 107, 108, 109},
        {122, 123, 124, 125}};
    int indice_fila = 4 - distancia_desde_piso;
    if (indice_fila < 0) {
        indice_fila = 0;
    } else if (indice_fila > 3) {
        indice_fila = 3;
    }
    int indice_columna = ((columna % 4) + 4) % 4;
    return ACANTILADO_NORTE[indice_fila][indice_columna];
}

bool GeneradorDePerimetros::es_piso_en_mascara(
    const std::vector<std::vector<bool>>& mascara_piso, int columna, int fila) {
    if (fila < 0 || static_cast<size_t>(fila) >= mascara_piso.size()) {
        return false;
    }
    if (columna < 0 ||
        static_cast<size_t>(columna) >= mascara_piso[static_cast<size_t>(fila)].size()) {
        return false;
    }
    return mascara_piso[static_cast<size_t>(fila)][static_cast<size_t>(columna)];
}

void GeneradorDePerimetros::generar_muros_caverna(MapaEditable& mapa) {
    static constexpr uint32_t TILE_PISO_RELLENO_BORDE = 139;
    static constexpr uint32_t TAPA_IZQUIERDA_ACANTILADO[4] = {69, 85, 101, 117};
    static constexpr uint32_t TAPA_DERECHA_ACANTILADO[4] = {112, 128, 144, 160};
    static constexpr uint32_t MURO_OESTE[4] = {133, 149, 165, 181};
    static constexpr uint32_t MURO_OESTE_INTERIOR[4] = {72, 88, 104, 120};
    static constexpr uint32_t MURO_ESTE[6] = {112, 128, 144, 160, 176, 192};
    static constexpr uint32_t MURO_ESTE_INTERIOR[4] = {73, 89, 105, 121};
    static constexpr uint32_t TILE_ESQUINA_OESTE_INFERIOR = 197;
    static constexpr uint32_t TILE_ESQUINA_ESTE_INFERIOR = 207;
    static constexpr uint32_t TILE_BORDE_SUR_IZQUIERDO = 214;
    static constexpr uint32_t TILE_BORDE_SUR_PAR = 215;
    static constexpr uint32_t TILE_BORDE_SUR_IMPAR = 216;
    static constexpr uint32_t TILE_BORDE_SUR_DERECHO = 222;
    static constexpr uint32_t TILE_ESQUINA_CONCAVA_OESTE = 233;
    static constexpr uint32_t TILE_ESQUINA_CONCAVA_ESTE = 237;

    int cantidad_de_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_de_filas = mapa.obtener_cantidad_de_filas();

    // 1. Limpiar muros generados previamente manteniendo piso, entidades y estampas
    int fila_limpiar = 0;
    while (fila_limpiar < cantidad_de_filas) {
        int columna_limpiar = 0;
        while (columna_limpiar < cantidad_de_columnas) {
            CasillaDelMapa casilla_suelo =
                mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna_limpiar, fila_limpiar);
            if (casilla_suelo.tiene_propiedad(PropiedadDeCasilla::BLOQUEA) ||
                es_tile_muro_caverna(casilla_suelo.obtener_id_tile())) {
                mapa.pintar_en_capa(
                    TipoCapa::SUELO,
                    columna_limpiar,
                    fila_limpiar,
                    0,
                    PropiedadDeCasilla::BLOQUEA);
            }
            uint32_t tile_estructuras =
                mapa.obtener_casilla_en_capa(TipoCapa::ESTRUCTURAS, columna_limpiar, fila_limpiar)
                    .obtener_id_tile();
            if (es_tile_muro_caverna(tile_estructuras)) {
                mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_limpiar, fila_limpiar);
            }
            uint32_t tile_frente =
                mapa.obtener_casilla_en_capa(TipoCapa::FRENTE, columna_limpiar, fila_limpiar)
                    .obtener_id_tile();
            if (es_tile_muro_caverna(tile_frente)) {
                mapa.borrar_en_capa(TipoCapa::FRENTE, columna_limpiar, fila_limpiar);
            }
            columna_limpiar++;
        }
        fila_limpiar++;
    }

    // 2. Calcular envolvente exacta del piso, entidades y estampas para ajustar márgenes
    bool hay_contenido = false;
    int columna_minima = cantidad_de_columnas;
    int columna_maxima = -1;
    int fila_minima = cantidad_de_filas;
    int fila_maxima = -1;

    int fila_limite = 0;
    while (fila_limite < cantidad_de_filas) {
        int columna_limite = 0;
        while (columna_limite < cantidad_de_columnas) {
            if (mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna_limite, fila_limite)
                    .obtener_id_tile() > 0) {
                hay_contenido = true;
                if (columna_limite < columna_minima) {
                    columna_minima = columna_limite;
                }
                if (columna_limite > columna_maxima) {
                    columna_maxima = columna_limite;
                }
                if (fila_limite < fila_minima) {
                    fila_minima = fila_limite;
                }
                if (fila_limite > fila_maxima) {
                    fila_maxima = fila_limite;
                }
            }
            columna_limite++;
        }
        fila_limite++;
    }

    const std::vector<EntidadDelMapa>& entidades = mapa.listar_todas_las_entidades();
    size_t indice_entidad = 0;
    while (indice_entidad < entidades.size()) {
        int columna_entidad = 0;
        int fila_entidad = 0;
        int ancho_entidad = 0;
        int alto_entidad = 0;
        entidades[indice_entidad].consultar_origen(columna_entidad, fila_entidad);
        entidades[indice_entidad].consultar_dimensiones(ancho_entidad, alto_entidad);
        hay_contenido = true;
        if (columna_entidad < columna_minima) {
            columna_minima = columna_entidad;
        }
        if (columna_entidad + ancho_entidad - 1 > columna_maxima) {
            columna_maxima = columna_entidad + ancho_entidad - 1;
        }
        if (fila_entidad < fila_minima) {
            fila_minima = fila_entidad;
        }
        if (fila_entidad + alto_entidad - 1 > fila_maxima) {
            fila_maxima = fila_entidad + alto_entidad - 1;
        }
        indice_entidad++;
    }

    const std::vector<EstampaUbicada>& estampas_ubicadas = mapa.listar_estampas_ubicadas();
    size_t indice_estampa = 0;
    while (indice_estampa < estampas_ubicadas.size()) {
        const EstampaUbicada& estampa = estampas_ubicadas[indice_estampa];
        hay_contenido = true;
        if (estampa.columna < columna_minima) {
            columna_minima = estampa.columna;
        }
        if (estampa.columna + estampa.ancho - 1 > columna_maxima) {
            columna_maxima = estampa.columna + estampa.ancho - 1;
        }
        if (estampa.fila < fila_minima) {
            fila_minima = estampa.fila;
        }
        if (estampa.fila + estampa.alto - 1 > fila_maxima) {
            fila_maxima = estampa.fila + estampa.alto - 1;
        }
        indice_estampa++;
    }

    if (!hay_contenido) {
        return;
    }

    int agregar_izquierda = MapaEditable::MARGEN_MURO_LATERAL_CAVERNA - columna_minima;
    int agregar_arriba = MapaEditable::MARGEN_MURO_NORTE_CAVERNA - fila_minima;
    int agregar_derecha =
        (columna_maxima + 1 + MapaEditable::MARGEN_MURO_LATERAL_CAVERNA) - cantidad_de_columnas;
    int agregar_abajo =
        (fila_maxima + 1 + MapaEditable::MARGEN_MURO_SUR_CAVERNA) - cantidad_de_filas;
    mapa.expandir(
        agregar_izquierda,
        agregar_arriba,
        agregar_derecha,
        agregar_abajo,
        0,
        PropiedadDeCasilla::BLOQUEA);

    int total_columnas = mapa.obtener_cantidad_de_columnas();
    int total_filas = mapa.obtener_cantidad_de_filas();
    std::vector<std::vector<bool>> es_piso(
        static_cast<size_t>(total_filas),
        std::vector<bool>(static_cast<size_t>(total_columnas), false));
    int fila_piso = 0;
    while (fila_piso < total_filas) {
        int columna_piso = 0;
        while (columna_piso < total_columnas) {
            if (mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna_piso, fila_piso)
                    .obtener_id_tile() > 0) {
                es_piso[static_cast<size_t>(fila_piso)][static_cast<size_t>(columna_piso)] = true;
            }
            columna_piso++;
        }
        fila_piso++;
    }

    // 3. Marcar bordes sur (inmediatamente debajo de una casilla de piso)
    std::vector<std::vector<bool>> es_borde_sur(
        static_cast<size_t>(total_filas),
        std::vector<bool>(static_cast<size_t>(total_columnas), false));
    int fila_sur = 0;
    while (fila_sur < total_filas) {
        int columna_sur = 0;
        while (columna_sur < total_columnas) {
            if (!es_piso_en_mascara(es_piso, columna_sur, fila_sur) &&
                es_piso_en_mascara(es_piso, columna_sur, fila_sur - 1)) {
                es_borde_sur[static_cast<size_t>(fila_sur)][static_cast<size_t>(columna_sur)] =
                    true;
            }
            columna_sur++;
        }
        fila_sur++;
    }

    // 4. Acantilados Norte (hasta 4 casillas sobre el piso)
    std::vector<std::vector<int>> fila_acantilado_norte(
        static_cast<size_t>(total_filas),
        std::vector<int>(static_cast<size_t>(total_columnas), 0));
    int fila_actual = 0;
    while (fila_actual < total_filas) {
        int columna_actual = 0;
        while (columna_actual < total_columnas) {
            if (es_piso_en_mascara(es_piso, columna_actual, fila_actual) &&
                !es_piso_en_mascara(es_piso, columna_actual, fila_actual - 1)) {
                int distancia = 1;
                bool continuar_subiendo = true;
                while (distancia <= 4 && continuar_subiendo) {
                    int fila_destino = fila_actual - distancia;
                    if (!mapa.esta_dentro(columna_actual, fila_destino) ||
                        es_piso_en_mascara(es_piso, columna_actual, fila_destino) ||
                        es_borde_sur[static_cast<size_t>(fila_destino)]
                                    [static_cast<size_t>(columna_actual)]) {
                        continuar_subiendo = false;
                    } else {
                        int indice_fila_acantilado = 4 - distancia;
                        fila_acantilado_norte[static_cast<size_t>(fila_destino)]
                                             [static_cast<size_t>(columna_actual)] =
                                                 indice_fila_acantilado + 1;
                        mapa.pintar_en_capa(
                            TipoCapa::ESTRUCTURAS,
                            columna_actual,
                            fila_destino,
                            tile_acantilado_norte_caverna(distancia, columna_actual),
                            PropiedadDeCasilla::BLOQUEA);
                        if (distancia == 1) {
                            mapa.pintar_en_capa(
                                TipoCapa::SUELO,
                                columna_actual,
                                fila_destino,
                                TILE_PISO_RELLENO_BORDE,
                                PropiedadDeCasilla::BLOQUEA);
                        }
                        distancia++;
                    }
                }
            }
            columna_actual++;
        }
        fila_actual++;
    }

    // 5. Remates laterales de los acantilados Norte
    fila_actual = 0;
    while (fila_actual < total_filas) {
        int columna_actual = 0;
        while (columna_actual < total_columnas) {
            int nivel_acantilado = fila_acantilado_norte[static_cast<size_t>(fila_actual)]
                                                        [static_cast<size_t>(columna_actual)];
            if (nivel_acantilado > 0) {
                int indice_acantilado = nivel_acantilado - 1;
                if (mapa.esta_dentro(columna_actual - 1, fila_actual) &&
                    !es_piso_en_mascara(es_piso, columna_actual - 1, fila_actual) &&
                    fila_acantilado_norte[static_cast<size_t>(fila_actual)]
                                         [static_cast<size_t>(columna_actual - 1)] == 0 &&
                    !es_borde_sur[static_cast<size_t>(fila_actual)]
                                 [static_cast<size_t>(columna_actual - 1)] &&
                    mapa.obtener_casilla_en_capa(
                            TipoCapa::ESTRUCTURAS,
                            columna_actual - 1,
                            fila_actual)
                            .obtener_id_tile() == 0) {
                    mapa.pintar_en_capa(
                        TipoCapa::ESTRUCTURAS,
                        columna_actual - 1,
                        fila_actual,
                        TAPA_IZQUIERDA_ACANTILADO[indice_acantilado],
                        PropiedadDeCasilla::BLOQUEA);
                    if (indice_acantilado == 3) {
                        mapa.pintar_en_capa(
                            TipoCapa::SUELO,
                            columna_actual - 1,
                            fila_actual,
                            TILE_PISO_RELLENO_BORDE,
                            PropiedadDeCasilla::BLOQUEA);
                    }
                }
                if (mapa.esta_dentro(columna_actual + 1, fila_actual) &&
                    !es_piso_en_mascara(es_piso, columna_actual + 1, fila_actual) &&
                    fila_acantilado_norte[static_cast<size_t>(fila_actual)]
                                         [static_cast<size_t>(columna_actual + 1)] == 0 &&
                    !es_borde_sur[static_cast<size_t>(fila_actual)]
                                 [static_cast<size_t>(columna_actual + 1)] &&
                    mapa.obtener_casilla_en_capa(
                            TipoCapa::ESTRUCTURAS,
                            columna_actual + 1,
                            fila_actual)
                            .obtener_id_tile() == 0) {
                    mapa.pintar_en_capa(
                        TipoCapa::ESTRUCTURAS,
                        columna_actual + 1,
                        fila_actual,
                        TAPA_DERECHA_ACANTILADO[indice_acantilado],
                        PropiedadDeCasilla::BLOQUEA);
                    if (indice_acantilado == 3) {
                        mapa.pintar_en_capa(
                            TipoCapa::SUELO,
                            columna_actual + 1,
                            fila_actual,
                            TILE_PISO_RELLENO_BORDE,
                            PropiedadDeCasilla::BLOQUEA);
                    }
                }
            }
            columna_actual++;
        }
        fila_actual++;
    }

    // 6. Muros Oeste (piso a la derecha) y Muros Este (piso a la izquierda)
    fila_actual = 0;
    while (fila_actual < total_filas) {
        int columna_actual = 0;
        while (columna_actual < total_columnas) {
            if (!es_piso_en_mascara(es_piso, columna_actual, fila_actual) &&
                !es_borde_sur[static_cast<size_t>(fila_actual)]
                             [static_cast<size_t>(columna_actual)]) {
                int nivel_acantilado = fila_acantilado_norte[static_cast<size_t>(fila_actual)]
                                                            [static_cast<size_t>(columna_actual)];
                if (es_piso_en_mascara(es_piso, columna_actual + 1, fila_actual)) {
                    if (nivel_acantilado > 0) {
                        mapa.pintar_en_capa(
                            TipoCapa::ESTRUCTURAS,
                            columna_actual,
                            fila_actual,
                            MURO_OESTE_INTERIOR[nivel_acantilado - 1],
                            PropiedadDeCasilla::BLOQUEA);
                        mapa.pintar_en_capa(
                            TipoCapa::SUELO,
                            columna_actual,
                            fila_actual,
                            TILE_PISO_RELLENO_BORDE,
                            PropiedadDeCasilla::BLOQUEA);
                    } else if (
                        !es_piso_en_mascara(es_piso, columna_actual + 1, fila_actual + 1) &&
                        !es_piso_en_mascara(es_piso, columna_actual, fila_actual + 1)) {
                        mapa.pintar_en_capa(
                            TipoCapa::ESTRUCTURAS,
                            columna_actual,
                            fila_actual,
                            TILE_ESQUINA_OESTE_INFERIOR,
                            PropiedadDeCasilla::BLOQUEA);
                    } else {
                        mapa.pintar_en_capa(
                            TipoCapa::ESTRUCTURAS,
                            columna_actual,
                            fila_actual,
                            MURO_OESTE[fila_actual % 4],
                            PropiedadDeCasilla::BLOQUEA);
                        mapa.pintar_en_capa(
                            TipoCapa::SUELO,
                            columna_actual,
                            fila_actual,
                            TILE_PISO_RELLENO_BORDE,
                            PropiedadDeCasilla::BLOQUEA);
                    }
                } else if (es_piso_en_mascara(es_piso, columna_actual - 1, fila_actual)) {
                    if (nivel_acantilado > 0) {
                        mapa.pintar_en_capa(
                            TipoCapa::ESTRUCTURAS,
                            columna_actual,
                            fila_actual,
                            MURO_ESTE_INTERIOR[nivel_acantilado - 1],
                            PropiedadDeCasilla::BLOQUEA);
                        mapa.pintar_en_capa(
                            TipoCapa::SUELO,
                            columna_actual,
                            fila_actual,
                            TILE_PISO_RELLENO_BORDE,
                            PropiedadDeCasilla::BLOQUEA);
                    } else if (
                        !es_piso_en_mascara(es_piso, columna_actual - 1, fila_actual + 1) &&
                        !es_piso_en_mascara(es_piso, columna_actual, fila_actual + 1)) {
                        mapa.pintar_en_capa(
                            TipoCapa::ESTRUCTURAS,
                            columna_actual,
                            fila_actual,
                            TILE_ESQUINA_ESTE_INFERIOR,
                            PropiedadDeCasilla::BLOQUEA);
                    } else {
                        mapa.pintar_en_capa(
                            TipoCapa::ESTRUCTURAS,
                            columna_actual,
                            fila_actual,
                            MURO_ESTE[fila_actual % 6],
                            PropiedadDeCasilla::BLOQUEA);
                        mapa.pintar_en_capa(
                            TipoCapa::SUELO,
                            columna_actual,
                            fila_actual,
                            TILE_PISO_RELLENO_BORDE,
                            PropiedadDeCasilla::BLOQUEA);
                    }
                }
            }
            columna_actual++;
        }
        fila_actual++;
    }

    // 7. Bordes Sur y esquinas cóncavas (en Front / Estructuras sobre relleno de piso)
    fila_actual = 0;
    while (fila_actual < total_filas) {
        int columna_actual = 0;
        while (columna_actual < total_columnas) {
            if (es_borde_sur[static_cast<size_t>(fila_actual)]
                            [static_cast<size_t>(columna_actual)]) {
                mapa.pintar_en_capa(
                    TipoCapa::SUELO,
                    columna_actual,
                    fila_actual,
                    TILE_PISO_RELLENO_BORDE,
                    PropiedadDeCasilla::BLOQUEA);
                if (es_piso_en_mascara(es_piso, columna_actual + 1, fila_actual) &&
                    !es_piso_en_mascara(es_piso, columna_actual - 1, fila_actual)) {
                    mapa.pintar_en_capa(
                        TipoCapa::ESTRUCTURAS,
                        columna_actual,
                        fila_actual,
                        TILE_ESQUINA_CONCAVA_OESTE,
                        PropiedadDeCasilla::BLOQUEA);
                } else if (
                    es_piso_en_mascara(es_piso, columna_actual - 1, fila_actual) &&
                    !es_piso_en_mascara(es_piso, columna_actual + 1, fila_actual)) {
                    mapa.pintar_en_capa(
                        TipoCapa::ESTRUCTURAS,
                        columna_actual,
                        fila_actual,
                        TILE_ESQUINA_CONCAVA_ESTE,
                        PropiedadDeCasilla::BLOQUEA);
                } else {
                    bool hay_piso_arriba_izquierda =
                        es_piso_en_mascara(es_piso, columna_actual - 1, fila_actual - 1);
                    bool hay_piso_arriba_derecha =
                        es_piso_en_mascara(es_piso, columna_actual + 1, fila_actual - 1);
                    uint32_t tile_borde =
                        (columna_actual % 2 == 0) ? TILE_BORDE_SUR_PAR : TILE_BORDE_SUR_IMPAR;
                    if (!hay_piso_arriba_izquierda && hay_piso_arriba_derecha) {
                        tile_borde = TILE_BORDE_SUR_IZQUIERDO;
                    } else if (!hay_piso_arriba_derecha && hay_piso_arriba_izquierda) {
                        tile_borde = TILE_BORDE_SUR_DERECHO;
                    }
                    mapa.pintar_en_capa(
                        TipoCapa::FRENTE,
                        columna_actual,
                        fila_actual,
                        tile_borde,
                        PropiedadDeCasilla::NINGUNA);
                }
            }
            columna_actual++;
        }
        fila_actual++;
    }
}
