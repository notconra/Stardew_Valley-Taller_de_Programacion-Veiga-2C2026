#include "generador_perimetro_caverna.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <unordered_set>
#include <vector>

#include "editor/capa_del_mapa.h"
#include "editor/casilla_del_mapa.h"
#include "editor/catalogo_de_estampas.h"
#include "editor/entidad_del_mapa.h"
#include "editor/mapa_editable.h"
#include "propiedad_de_casilla.h"

bool GeneradorPerimetroCaverna::es_tile_muro(uint32_t id_tile) {
    static const std::unordered_set<uint32_t> TILES_MURO = {
        69,  72,  73,  74,  75,  76,  77,  78,  85,  88,  89,  90,  91,  92,  93,  101,
        104, 105, 106, 107, 108, 109, 112, 117, 120, 121, 122, 123, 124, 125, 128, 133,
        144, 149, 160, 165, 176, 181, 192, 197, 207, 214, 215, 216, 222, 233, 237};
    return TILES_MURO.contains(id_tile);
}

uint32_t GeneradorPerimetroCaverna::tile_muro_norte(int distancia_desde_piso, int columna) {
    static constexpr std::array<std::array<uint32_t, 4>, 4> MURO_NORTE = {{
        {74, 75, 76, 77},
        {90, 91, 92, 93},
        {106, 107, 108, 109},
        {122, 123, 124, 125},
    }};
    int indice_fila = std::clamp(4 - distancia_desde_piso, 0, 3);
    int indice_columna = ((columna % 4) + 4) % 4;
    return MURO_NORTE[indice_fila][indice_columna];
}

bool GeneradorPerimetroCaverna::hay_piso_en(const GrillaPiso& grilla_piso, int columna, int fila) {
    if (fila < 0 || static_cast<size_t>(fila) >= grilla_piso.size()) {
        return false;
    }
    if (columna < 0 ||
        static_cast<size_t>(columna) >= grilla_piso[static_cast<size_t>(fila)].size()) {
        return false;
    }
    return grilla_piso[static_cast<size_t>(fila)][static_cast<size_t>(columna)];
}

void GeneradorPerimetroCaverna::limpiar_muros_previos(MapaEditable& mapa) {
    int cantidad_de_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_de_filas = mapa.obtener_cantidad_de_filas();
    for (int fila = 0; fila < cantidad_de_filas; ++fila) {
        for (int columna = 0; columna < cantidad_de_columnas; ++columna) {
            CasillaDelMapa casilla_suelo =
                mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila);
            if (casilla_suelo.tiene_propiedad(PropiedadDeCasilla::BLOQUEA) ||
                es_tile_muro(casilla_suelo.obtener_id_tile())) {
                mapa.pintar_en_capa(TipoCapa::SUELO, columna, fila, 0, PropiedadDeCasilla::BLOQUEA);
            }
            uint32_t tile_estructuras =
                mapa.obtener_casilla_en_capa(TipoCapa::ESTRUCTURAS, columna, fila)
                    .obtener_id_tile();
            if (es_tile_muro(tile_estructuras)) {
                mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna, fila);
            }
            uint32_t tile_frente =
                mapa.obtener_casilla_en_capa(TipoCapa::FRENTE, columna, fila).obtener_id_tile();
            if (es_tile_muro(tile_frente)) {
                mapa.borrar_en_capa(TipoCapa::FRENTE, columna, fila);
            }
        }
    }
}

bool GeneradorPerimetroCaverna::ajustar_margenes_de_contenido(MapaEditable& mapa) {
    int cantidad_de_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_de_filas = mapa.obtener_cantidad_de_filas();
    bool hay_contenido = false;
    int columna_minima = cantidad_de_columnas;
    int columna_maxima = -1;
    int fila_minima = cantidad_de_filas;
    int fila_maxima = -1;

    auto registrar_caja = [&](int col_min, int fila_min, int col_max, int fila_max) {
        hay_contenido = true;
        columna_minima = std::min(columna_minima, col_min);
        columna_maxima = std::max(columna_maxima, col_max);
        fila_minima = std::min(fila_minima, fila_min);
        fila_maxima = std::max(fila_maxima, fila_max);
    };

    for (int fila = 0; fila < cantidad_de_filas; ++fila) {
        for (int columna = 0; columna < cantidad_de_columnas; ++columna) {
            if (mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila).obtener_id_tile() >
                0) {
                registrar_caja(columna, fila, columna, fila);
            }
        }
    }

    for (const EntidadDelMapa& entidad : mapa.listar_todas_las_entidades()) {
        int col = 0;
        int fil = 0;
        int ancho = 0;
        int alto = 0;
        entidad.consultar_origen(col, fil);
        entidad.consultar_dimensiones(ancho, alto);
        registrar_caja(col, fil, col + ancho - 1, fil + alto - 1);
    }

    for (const EstampaUbicada& estampa : mapa.listar_estampas_ubicadas()) {
        registrar_caja(
            estampa.columna,
            estampa.fila,
            estampa.columna + estampa.ancho - 1,
            estampa.fila + estampa.alto - 1);
    }

    if (!hay_contenido) {
        return false;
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
    return true;
}

GeneradorPerimetroCaverna::GrillaPiso GeneradorPerimetroCaverna::construir_grilla_piso(
    const MapaEditable& mapa) {
    int total_columnas = mapa.obtener_cantidad_de_columnas();
    int total_filas = mapa.obtener_cantidad_de_filas();
    GrillaPiso grilla_piso(
        static_cast<size_t>(total_filas),
        std::vector<bool>(static_cast<size_t>(total_columnas), false));
    for (int fila = 0; fila < total_filas; ++fila) {
        for (int columna = 0; columna < total_columnas; ++columna) {
            if (mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila).obtener_id_tile() >
                0) {
                grilla_piso[static_cast<size_t>(fila)][static_cast<size_t>(columna)] = true;
            }
        }
    }
    return grilla_piso;
}

GeneradorPerimetroCaverna::GrillaPiso GeneradorPerimetroCaverna::construir_grilla_muro_sur(
    const GrillaPiso& grilla_piso, int total_columnas, int total_filas) {
    GrillaPiso es_muro_sur(
        static_cast<size_t>(total_filas),
        std::vector<bool>(static_cast<size_t>(total_columnas), false));
    for (int fila = 0; fila < total_filas; ++fila) {
        for (int columna = 0; columna < total_columnas; ++columna) {
            if (!hay_piso_en(grilla_piso, columna, fila) &&
                hay_piso_en(grilla_piso, columna, fila - 1)) {
                es_muro_sur[static_cast<size_t>(fila)][static_cast<size_t>(columna)] = true;
            }
        }
    }
    return es_muro_sur;
}

GeneradorPerimetroCaverna::GrillaAlturaMuroNorte GeneradorPerimetroCaverna::generar_muro_norte(
    MapaEditable& mapa, const GrillaPiso& grilla_piso, const GrillaPiso& es_muro_sur) {
    int total_columnas = mapa.obtener_cantidad_de_columnas();
    int total_filas = mapa.obtener_cantidad_de_filas();
    GrillaAlturaMuroNorte altura_muro_norte(
        static_cast<size_t>(total_filas),
        std::vector<int>(static_cast<size_t>(total_columnas), 0));

    for (int fila = 0; fila < total_filas; ++fila) {
        for (int columna = 0; columna < total_columnas; ++columna) {
            if (!hay_piso_en(grilla_piso, columna, fila) ||
                hay_piso_en(grilla_piso, columna, fila - 1)) {
                continue;
            }
            for (int distancia = 1; distancia <= 4; ++distancia) {
                int fila_destino = fila - distancia;
                if (!mapa.esta_dentro(columna, fila_destino) ||
                    hay_piso_en(grilla_piso, columna, fila_destino) ||
                    es_muro_sur[static_cast<size_t>(fila_destino)][static_cast<size_t>(columna)]) {
                    break;
                }
                int indice_fila_muro = 4 - distancia;
                altura_muro_norte[static_cast<size_t>(fila_destino)][static_cast<size_t>(columna)] =
                    indice_fila_muro + 1;
                mapa.pintar_en_capa(
                    TipoCapa::ESTRUCTURAS,
                    columna,
                    fila_destino,
                    tile_muro_norte(distancia, columna),
                    PropiedadDeCasilla::BLOQUEA);
                if (distancia == 1) {
                    mapa.pintar_en_capa(
                        TipoCapa::SUELO,
                        columna,
                        fila_destino,
                        TILE_PISO_RELLENO_BORDE,
                        PropiedadDeCasilla::BLOQUEA);
                }
            }
        }
    }
    return altura_muro_norte;
}

void GeneradorPerimetroCaverna::pintar_esquina_muro_norte_en_lado(
    MapaEditable& mapa, const GrillaPiso& grilla_piso, const GrillaPiso& es_muro_sur,
    const GrillaAlturaMuroNorte& altura_muro_norte, int columna_vecina, int fila, int indice_altura,
    const std::array<uint32_t, 4>& tiles_esquina) {
    if (!mapa.esta_dentro(columna_vecina, fila) || hay_piso_en(grilla_piso, columna_vecina, fila) ||
        altura_muro_norte[static_cast<size_t>(fila)][static_cast<size_t>(columna_vecina)] != 0 ||
        es_muro_sur[static_cast<size_t>(fila)][static_cast<size_t>(columna_vecina)] ||
        mapa.obtener_casilla_en_capa(TipoCapa::ESTRUCTURAS, columna_vecina, fila)
                .obtener_id_tile() != 0) {
        return;
    }
    mapa.pintar_en_capa(
        TipoCapa::ESTRUCTURAS,
        columna_vecina,
        fila,
        tiles_esquina[indice_altura],
        PropiedadDeCasilla::BLOQUEA);
    if (indice_altura == 3) {
        mapa.pintar_en_capa(
            TipoCapa::SUELO,
            columna_vecina,
            fila,
            TILE_PISO_RELLENO_BORDE,
            PropiedadDeCasilla::BLOQUEA);
    }
}

void GeneradorPerimetroCaverna::generar_esquinas_muro_norte(
    MapaEditable& mapa, const GrillaPiso& grilla_piso, const GrillaPiso& es_muro_sur,
    const GrillaAlturaMuroNorte& altura_muro_norte) {
    static constexpr std::array<uint32_t, 4> ESQUINA_IZQUIERDA_MURO_NORTE = {69, 85, 101, 117};
    static constexpr std::array<uint32_t, 4> ESQUINA_DERECHA_MURO_NORTE = {112, 128, 144, 160};

    int total_columnas = mapa.obtener_cantidad_de_columnas();
    int total_filas = mapa.obtener_cantidad_de_filas();
    for (int fila = 0; fila < total_filas; ++fila) {
        for (int columna = 0; columna < total_columnas; ++columna) {
            int nivel = altura_muro_norte[static_cast<size_t>(fila)][static_cast<size_t>(columna)];
            if (nivel <= 0) {
                continue;
            }
            int indice_altura = nivel - 1;
            pintar_esquina_muro_norte_en_lado(
                mapa,
                grilla_piso,
                es_muro_sur,
                altura_muro_norte,
                columna - 1,
                fila,
                indice_altura,
                ESQUINA_IZQUIERDA_MURO_NORTE);
            pintar_esquina_muro_norte_en_lado(
                mapa,
                grilla_piso,
                es_muro_sur,
                altura_muro_norte,
                columna + 1,
                fila,
                indice_altura,
                ESQUINA_DERECHA_MURO_NORTE);
        }
    }
}

void GeneradorPerimetroCaverna::pintar_casilla_muro_lateral(
    MapaEditable& mapa, const GrillaPiso& grilla_piso, int columna, int fila, int delta_hacia_piso,
    int nivel_muro_norte, uint32_t tile_interior, uint32_t tile_esquina, uint32_t tile_exterior) {
    if (nivel_muro_norte > 0) {
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            columna,
            fila,
            tile_interior,
            PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::SUELO,
            columna,
            fila,
            TILE_PISO_RELLENO_BORDE,
            PropiedadDeCasilla::BLOQUEA);
    } else if (
        !hay_piso_en(grilla_piso, columna + delta_hacia_piso, fila + 1) &&
        !hay_piso_en(grilla_piso, columna, fila + 1)) {
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            columna,
            fila,
            tile_esquina,
            PropiedadDeCasilla::BLOQUEA);
    } else {
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            columna,
            fila,
            tile_exterior,
            PropiedadDeCasilla::BLOQUEA);
        mapa.pintar_en_capa(
            TipoCapa::SUELO,
            columna,
            fila,
            TILE_PISO_RELLENO_BORDE,
            PropiedadDeCasilla::BLOQUEA);
    }
}

void GeneradorPerimetroCaverna::generar_muros_laterales(
    MapaEditable& mapa, const GrillaPiso& grilla_piso, const GrillaPiso& es_muro_sur,
    const GrillaAlturaMuroNorte& altura_muro_norte) {
    static constexpr std::array<uint32_t, 4> MURO_OESTE = {133, 149, 165, 181};
    static constexpr std::array<uint32_t, 4> MURO_OESTE_INTERIOR = {72, 88, 104, 120};
    static constexpr std::array<uint32_t, 6> MURO_ESTE = {112, 128, 144, 160, 176, 192};
    static constexpr std::array<uint32_t, 4> MURO_ESTE_INTERIOR = {73, 89, 105, 121};

    int total_columnas = mapa.obtener_cantidad_de_columnas();
    int total_filas = mapa.obtener_cantidad_de_filas();
    for (int fila = 0; fila < total_filas; ++fila) {
        for (int columna = 0; columna < total_columnas; ++columna) {
            if (hay_piso_en(grilla_piso, columna, fila) ||
                es_muro_sur[static_cast<size_t>(fila)][static_cast<size_t>(columna)]) {
                continue;
            }
            int nivel = altura_muro_norte[static_cast<size_t>(fila)][static_cast<size_t>(columna)];
            uint32_t tile_interior_oeste = (nivel > 0) ? MURO_OESTE_INTERIOR[nivel - 1] : 0;
            uint32_t tile_interior_este = (nivel > 0) ? MURO_ESTE_INTERIOR[nivel - 1] : 0;

            if (hay_piso_en(grilla_piso, columna + 1, fila)) {
                pintar_casilla_muro_lateral(
                    mapa,
                    grilla_piso,
                    columna,
                    fila,
                    1,
                    nivel,
                    tile_interior_oeste,
                    TILE_ESQUINA_OESTE_INFERIOR,
                    MURO_OESTE[fila % 4]);
            } else if (hay_piso_en(grilla_piso, columna - 1, fila)) {
                pintar_casilla_muro_lateral(
                    mapa,
                    grilla_piso,
                    columna,
                    fila,
                    -1,
                    nivel,
                    tile_interior_este,
                    TILE_ESQUINA_ESTE_INFERIOR,
                    MURO_ESTE[fila % 6]);
            }
        }
    }
}

void GeneradorPerimetroCaverna::generar_muro_sur(
    MapaEditable& mapa, const GrillaPiso& grilla_piso, const GrillaPiso& es_muro_sur) {
    int total_columnas = mapa.obtener_cantidad_de_columnas();
    int total_filas = mapa.obtener_cantidad_de_filas();
    for (int fila = 0; fila < total_filas; ++fila) {
        for (int columna = 0; columna < total_columnas; ++columna) {
            if (!es_muro_sur[static_cast<size_t>(fila)][static_cast<size_t>(columna)]) {
                continue;
            }
            mapa.pintar_en_capa(
                TipoCapa::SUELO,
                columna,
                fila,
                TILE_PISO_RELLENO_BORDE,
                PropiedadDeCasilla::BLOQUEA);
            if (hay_piso_en(grilla_piso, columna + 1, fila) &&
                !hay_piso_en(grilla_piso, columna - 1, fila)) {
                mapa.pintar_en_capa(
                    TipoCapa::ESTRUCTURAS,
                    columna,
                    fila,
                    TILE_ESQUINA_CONCAVA_OESTE,
                    PropiedadDeCasilla::BLOQUEA);
            } else if (
                hay_piso_en(grilla_piso, columna - 1, fila) &&
                !hay_piso_en(grilla_piso, columna + 1, fila)) {
                mapa.pintar_en_capa(
                    TipoCapa::ESTRUCTURAS,
                    columna,
                    fila,
                    TILE_ESQUINA_CONCAVA_ESTE,
                    PropiedadDeCasilla::BLOQUEA);
            } else {
                bool hay_piso_arriba_izquierda = hay_piso_en(grilla_piso, columna - 1, fila - 1);
                bool hay_piso_arriba_derecha = hay_piso_en(grilla_piso, columna + 1, fila - 1);
                uint32_t tile_muro = (columna % 2 == 0) ? TILE_BORDE_SUR_PAR : TILE_BORDE_SUR_IMPAR;
                if (!hay_piso_arriba_izquierda && hay_piso_arriba_derecha) {
                    tile_muro = TILE_BORDE_SUR_IZQUIERDO;
                } else if (!hay_piso_arriba_derecha && hay_piso_arriba_izquierda) {
                    tile_muro = TILE_BORDE_SUR_DERECHO;
                }
                mapa.pintar_en_capa(
                    TipoCapa::FRENTE,
                    columna,
                    fila,
                    tile_muro,
                    PropiedadDeCasilla::NINGUNA);
            }
        }
    }
}

void GeneradorPerimetroCaverna::generar(MapaEditable& mapa) const {
    limpiar_muros_previos(mapa);
    if (!ajustar_margenes_de_contenido(mapa)) {
        return;
    }

    int total_columnas = mapa.obtener_cantidad_de_columnas();
    int total_filas = mapa.obtener_cantidad_de_filas();
    GrillaPiso grilla_piso = construir_grilla_piso(mapa);
    GrillaPiso es_muro_sur = construir_grilla_muro_sur(grilla_piso, total_columnas, total_filas);
    GrillaAlturaMuroNorte altura_muro_norte = generar_muro_norte(mapa, grilla_piso, es_muro_sur);
    generar_esquinas_muro_norte(mapa, grilla_piso, es_muro_sur, altura_muro_norte);
    generar_muros_laterales(mapa, grilla_piso, es_muro_sur, altura_muro_norte);
    generar_muro_sur(mapa, grilla_piso, es_muro_sur);
}
