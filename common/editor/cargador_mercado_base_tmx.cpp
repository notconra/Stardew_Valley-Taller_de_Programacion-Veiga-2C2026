#include "cargador_mercado_base_tmx.h"

#include <cstddef>
#include <cstdint>
#include <vector>

#include "../lector_de_mapas_tmx/lector_de_mapas.h"
#include "capa_del_mapa.h"
#include "perimetros/generador_perimetro_mercado.h"
#include "propiedad_de_casilla.h"

void CargadorMercadoBaseTMX::cargar_suelo_desde_back2(
    const std::vector<uint32_t>& capa_back2, MapaEditable& mapa, uint8_t propiedades_base) {
    int cantidad_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_filas = mapa.obtener_cantidad_de_filas();
    int columna_puerta = cantidad_columnas / 2;
    int fila_zocalo = cantidad_filas - DESPLAZAMIENTO_FILA_ZOCALO;
    int fila_inferior = cantidad_filas - 1;

    size_t indice_casilla = 0;
    for (int fila = 0; fila < cantidad_filas; ++fila) {
        for (int columna = 0; columna < cantidad_columnas; ++columna) {
            if (indice_casilla < capa_back2.size()) {
                uint32_t id_tile_suelo = capa_back2[indice_casilla];
                uint8_t propiedad_suelo = propiedades_base;
                if (fila >= 1 && fila <= 2 && columna >= 1 && columna < cantidad_columnas - 1) {
                    id_tile_suelo = TILE_PIEDRA_PARED_NORTE;
                    propiedad_suelo = PropiedadDeCasilla::BLOQUEA;
                } else if (fila == 3 && columna >= 1 && columna < cantidad_columnas - 1) {
                    id_tile_suelo = TILE_MOLDURA_PARED_NORTE;
                    propiedad_suelo = PropiedadDeCasilla::BLOQUEA;
                }
                if (id_tile_suelo > 0) {
                    mapa.pintar_en_capa(
                        TipoCapa::SUELO,
                        columna,
                        fila,
                        id_tile_suelo,
                        propiedad_suelo);
                } else {
                    mapa.pintar_en_capa(
                        TipoCapa::SUELO,
                        columna,
                        fila,
                        0,
                        PropiedadDeCasilla::BLOQUEA);
                }
            }
            indice_casilla++;
        }
    }

    mapa.pintar_en_capa(
        TipoCapa::SUELO,
        columna_puerta,
        fila_zocalo,
        TILE_ALFOMBRA_AZUL,
        propiedades_base);
    mapa.pintar_en_capa(
        TipoCapa::SUELO,
        columna_puerta,
        fila_inferior,
        TILE_ALFOMBRA_AZUL,
        propiedades_base);
}

void CargadorMercadoBaseTMX::cargar_perimetro_estructuras(
    const LectorDeMapasTMX& lector, MapaEditable& mapa) {
    int cantidad_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_filas = mapa.obtener_cantidad_de_filas();
    int columna_puerta = cantidad_columnas / 2;
    int fila_zocalo = cantidad_filas - DESPLAZAMIENTO_FILA_ZOCALO;
    int fila_inferior = cantidad_filas - 1;

    std::vector<uint32_t> capa_buildings = lector.cargar_capa_con_flags(CAPA_ESTRUCTURAS_TMX);
    std::vector<uint32_t> capa_paredes = lector.cargar_capa_con_flags(CAPA_PAREDES_TMX);

    size_t indice_casilla = 0;
    for (int fila = 0; fila < cantidad_filas; ++fila) {
        for (int columna = 0; columna < cantidad_columnas; ++columna) {
            bool es_perimetro_bloqueante =
                (fila == 0 || fila == fila_inferior || columna == 0 ||
                 columna == cantidad_columnas - 1);
            if (es_perimetro_bloqueante) {
                if (indice_casilla < capa_buildings.size() && capa_buildings[indice_casilla] > 0) {
                    mapa.pintar_en_capa(
                        TipoCapa::ESTRUCTURAS,
                        columna,
                        fila,
                        capa_buildings[indice_casilla],
                        PropiedadDeCasilla::BLOQUEA);
                }
                if (indice_casilla < capa_paredes.size() && capa_paredes[indice_casilla] > 0) {
                    mapa.pintar_en_capa(
                        TipoCapa::ESTRUCTURAS,
                        columna,
                        fila,
                        capa_paredes[indice_casilla],
                        PropiedadDeCasilla::BLOQUEA);
                }
            }
            indice_casilla++;
        }
    }

    mapa.pintar_en_capa(
        TipoCapa::ESTRUCTURAS,
        columna_puerta,
        fila_zocalo,
        0,
        PropiedadDeCasilla::DECORABLE);
    mapa.pintar_en_capa(
        TipoCapa::ESTRUCTURAS,
        columna_puerta,
        fila_inferior,
        TILE_ZOCALO_UMBRAL,
        PropiedadDeCasilla::NINGUNA);
}

bool CargadorMercadoBaseTMX::contiene_tiles_no_vacios(const std::vector<uint32_t>& capa) {
    for (uint32_t gid_tmx : capa) {
        if (gid_tmx > 0) {
            return true;
        }
    }
    return false;
}

void CargadorMercadoBaseTMX::cargar_frente_y_mobiliario_base(
    const std::vector<uint32_t>& capa_frente, MapaEditable& mapa) {
    int cantidad_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_filas = mapa.obtener_cantidad_de_filas();
    int fila_zocalo = cantidad_filas - DESPLAZAMIENTO_FILA_ZOCALO;
    int fila_inferior = cantidad_filas - 1;
    size_t total_esperado =
        static_cast<size_t>(cantidad_columnas) * static_cast<size_t>(cantidad_filas);

    if (cantidad_filas >= DESPLAZAMIENTO_FILA_ZOCALO && capa_frente.size() == total_esperado) {
        for (int columna = 0; columna < cantidad_columnas; ++columna) {
            uint32_t id_frente_zocalo = capa_frente
                [static_cast<size_t>(fila_zocalo) * static_cast<size_t>(cantidad_columnas) +
                 static_cast<size_t>(columna)];
            if (id_frente_zocalo > 0) {
                mapa.pintar_en_capa(TipoCapa::FRENTE, columna, fila_zocalo, id_frente_zocalo, 0);
            }
            uint32_t id_frente_inferior = capa_frente
                [static_cast<size_t>(fila_inferior) * static_cast<size_t>(cantidad_columnas) +
                 static_cast<size_t>(columna)];
            if (id_frente_inferior > 0) {
                mapa.pintar_en_capa(
                    TipoCapa::FRENTE,
                    columna,
                    fila_inferior,
                    id_frente_inferior,
                    0);
            }
        }
    }

    for (const EstampaInicialMercado& estampa : ESTAMPAS_INICIALES) {
        mapa.estampar(
            CatalogoDeEstampas::obtener_estampa(estampa.tipo),
            estampa.columna,
            estampa.fila);
    }
}

void CargadorMercadoBaseTMX::cargar_frente_y_mobiliario_editado(
    const LectorDeMapasTMX& lector, const std::vector<uint32_t>& capa_frente, MapaEditable& mapa) {
    int cantidad_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_filas = mapa.obtener_cantidad_de_filas();
    int fila_zocalo = cantidad_filas - DESPLAZAMIENTO_FILA_ZOCALO;
    std::vector<uint32_t> capa_buildings2 = lector.cargar_capa_con_flags(CAPA_BUILDINGS2_TMX);

    size_t indice_casilla = 0;
    for (int fila = 0; fila < cantidad_filas; ++fila) {
        for (int columna = 0; columna < cantidad_columnas; ++columna) {
            bool es_interior =
                (fila >= 1 && fila < cantidad_filas - 1 && columna >= 1 &&
                 columna < cantidad_columnas - 1);
            if (es_interior && indice_casilla < capa_buildings2.size()) {
                uint32_t id_mueble = capa_buildings2[indice_casilla];
                bool es_muro_zocalo_heredado =
                    (fila == fila_zocalo &&
                     GeneradorPerimetroMercado::es_tile_perimetro(id_mueble));
                if (id_mueble > 0 && !es_muro_zocalo_heredado) {
                    mapa.pintar_en_capa(
                        TipoCapa::ESTRUCTURAS,
                        columna,
                        fila,
                        id_mueble,
                        PropiedadDeCasilla::BLOQUEA);
                }
            }
            if (indice_casilla < capa_frente.size() && capa_frente[indice_casilla] > 0) {
                mapa.pintar_en_capa(
                    TipoCapa::FRENTE,
                    columna,
                    fila,
                    capa_frente[indice_casilla],
                    0);
            }
            indice_casilla++;
        }
    }
}

void CargadorMercadoBaseTMX::cargar(
    const LectorDeMapasTMX& lector, const std::vector<uint32_t>& capa_back2, MapaEditable& mapa,
    uint8_t propiedades_base) {
    cargar_suelo_desde_back2(capa_back2, mapa, propiedades_base);
    cargar_perimetro_estructuras(lector, mapa);

    std::vector<uint32_t> capa_back3 = lector.cargar_capa_con_flags(CAPA_BACK3_TMX);
    std::vector<uint32_t> capa_frente = lector.cargar_capa_con_flags(CAPA_FRENTE_TMX);
    if (contiene_tiles_no_vacios(capa_back3)) {
        cargar_frente_y_mobiliario_base(capa_frente, mapa);
    } else {
        cargar_frente_y_mobiliario_editado(lector, capa_frente, mapa);
    }
}
