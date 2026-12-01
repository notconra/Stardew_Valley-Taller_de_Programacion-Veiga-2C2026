#ifndef GESTOR_DE_ESTAMPAS_H
#define GESTOR_DE_ESTAMPAS_H

#include <array>
#include <cstdint>
#include <vector>

#include "catalogo_de_estampas.h"

class MapaEditable;

struct EstampaUbicada {
    TipoEstampa tipo;
    int columna;
    int fila;
    int ancho;
    int alto;
};

class GestorDeEstampas {
private:
    static constexpr std::array<int, 4> DESPLAZAMIENTOS_X = {0, 0, 1, -1};
    static constexpr std::array<int, 4> DESPLAZAMIENTOS_Y = {1, -1, 0, 0};

    std::vector<EstampaUbicada> estampas_ubicadas;

    int buscar_indice_en_casilla(int columna, int fila) const;
    static void retirar_estanque_conectado(
        MapaEditable& mapa, int columna_origen, int fila_origen, uint32_t tile_base,
        uint8_t propiedades_base);

public:
    bool puede_colocarse_en(
        const MapaEditable& mapa, const DefinicionEstampa& estampa, int columna_origen,
        int fila_origen) const;
    bool casilla_pertenece_a_estanque(const MapaEditable& mapa, int columna, int fila) const;
    const EstampaUbicada* buscar_en_casilla(const MapaEditable& mapa, int columna, int fila) const;
    bool retirar_en_casilla(
        MapaEditable& mapa, int columna, int fila, uint32_t tile_base, uint8_t propiedades_base);
    void estampar(
        MapaEditable& mapa, const DefinicionEstampa& estampa, int columna_origen, int fila_origen);

    const std::vector<EstampaUbicada>& listar_todas() const;

    std::vector<EstampaUbicada> preparar_desplazamiento(
        int nuevas_columnas, int nuevas_filas, int agregar_izquierda, int agregar_arriba) const;
    void reemplazar_estampas(std::vector<EstampaUbicada> nuevas_estampas);
};

#endif  // GESTOR_DE_ESTAMPAS_H
