#ifndef GENERADOR_DE_PERIMETRO_H
#define GENERADOR_DE_PERIMETRO_H

#include <cstdint>

class MapaEditable;

class GeneradorDePerimetro {
protected:
    static void pintar_pared_bloqueante(
        MapaEditable& mapa, int columna, int fila, uint32_t tile_suelo, uint8_t propiedades_suelo,
        uint32_t tile_estructura);
    static void abrir_paso_libre(
        MapaEditable& mapa, int columna, int fila, uint32_t tile_suelo, uint8_t propiedades_suelo);

public:
    virtual ~GeneradorDePerimetro() = default;
    virtual void generar(MapaEditable& mapa) const = 0;

    static void generar_para_sector(MapaEditable& mapa);
};

#endif  // GENERADOR_DE_PERIMETRO_H
