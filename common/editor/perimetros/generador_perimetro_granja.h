#ifndef GENERADOR_PERIMETRO_GRANJA_H
#define GENERADOR_PERIMETRO_GRANJA_H

#include <cstdint>

#include "generador_de_perimetro.h"

class MapaEditable;

class GeneradorPerimetroGranja : public GeneradorDePerimetro {
private:
    struct TilesBordeLateral {
        uint32_t inicio;
        uint32_t roca;
        uint32_t pared;
        uint32_t fin;
        uint32_t alterno_a;
        uint32_t alterno_b;
    };

    static bool fila_tiene_transicion(const MapaEditable& mapa, int fila, bool es_oeste);
    static void elegir_tiles_laterales(
        const MapaEditable& mapa, int fila, int fila_sur, bool es_oeste,
        const TilesBordeLateral& tiles, uint32_t& tile_a, uint32_t& tile_b);
    static void pintar_casilla_lateral(
        MapaEditable& mapa, int columna, int fila_lateral, uint32_t tile_a, uint32_t tile_b,
        uint32_t tile_paso_lateral);

    static void generar_muro_norte(MapaEditable& mapa, int cantidad_de_columnas);
    static void generar_muro_sur(
        MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas);
    static void generar_muros_laterales(
        MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas);

public:
    void generar(MapaEditable& mapa) const override;
};

#endif  // GENERADOR_PERIMETRO_GRANJA_H
