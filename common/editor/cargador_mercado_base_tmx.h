#ifndef CARGADOR_MERCADO_BASE_TMX_H
#define CARGADOR_MERCADO_BASE_TMX_H

#include <array>
#include <cstdint>
#include <vector>

#include "catalogo_de_estampas.h"
#include "mapa_editable.h"

class LectorDeMapasTMX;

class CargadorMercadoBaseTMX {
private:
    struct EstampaInicialMercado {
        TipoEstampa tipo;
        int columna;
        int fila;
    };

    static constexpr const char* CAPA_ESTRUCTURAS_TMX = "Buildings";
    static constexpr const char* CAPA_PAREDES_TMX = "Paredes";
    static constexpr const char* CAPA_BACK3_TMX = "Back3";
    static constexpr const char* CAPA_BUILDINGS2_TMX = "Buildings2";
    static constexpr const char* CAPA_FRENTE_TMX = "Front";

    static constexpr int DESPLAZAMIENTO_FILA_ZOCALO = 2;
    static constexpr uint32_t TILE_PIEDRA_PARED_NORTE = 22;
    static constexpr uint32_t TILE_MOLDURA_PARED_NORTE = 113;
    static constexpr uint32_t TILE_ALFOMBRA_AZUL = 263;
    static constexpr uint32_t TILE_ZOCALO_UMBRAL = 2342;

    static constexpr std::array<EstampaInicialMercado, 9> ESTAMPAS_INICIALES = {{
        {TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO, 1, 4},
        {TipoEstampa::MERCADO_MOSTRADOR_DERECHO, 12, 4},
        {TipoEstampa::MERCADO_PUESTO_IZQUIERDO, 1, 8},
        {TipoEstampa::MERCADO_PUESTO_DERECHO, 15, 8},
        {TipoEstampa::MERCADO_MESA_FRUTAS, 7, 9},
        {TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA, 1, 13},
        {TipoEstampa::MERCADO_ESTANTERIA_DERECHA, 12, 13},
        {TipoEstampa::MERCADO_PLANTA_MACETA, 7, 14},
        {TipoEstampa::MERCADO_PLANTA_MACETA, 11, 14},
    }};

    static void cargar_suelo_desde_back2(
        const std::vector<uint32_t>& capa_back2, MapaEditable& mapa, uint8_t propiedades_base);
    static void cargar_perimetro_estructuras(const LectorDeMapasTMX& lector, MapaEditable& mapa);
    static bool contiene_tiles_no_vacios(const std::vector<uint32_t>& capa);
    static void cargar_frente_y_mobiliario_base(
        const std::vector<uint32_t>& capa_frente, MapaEditable& mapa);
    static void cargar_frente_y_mobiliario_editado(
        const LectorDeMapasTMX& lector, const std::vector<uint32_t>& capa_frente,
        MapaEditable& mapa);

public:
    static void cargar(
        const LectorDeMapasTMX& lector, const std::vector<uint32_t>& capa_back2, MapaEditable& mapa,
        uint8_t propiedades_base);
};

#endif  // CARGADOR_MERCADO_BASE_TMX_H
