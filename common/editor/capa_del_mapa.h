#ifndef CAPA_DEL_MAPA_H
#define CAPA_DEL_MAPA_H

#include <cstdint>
#include <vector>

#include "casilla_del_mapa.h"
#include "cuadricula.h"

enum class TipoCapa : uint8_t { SUELO = 0, ESTRUCTURAS = 1, FRENTE = 2 };

class CapaDelMapa {
private:
    Cuadricula cuadricula;

public:
    CapaDelMapa(int columnas, int filas, const CasillaDelMapa& casilla_por_defecto);

    CasillaDelMapa consultar_casilla(int columna, int fila) const;
    void pintar(int columna, int fila, uint32_t id_tile, uint8_t propiedades);
    void borrar(int columna, int fila);
    void desplazar_y_redimensionar(
        int agregar_izquierda, int agregar_arriba, int agregar_derecha, int agregar_abajo,
        const CasillaDelMapa& casilla_relleno);
    std::vector<uint32_t> exportar_tiles() const;
};

#endif  // CAPA_DEL_MAPA_H
