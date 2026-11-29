#ifndef GENERADOR_DE_PERIMETROS_H
#define GENERADOR_DE_PERIMETROS_H

#include <cstdint>
#include <vector>

class MapaEditable;

class GeneradorDePerimetros {
private:
    static void pintar_borde_lateral_granja(
        MapaEditable& mapa, int columna, int fila_lateral, uint32_t tile_a, uint32_t tile_b,
        uint32_t tile_paso_lateral);
    static bool es_piso_en_mascara(
        const std::vector<std::vector<bool>>& mascara_piso, int columna, int fila);

public:
    GeneradorDePerimetros() = delete;

    static void generar_muro_perimetral_granja(MapaEditable& mapa);
    static void generar_muro_perimetral_pueblo(MapaEditable& mapa);
    static void reconstruir_perimetro_mercado(MapaEditable& mapa);
    static void generar_muros_caverna(MapaEditable& mapa);

    static bool es_tile_perimetro_mercado(uint32_t identificador_tile);
    static bool es_tile_muro_caverna(uint32_t identificador_tile);
    static uint32_t tile_acantilado_norte_caverna(int distancia_desde_piso, int columna);
};

#endif  // GENERADOR_DE_PERIMETROS_H
