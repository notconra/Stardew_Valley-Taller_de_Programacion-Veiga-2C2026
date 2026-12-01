#ifndef EXPORTADOR_DE_SECTOR_TMX_H
#define EXPORTADOR_DE_SECTOR_TMX_H

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "catalogo_de_terrenos.h"
#include "escritor_tmx.h"
#include "mapa_editable.h"

struct DestinosDeTransicion {
    int columna_destino_pueblo = 4;
    int fila_destino_pueblo = 12;
    int columna_destino_granja = 64;
    int fila_destino_granja = 15;
    int columna_destino_caverna = 14;
    int fila_destino_caverna = 17;
    int columna_salida_caverna = 10;
    int fila_salida_caverna = 10;
    int columna_destino_mercado = 9;
    int fila_destino_mercado = 14;
};

class ExportadorDeSectorTMX {
private:
    // "llegada" es el lugar con nombre del mapa destino adonde lleva (vacío si no tiene), y
    // "llegada_propia" el lugar con nombre que se marca delante de esta puerta en el mapa que se
    // exporta, para que lleguen ahí desde el destino (vacío si no hace falta).
    struct DefinicionTransicionTMX {
        const char* mapa_destino;
        int columna_destino;
        int fila_destino;
        const char* llegada;
        const char* llegada_propia;
    };

    struct ZonaPuertaTMX {
        int desplazamiento_columna;
        int desplazamiento_fila;
        int ancho_casillas;
        int alto_casillas;
    };

    static constexpr int ANCHO_TILE_PIXELES = 16;
    static constexpr int ALTO_TILE_PIXELES = 16;

    static constexpr const char* CAPA_SUELO_TMX = "Back";
    static constexpr const char* CAPA_ESTRUCTURAS_TMX = "Buildings";
    static constexpr const char* CAPA_FRENTE_TMX = "Front";
    static constexpr const char* CAPA_ALWAYS_FRONT_TMX = "AlwaysFront";
    static constexpr const char* CAPA_ALWAYS_FRONT_2_TMX = "AlwaysFront2";
    static constexpr const char* CAPA_COLISIONES_TMX = "Colisiones";

    static constexpr const char* CAPA_TRANSICIONES_TMX = "Transiciones";
    static constexpr const char* CAPA_INTERACCIONES_TMX = "Interacciones";

    static constexpr const char* DESTINO_PUEBLO = "Town";
    static constexpr const char* DESTINO_GRANJA = "granja";
    static constexpr const char* DESTINO_CABANIA = "FarmHouse2";
    static constexpr const char* DESTINO_CENTRO_COMUNITARIO = "centro_comunitario";
    static constexpr const char* DESTINO_MERCADO = "mercado";
    static constexpr const char* DESTINO_CAVERNA = "mazmorra";
    static constexpr const char* DESTINO_SIGUIENTE_NIVEL = "siguiente";

    static constexpr int COLUMNA_SPAWN_CASA = 27;
    static constexpr int FILA_SPAWN_CASA = 28;
    static constexpr int COLUMNA_SPAWN_CENTRO = 32;
    static constexpr int FILA_SPAWN_CENTRO = 22;
    static constexpr int ALTO_TRANSICION_SALIDA_MERCADO_PIXELES = 10;

    static constexpr uint32_t GID_PASTO_LANDSCAPE_PUEBLO = 176;
    static constexpr uint32_t MASCARA_ID_TILE = 0x1FFFFFFF;
    static constexpr uint32_t MASCARA_ESPEJADO_TMX = 0xE0000000;

    // Tileset Casas (houses.png) y Pueblo
    static constexpr uint32_t FIRST_GID_HOUSES = 3224;
    static constexpr int COLUMNAS_TILESET_HOUSES = 17;
    static constexpr int TOTAL_TILES_HOUSES = 459;
    static constexpr int ANCHO_IMAGEN_HOUSES = 272;
    static constexpr int ALTO_IMAGEN_HOUSES = 432;
    static constexpr const char* RUTA_TILESET_HOUSES = "Assets/Buildings/houses.png";
    static constexpr const char* NOMBRE_TILESET_HOUSES = "houses";
    static constexpr uint32_t FIRST_GID_PUEBLO = 2040;

    EscritorTMX escritor;
    SectorActual sector;
    DestinosDeTransicion destinos;

    void configurar_tileset();
    void configurar_tilesets_mercado();
    void configurar_tilesets_granja();
    void configurar_tilesets_pueblo();

    void exportar_capas_de_tiles(const MapaEditable& mapa);
    void exportar_entidades(const MapaEditable& mapa);
    void exportar_puesto_comerciante(
        const MapaEditable& mapa, const EntidadDelMapa& entidad, const char* id_puesto);
    void exportar_transicion_entidad(
        const MapaEditable& mapa, const EntidadDelMapa& entidad,
        const DefinicionTransicionTMX& definicion);
    void exportar_salida_mercado(const MapaEditable& mapa);

    std::map<TipoEntidad, DefinicionTransicionTMX> construir_transiciones_por_tipo() const;

    // La casilla donde aparece el que sale por esa puerta (en píxeles del mapa). Por defecto es la
    // de abajo de la zona. Si la puerta está en un borde del mapa (el camino entre la granja y el
    // pueblo), es la de al lado del lado de adentro, para no aparecer encima de la puerta.
    void casilla_delante_de_la_puerta(
        const MapaEditable& mapa, int posicion_x, int posicion_y, int ancho, int alto, int& columna,
        int& fila) const;
    static uint32_t traducir_tile_pueblo_para_exportar(uint32_t gid_tmx);
    static const std::map<TipoEntidad, const char*>& obtener_puestos_por_tipo();
    static const std::map<TipoEntidad, ZonaPuertaTMX>& obtener_zonas_puerta_por_tipo();

public:
    ExportadorDeSectorTMX(
        SectorActual sector_actual, const MapaEditable& mapa_sector,
        const DestinosDeTransicion& destinos_transicion = DestinosDeTransicion());

    bool exportar_a_archivo(const std::string& ruta_archivo_destino) const;
};

#endif  // EXPORTADOR_DE_SECTOR_TMX_H
