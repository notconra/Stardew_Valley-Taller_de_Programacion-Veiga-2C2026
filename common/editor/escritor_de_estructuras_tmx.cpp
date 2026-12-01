#include "escritor_de_estructuras_tmx.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <utility>
#include <vector>

#include "catalogo_de_estampas.h"
#include "entidad_del_mapa.h"
#include "perimetros/generador_perimetro_caverna.h"

bool EscritorDeEstructurasTMX::esta_dentro(
    int columna, int fila, const CapasDeExportacionTMX& capas) {
    return columna >= 0 && columna < capas.total_columnas && fila >= 0 && fila < capas.total_filas;
}

void EscritorDeEstructurasTMX::escribir_celda_edificio(
    size_t indice_mapa, int fila_local, uint32_t gid_global, int fila_limite_techo, bool es_acceso,
    uint32_t colision_en_acceso, CapasDeExportacionTMX& capas) {
    if (fila_local < fila_limite_techo) {
        capas.tiles_frente[indice_mapa] = gid_global;
        capas.tiles_colisiones[indice_mapa] = 0;
    } else if (fila_local == fila_limite_techo) {
        capas.tiles_frente[indice_mapa] = gid_global;
        capas.tiles_colisiones[indice_mapa] = 1;
    } else if (es_acceso) {
        capas.tiles_suelo[indice_mapa] = gid_global;
        capas.tiles_colisiones[indice_mapa] = colision_en_acceso;
    } else {
        capas.tiles_estructuras[indice_mapa] = gid_global;
        capas.tiles_colisiones[indice_mapa] = 1;
    }
}

void EscritorDeEstructurasTMX::escribir_tiles_de_cabania(
    int origen_columna, int origen_fila, CapasDeExportacionTMX& capas) {
    for (int fila_local = 0; fila_local < ALTO_CABANIA_CASILLAS; ++fila_local) {
        for (int columna_local = 0; columna_local < ANCHO_CABANIA_CASILLAS; ++columna_local) {
            int columna_mapa = origen_columna + columna_local;
            int fila_mapa = origen_fila + fila_local;
            if (!esta_dentro(columna_mapa, fila_mapa, capas)) {
                continue;
            }
            size_t indice_mapa =
                static_cast<size_t>(fila_mapa * capas.total_columnas + columna_mapa);
            uint32_t id_tile_local = static_cast<uint32_t>(
                fila_local * COLUMNAS_TILESET_HOUSES +
                (columna_local + COLUMNA_DESPLAZAMIENTO_SPRITE_CABANIA));
            uint32_t gid_global = FIRST_GID_HOUSES + id_tile_local;

            bool es_porche =
                (fila_local == FILA_PORCHE_CABANIA &&
                 columna_local >= COLUMNA_INICIO_PORCHE_CABANIA &&
                 columna_local <= COLUMNA_FIN_PORCHE_CABANIA);
            bool es_escalones =
                (fila_local == FILA_ESCALONES_CABANIA &&
                 columna_local >= COLUMNA_INICIO_ALFOMBRA_CABANIA &&
                 columna_local <= COLUMNA_FIN_ALFOMBRA_CABANIA);
            escribir_celda_edificio(
                indice_mapa,
                fila_local,
                gid_global,
                FILA_LIMITE_TECHO_CABANIA,
                es_porche || es_escalones,
                0,
                capas);
        }
    }
}

void EscritorDeEstructurasTMX::escribir_tiles_de_centro_comunitario(
    int origen_columna, int origen_fila, CapasDeExportacionTMX& capas) {
    for (int fila_local = 0; fila_local < ALTO_CENTRO_COMUNITARIO_CASILLAS; ++fila_local) {
        for (int columna_local = 0; columna_local < ANCHO_CENTRO_COMUNITARIO_CASILLAS;
             ++columna_local) {
            int columna_mapa = origen_columna + columna_local;
            int fila_mapa = origen_fila + fila_local;
            if (!esta_dentro(columna_mapa, fila_mapa, capas)) {
                continue;
            }
            size_t indice_mapa =
                static_cast<size_t>(fila_mapa * capas.total_columnas + columna_mapa);
            uint32_t id_tile_local = static_cast<uint32_t>(
                (FILA_ORIGEN_SPRITE_CENTRO_COMUNITARIO + fila_local) * COLUMNAS_TILESET_PUEBLO +
                columna_local);
            uint32_t gid_global = FIRST_GID_PUEBLO + id_tile_local;

            bool es_acceso =
                (fila_local == FILA_ACCESO_CENTRO_COMUNITARIO &&
                 columna_local >= COLUMNA_INICIO_ACCESO_CENTRO_COMUNITARIO &&
                 columna_local <= COLUMNA_FIN_ACCESO_CENTRO_COMUNITARIO);
            escribir_celda_edificio(
                indice_mapa,
                fila_local,
                gid_global,
                FILA_LIMITE_TECHO_CENTRO_COMUNITARIO,
                es_acceso,
                0,
                capas);
        }
    }
}

void EscritorDeEstructurasTMX::escribir_tiles_de_mercado(
    int origen_columna, int origen_fila, CapasDeExportacionTMX& capas) {
    for (int fila_local = 0; fila_local < ALTO_MERCADO_CASILLAS; ++fila_local) {
        for (int columna_local = 0; columna_local < ANCHO_MERCADO_CASILLAS; ++columna_local) {
            int columna_mapa = origen_columna + columna_local;
            int fila_mapa = origen_fila + fila_local;
            if (!esta_dentro(columna_mapa, fila_mapa, capas)) {
                continue;
            }
            size_t indice_mapa =
                static_cast<size_t>(fila_mapa * capas.total_columnas + columna_mapa);
            uint32_t id_tile_local = 0;
            if (fila_local == 0) {
                if (columna_local < ANCHO_TECHO_SPRITE_MERCADO) {
                    id_tile_local = static_cast<uint32_t>(
                        FILA_TECHO_SPRITE_MERCADO * COLUMNAS_TILESET_PUEBLO +
                        (COLUMNA_TECHO_SPRITE_MERCADO + columna_local));
                }
            } else {
                id_tile_local = static_cast<uint32_t>(
                    (FILA_CUERPO_SPRITE_MERCADO + (fila_local - 1)) * COLUMNAS_TILESET_PUEBLO +
                    (COLUMNA_CUERPO_SPRITE_MERCADO + columna_local));
            }
            if (id_tile_local == 0) {
                continue;
            }

            uint32_t gid_global = FIRST_GID_PUEBLO + id_tile_local;
            bool es_acceso =
                (fila_local == FILA_ACCESO_MERCADO &&
                 columna_local >= COLUMNA_INICIO_ACCESO_MERCADO &&
                 columna_local <= COLUMNA_FIN_ACCESO_MERCADO);
            escribir_celda_edificio(
                indice_mapa,
                fila_local,
                gid_global,
                FILA_LIMITE_TECHO_MERCADO,
                es_acceso,
                1,
                capas);
        }
    }
}

void EscritorDeEstructurasTMX::escribir_tiles_de_entrada_caverna(
    int origen_columna, int origen_fila, CapasDeExportacionTMX& capas) {
    for (int fila_local = 0; fila_local < ALTO_ENTRADA_CAVERNA; ++fila_local) {
        for (int columna_local = 0; columna_local < ANCHO_ENTRADA_CAVERNA; ++columna_local) {
            int columna_mapa = origen_columna + columna_local;
            int fila_mapa = origen_fila + fila_local;
            if (!esta_dentro(columna_mapa, fila_mapa, capas)) {
                continue;
            }
            size_t indice_mapa =
                static_cast<size_t>(fila_mapa * capas.total_columnas + columna_mapa);
            capas.tiles_suelo[indice_mapa] =
                CatalogoDeEstampas::obtener_tile_suelo_cueva(fila_local, columna_local);
            capas.tiles_estructuras[indice_mapa] =
                CatalogoDeEstampas::obtener_tile_estructuras_cueva(fila_local, columna_local);
            bool es_boca_transitable =
                (columna_local == COLUMNA_BOCA_CAVERNA && fila_local >= FILA_INICIO_BOCA_CAVERNA);
            capas.tiles_colisiones[indice_mapa] = es_boca_transitable ? 0 : 1;
        }
    }
}

void EscritorDeEstructurasTMX::escribir_tiles_de_escalera_caverna(
    int origen_columna, int origen_fila, CapasDeExportacionTMX& capas) {
    if (!esta_dentro(origen_columna, origen_fila, capas)) {
        return;
    }
    size_t indice_mapa = static_cast<size_t>(origen_fila * capas.total_columnas + origen_columna);
    capas.tiles_estructuras[indice_mapa] = TILE_ESCALERA_CAVERNA;
    capas.tiles_colisiones[indice_mapa] = 1;
}

void EscritorDeEstructurasTMX::escribir_tiles_de_salida_caverna(
    int origen_columna, int origen_fila, CapasDeExportacionTMX& capas) {
    if (!esta_dentro(origen_columna, origen_fila, capas)) {
        return;
    }
    size_t indice_base = static_cast<size_t>(origen_fila * capas.total_columnas + origen_columna);
    capas.tiles_estructuras[indice_base] = TILE_SALIDA_CAVERNA_BASE;
    capas.tiles_colisiones[indice_base] = 0;

    int altura_muro = 0;
    while (altura_muro < CANTIDAD_TRAMOS_SALIDA_CAVERNA) {
        int fila_objetivo = origen_fila - (altura_muro + 1);
        if (fila_objetivo < 0) {
            break;
        }
        size_t indice_objetivo =
            static_cast<size_t>(fila_objetivo * capas.total_columnas + origen_columna);
        if (capas.tiles_colisiones[indice_objetivo] != 1 ||
            !GeneradorPerimetroCaverna::es_tile_muro(capas.tiles_estructuras[indice_objetivo])) {
            break;
        }
        altura_muro++;
    }

    for (int paso = 1; paso <= altura_muro; ++paso) {
        int fila_objetivo = origen_fila - paso;
        size_t indice_objetivo =
            static_cast<size_t>(fila_objetivo * capas.total_columnas + origen_columna);
        if (paso == altura_muro) {
            capas.tiles_estructuras[indice_objetivo] = TILE_SALIDA_CAVERNA_TRAMO_3;
        } else if (paso % 2 == 1) {
            capas.tiles_estructuras[indice_objetivo] = TILE_SALIDA_CAVERNA_TRAMO_1;
        } else {
            capas.tiles_estructuras[indice_objetivo] = TILE_SALIDA_CAVERNA_TRAMO_2;
        }
    }
}

const std::map<
    std::pair<SectorActual, TipoEntidad>, std::function<void(int, int, CapasDeExportacionTMX&)>>&
EscritorDeEstructurasTMX::obtener_escritores_por_entidad() {
    static const std::map<
        std::pair<SectorActual, TipoEntidad>,
        std::function<void(int, int, CapasDeExportacionTMX&)>>
        ESCRITORES = {
            {{SectorActual::GRANJA, TipoEntidad::CABANIA},
             EscritorDeEstructurasTMX::escribir_tiles_de_cabania},
            {{SectorActual::GRANJA, TipoEntidad::ENTRADA_CAVERNA},
             EscritorDeEstructurasTMX::escribir_tiles_de_entrada_caverna},
            {{SectorActual::PUEBLO, TipoEntidad::CENTRO_COMUNITARIO},
             EscritorDeEstructurasTMX::escribir_tiles_de_centro_comunitario},
            {{SectorActual::PUEBLO, TipoEntidad::MERCADO},
             EscritorDeEstructurasTMX::escribir_tiles_de_mercado},
            {{SectorActual::CAVERNA, TipoEntidad::ESCALERA_NIVEL},
             EscritorDeEstructurasTMX::escribir_tiles_de_escalera_caverna},
            {{SectorActual::CAVERNA, TipoEntidad::SALIDA_CAVERNA},
             EscritorDeEstructurasTMX::escribir_tiles_de_salida_caverna}};
    return ESCRITORES;
}

void EscritorDeEstructurasTMX::escribir_entidades_del_sector(
    SectorActual sector, const MapaEditable& mapa, CapasDeExportacionTMX& capas) {
    const auto& escritores = obtener_escritores_por_entidad();
    const std::vector<EntidadDelMapa>& entidades = mapa.listar_todas_las_entidades();
    for (const EntidadDelMapa& entidad : entidades) {
        auto iterador = escritores.find({sector, entidad.obtener_tipo()});
        if (iterador != escritores.end()) {
            int origen_columna = 0;
            int origen_fila = 0;
            entidad.consultar_origen(origen_columna, origen_fila);
            iterador->second(origen_columna, origen_fila, capas);
        }
    }
}
