#ifndef GENERADOR_PERIMETRO_CAVERNA_H
#define GENERADOR_PERIMETRO_CAVERNA_H

#include <array>
#include <cstdint>
#include <vector>

#include "generador_de_perimetro.h"

class MapaEditable;

class GeneradorPerimetroCaverna : public GeneradorDePerimetro {
private:
    using GrillaPiso = std::vector<std::vector<bool>>;
    using GrillaAlturaMuroNorte = std::vector<std::vector<int>>;

    static constexpr uint32_t TILE_PISO_RELLENO_BORDE = 139;
    static constexpr uint32_t TILE_ESQUINA_OESTE_INFERIOR = 197;
    static constexpr uint32_t TILE_ESQUINA_ESTE_INFERIOR = 207;
    static constexpr uint32_t TILE_BORDE_SUR_IZQUIERDO = 214;
    static constexpr uint32_t TILE_BORDE_SUR_PAR = 215;
    static constexpr uint32_t TILE_BORDE_SUR_IMPAR = 216;
    static constexpr uint32_t TILE_BORDE_SUR_DERECHO = 222;
    static constexpr uint32_t TILE_ESQUINA_CONCAVA_OESTE = 233;
    static constexpr uint32_t TILE_ESQUINA_CONCAVA_ESTE = 237;

    static bool hay_piso_en(const GrillaPiso& grilla_piso, int columna, int fila);
    static void limpiar_muros_previos(MapaEditable& mapa);
    static bool ajustar_margenes_de_contenido(MapaEditable& mapa);
    static GrillaPiso construir_grilla_piso(const MapaEditable& mapa);
    static GrillaPiso construir_grilla_muro_sur(
        const GrillaPiso& grilla_piso, int total_columnas, int total_filas);

    static GrillaAlturaMuroNorte generar_muro_norte(
        MapaEditable& mapa, const GrillaPiso& grilla_piso, const GrillaPiso& es_muro_sur);
    static void pintar_esquina_muro_norte_en_lado(
        MapaEditable& mapa, const GrillaPiso& grilla_piso, const GrillaPiso& es_muro_sur,
        const GrillaAlturaMuroNorte& altura_muro_norte, int columna_vecina, int fila,
        int indice_altura, const std::array<uint32_t, 4>& tiles_esquina);
    static void generar_esquinas_muro_norte(
        MapaEditable& mapa, const GrillaPiso& grilla_piso, const GrillaPiso& es_muro_sur,
        const GrillaAlturaMuroNorte& altura_muro_norte);

    static void pintar_casilla_muro_lateral(
        MapaEditable& mapa, const GrillaPiso& grilla_piso, int columna, int fila,
        int delta_hacia_piso, int nivel_muro_norte, uint32_t tile_interior, uint32_t tile_esquina,
        uint32_t tile_exterior);
    static void generar_muros_laterales(
        MapaEditable& mapa, const GrillaPiso& grilla_piso, const GrillaPiso& es_muro_sur,
        const GrillaAlturaMuroNorte& altura_muro_norte);
    static void generar_muro_sur(
        MapaEditable& mapa, const GrillaPiso& grilla_piso, const GrillaPiso& es_muro_sur);

public:
    static bool es_tile_muro(uint32_t id_tile);
    static uint32_t tile_muro_norte(int distancia_desde_piso, int columna);
    void generar(MapaEditable& mapa) const override;
};

#endif  // GENERADOR_PERIMETRO_CAVERNA_H
