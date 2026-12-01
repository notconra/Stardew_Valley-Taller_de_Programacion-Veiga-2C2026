#ifndef GENERADOR_PERIMETRO_PUEBLO_H
#define GENERADOR_PERIMETRO_PUEBLO_H

#include <cstdint>

#include "generador_de_perimetro.h"

class MapaEditable;

class GeneradorPerimetroPueblo : public GeneradorDePerimetro {
private:
    static void abrir_paso_en_borde(MapaEditable& mapa, int columna, int fila_punta, int fila_base);
    static void pintar_tramo_de_valla(
        MapaEditable& mapa, int columna, int fila_punta, int fila_base, uint32_t tile_punta,
        uint32_t tile_base);

    static void generar_muro_norte(MapaEditable& mapa, int cantidad_de_columnas);
    static void generar_muro_sur(
        MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas);
    static void generar_muros_laterales(
        MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas);

public:
    void generar(MapaEditable& mapa) const override;
};

#endif  // GENERADOR_PERIMETRO_PUEBLO_H
