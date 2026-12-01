#ifndef CARGADOR_DE_SECTOR_TMX_H
#define CARGADOR_DE_SECTOR_TMX_H

#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "catalogo_de_terrenos.h"
#include "mapa_editable.h"

class LectorDeMapasTMX;
struct PuestoTMX;
struct TransicionTMX;

class CargadorDeSectorTMX {
private:
    static constexpr int ANCHO_TILE_PIXELES = 16;
    static constexpr int ALTO_TILE_PIXELES = 16;
    static constexpr uint32_t MASCARA_ID_TILE = 0x1FFFFFFF;
    static constexpr uint32_t MASCARA_ESPEJADO_TMX = 0xE0000000;
    static constexpr uint32_t PRIMER_IDENTIFICADOR_PUEBLO_TMX = 2040;
    static constexpr uint32_t CANTIDAD_TILES_PUEBLO = 2304;
    static constexpr uint32_t GID_PASTO_LANDSCAPE_PUEBLO = 176;
    static constexpr int DISTANCIA_MAXIMA_MURO_SALIDA_CAVERNA = 4;
    static constexpr int FILA_FIN_PARED_NORTE_MERCADO = 3;

    static constexpr const char* CAPA_SUELO_TMX = "Back";
    static constexpr const char* CAPA_BACK2_TMX = "Back2";
    static constexpr const char* CAPA_ESTRUCTURAS_TMX = "Buildings";
    static constexpr const char* CAPA_FRENTE_TMX = "Front";
    static constexpr const char* CAPA_COLISIONES_TMX = "Colisiones";
    static constexpr const char* CAPA_TRANSICIONES_TMX = "Transiciones";
    static constexpr const char* CAPA_INTERACCIONES_TMX = "Interacciones";

    static constexpr const char* DESTINO_GRANJA = "granja";

    static constexpr uint32_t PRIMER_GID_TILES_CABANIA = 3224;
    static constexpr uint32_t PRIMER_GID_TILES_CENTRO_COMUNITARIO = 3320;
    static constexpr uint32_t ULTIMO_GID_TILES_CENTRO_COMUNITARIO = 3640;

    static constexpr uint32_t TILE_ESCALERA_CAVERNA = 174;
    static constexpr uint32_t TILE_SALIDA_CAVERNA_BASE = 116;
    static constexpr uint32_t TILE_SALIDA_CAVERNA_TRAMO_1 = 100;
    static constexpr uint32_t TILE_SALIDA_CAVERNA_TRAMO_2 = 84;
    static constexpr uint32_t TILE_SALIDA_CAVERNA_TRAMO_3 = 68;
    static constexpr std::array<uint32_t, 5> TILES_ESTRUCTURA_CAVERNA = {
        TILE_ESCALERA_CAVERNA,
        TILE_SALIDA_CAVERNA_BASE,
        TILE_SALIDA_CAVERNA_TRAMO_1,
        TILE_SALIDA_CAVERNA_TRAMO_2,
        TILE_SALIDA_CAVERNA_TRAMO_3};
    static constexpr std::array<uint32_t, 3> TRAMOS_SALIDA_CAVERNA = {
        TILE_SALIDA_CAVERNA_TRAMO_1, TILE_SALIDA_CAVERNA_TRAMO_2, TILE_SALIDA_CAVERNA_TRAMO_3};

    struct AreaEntidadCompuesta {
        TipoEntidad tipo;
        int columna;
        int fila;
        int ancho;
        int alto;
    };

    struct InformacionEntidadTransicion {
        TipoEntidad tipo_entidad;
        int desplazamiento_columna;
        int desplazamiento_fila;
        int ancho_casillas;
        int alto_casillas;
    };

    static MapaEditable crear_mapa_base(
        const LectorDeMapasTMX& lector, const std::string& ruta_archivo_tmx, SectorActual sector,
        uint8_t& propiedades_base);
    static uint32_t normalizar_tile_sector(uint32_t gid_tmx, SectorActual sector);
    static std::vector<AreaEntidadCompuesta> extraer_areas_entidades_compuestas(
        const std::vector<TransicionTMX>& transiciones);
    static bool debe_omitir_tile_por_entidad(
        int columna, int fila, TipoCapa capa, SectorActual sector,
        const std::vector<AreaEntidadCompuesta>& areas_entidades);
    static bool es_tile_de_estructura_compuesta(uint32_t gid_tmx, SectorActual sector);
    static void cargar_capa_en_mapa(
        MapaEditable& mapa, const std::vector<uint32_t>& datos_capa, TipoCapa capa,
        SectorActual sector, uint8_t propiedades_por_defecto,
        const std::vector<AreaEntidadCompuesta>& areas_entidades);
    static void cargar_suelo_caverna(
        MapaEditable& mapa, const std::vector<uint32_t>& capa_suelo,
        const std::vector<uint32_t>& capa_estructuras,
        const std::vector<uint32_t>& capa_colisiones);
    static void cargar_capas_estandar(
        const LectorDeMapasTMX& lector, const std::string& ruta_archivo_tmx, SectorActual sector,
        MapaEditable& mapa, uint8_t propiedades_base,
        const std::vector<AreaEntidadCompuesta>& areas_entidades);
    static void cargar_capas_mercado_estandar(
        const LectorDeMapasTMX& lector, const std::string& ruta_archivo_tmx, MapaEditable& mapa,
        uint8_t propiedades_base);
    static void restaurar_muro_sobre_salida_caverna(
        MapaEditable& mapa, int columna_salida, int fila_salida);
    static void cargar_transiciones(
        MapaEditable& mapa, SectorActual sector, const std::vector<TransicionTMX>& transiciones);
    static void deducir_ubicacion_puesto(
        const PuestoTMX& puesto, int& columna_npc, int& fila_npc, Direccion& orientacion);
    static void cargar_puestos(const LectorDeMapasTMX& lector, MapaEditable& mapa);

    static const std::map<SectorActual, uint8_t>& obtener_propiedades_base_por_sector();
    static const std::map<std::string, InformacionEntidadTransicion>&
    obtener_destinos_a_entidades();
    static const std::map<std::string, TipoEntidad>& obtener_identificadores_a_puesto();

public:
    static MapaEditable cargar_sector(const std::string& ruta_archivo_tmx, SectorActual sector);
};

#endif  // CARGADOR_DE_SECTOR_TMX_H
