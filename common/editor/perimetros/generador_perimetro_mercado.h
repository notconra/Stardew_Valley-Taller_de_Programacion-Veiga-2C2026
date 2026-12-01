#ifndef GENERADOR_PERIMETRO_MERCADO_H
#define GENERADOR_PERIMETRO_MERCADO_H

#include <cstdint>

#include "editor/capa_del_mapa.h"
#include "generador_de_perimetro.h"

class MapaEditable;

class GeneradorPerimetroMercado : public GeneradorDePerimetro {
private:
    struct TilesColumnaSur {
        uint32_t zocalo;
        uint32_t base;
        uint32_t frente;
    };

    static constexpr uint32_t TILE_PIEDRA_PARED_NORTE = 22;
    static constexpr uint32_t TILE_MOLDURA_PARED_NORTE = 113;

    static constexpr uint32_t TILE_TECHO_ESQUINA_NOROESTE = 2186;
    static constexpr uint32_t TILE_TECHO_NORTE = 2179;
    static constexpr uint32_t TILE_TECHO_ESQUINA_NORESTE = 2188;
    static constexpr uint32_t TILE_PARED_LATERAL_OESTE = 2241;
    static constexpr uint32_t TILE_PARED_LATERAL_ESTE = 2245;

    static constexpr uint32_t TILE_ZOCALO_SUR_ESQUINA_OESTE = 2337;
    static constexpr uint32_t TILE_ZOCALO_SUR_MARCO_PUERTA_IZQ = 2339;
    static constexpr uint32_t TILE_ZOCALO_SUR_MARCO_PUERTA_DER = 2340;
    static constexpr uint32_t TILE_ZOCALO_SUR_POR_DEFECTO = 2342;
    static constexpr uint32_t TILE_ZOCALO_SUR_ESQUINA_ESTE = 2344;

    static constexpr uint32_t TILE_BASE_SUR_POR_DEFECTO = 2177;
    static constexpr uint32_t TILE_BASE_SUR_PUERTA_IZQ = 2273;
    static constexpr uint32_t TILE_BASE_SUR_PUERTA_DER = 2307;

    static constexpr uint32_t TILE_FRENTE_ZOCALO_IZQ_1 = 162;
    static constexpr uint32_t TILE_FRENTE_ZOCALO_PUERTA_IZQ = 163;
    static constexpr uint32_t TILE_FRENTE_ZOCALO_PUERTA_DER = 164;
    static constexpr uint32_t TILE_FRENTE_ZOCALO_POR_DEFECTO = 166;
    static constexpr uint32_t TILE_FRENTE_ZOCALO_DER_1 = 167;

    static void limpiar_casilla_si_es_perimetro(
        MapaEditable& mapa, TipoCapa capa, int columna, int fila);
    static void limpiar_perimetro_anterior(
        MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas);
    static void generar_muro_norte(MapaEditable& mapa, int cantidad_de_columnas);
    static void generar_muros_laterales(
        MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas);
    static void generar_muro_sur(
        MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas);

public:
    static bool es_tile_perimetro(uint32_t id_tile);
    void generar(MapaEditable& mapa) const override;
};

#endif  // GENERADOR_PERIMETRO_MERCADO_H
