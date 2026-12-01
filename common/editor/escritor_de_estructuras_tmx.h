#ifndef ESCRITOR_DE_ESTRUCTURAS_TMX_H
#define ESCRITOR_DE_ESTRUCTURAS_TMX_H

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <utility>
#include <vector>

#include "catalogo_de_terrenos.h"
#include "mapa_editable.h"
#include "tipo_entidad.h"

struct CapasDeExportacionTMX {
    int total_columnas;
    int total_filas;
    std::vector<uint32_t>& tiles_suelo;
    std::vector<uint32_t>& tiles_estructuras;
    std::vector<uint32_t>& tiles_frente;
    std::vector<uint32_t>& tiles_colisiones;
};

class EscritorDeEstructurasTMX {
private:
    static constexpr uint32_t FIRST_GID_HOUSES = 3224;
    static constexpr int COLUMNAS_TILESET_HOUSES = 17;

    // Dimensiones y capas de la Cabaña (9x9)
    static constexpr int ANCHO_CABANIA_CASILLAS = 9;
    static constexpr int ALTO_CABANIA_CASILLAS = 9;
    static constexpr int COLUMNA_DESPLAZAMIENTO_SPRITE_CABANIA = 1;
    static constexpr int FILA_LIMITE_TECHO_CABANIA = 4;
    static constexpr int FILA_PORCHE_CABANIA = 7;
    static constexpr int FILA_ESCALONES_CABANIA = 8;
    static constexpr int COLUMNA_INICIO_PORCHE_CABANIA = 1;
    static constexpr int COLUMNA_FIN_PORCHE_CABANIA = 7;
    static constexpr int COLUMNA_INICIO_ALFOMBRA_CABANIA = 4;
    static constexpr int COLUMNA_FIN_ALFOMBRA_CABANIA = 6;

    // Dimensiones y capas del Centro Comunitario (12x10)
    static constexpr uint32_t FIRST_GID_PUEBLO = 2040;
    static constexpr int COLUMNAS_TILESET_PUEBLO = 32;
    static constexpr int FILA_ORIGEN_SPRITE_CENTRO_COMUNITARIO = 40;
    static constexpr int ANCHO_CENTRO_COMUNITARIO_CASILLAS = 12;
    static constexpr int ALTO_CENTRO_COMUNITARIO_CASILLAS = 10;
    static constexpr int FILA_LIMITE_TECHO_CENTRO_COMUNITARIO = 5;
    static constexpr int FILA_ACCESO_CENTRO_COMUNITARIO = 9;
    static constexpr int COLUMNA_INICIO_ACCESO_CENTRO_COMUNITARIO = 4;
    static constexpr int COLUMNA_FIN_ACCESO_CENTRO_COMUNITARIO = 7;

    // Dimensiones y capas del Mercado exterior (10x10)
    static constexpr int ANCHO_MERCADO_CASILLAS = 10;
    static constexpr int ALTO_MERCADO_CASILLAS = 10;
    static constexpr int FILA_LIMITE_TECHO_MERCADO = 5;
    static constexpr int FILA_ACCESO_MERCADO = 9;
    static constexpr int COLUMNA_INICIO_ACCESO_MERCADO = 5;
    static constexpr int COLUMNA_FIN_ACCESO_MERCADO = 6;
    static constexpr int FILA_TECHO_SPRITE_MERCADO = 10;
    static constexpr int COLUMNA_TECHO_SPRITE_MERCADO = 25;
    static constexpr int ANCHO_TECHO_SPRITE_MERCADO = 7;
    static constexpr int FILA_CUERPO_SPRITE_MERCADO = 11;
    static constexpr int COLUMNA_CUERPO_SPRITE_MERCADO = 5;

    // Entrada, escalera y salida de Caverna
    static constexpr int ANCHO_ENTRADA_CAVERNA = 3;
    static constexpr int ALTO_ENTRADA_CAVERNA = 4;
    static constexpr int COLUMNA_BOCA_CAVERNA = 1;
    static constexpr int FILA_INICIO_BOCA_CAVERNA = 2;
    static constexpr uint32_t TILE_ESCALERA_CAVERNA = 174;
    static constexpr uint32_t TILE_SALIDA_CAVERNA_BASE = 116;
    static constexpr uint32_t TILE_SALIDA_CAVERNA_TRAMO_1 = 100;
    static constexpr uint32_t TILE_SALIDA_CAVERNA_TRAMO_2 = 84;
    static constexpr uint32_t TILE_SALIDA_CAVERNA_TRAMO_3 = 68;
    static constexpr int CANTIDAD_TRAMOS_SALIDA_CAVERNA = 4;

    static bool esta_dentro(int columna, int fila, const CapasDeExportacionTMX& capas);
    static void escribir_celda_edificio(
        size_t indice_mapa, int fila_local, uint32_t gid_global, int fila_limite_techo,
        bool es_acceso, uint32_t colision_en_acceso, CapasDeExportacionTMX& capas);
    static void escribir_tiles_de_cabania(
        int origen_columna, int origen_fila, CapasDeExportacionTMX& capas);
    static void escribir_tiles_de_centro_comunitario(
        int origen_columna, int origen_fila, CapasDeExportacionTMX& capas);
    static void escribir_tiles_de_mercado(
        int origen_columna, int origen_fila, CapasDeExportacionTMX& capas);
    static void escribir_tiles_de_entrada_caverna(
        int origen_columna, int origen_fila, CapasDeExportacionTMX& capas);
    static void escribir_tiles_de_escalera_caverna(
        int origen_columna, int origen_fila, CapasDeExportacionTMX& capas);
    static void escribir_tiles_de_salida_caverna(
        int origen_columna, int origen_fila, CapasDeExportacionTMX& capas);
    static const std::map<
        std::pair<SectorActual, TipoEntidad>,
        std::function<void(int, int, CapasDeExportacionTMX&)>>&
    obtener_escritores_por_entidad();

public:
    static void escribir_entidades_del_sector(
        SectorActual sector, const MapaEditable& mapa, CapasDeExportacionTMX& capas);
};

#endif  // ESCRITOR_DE_ESTRUCTURAS_TMX_H
