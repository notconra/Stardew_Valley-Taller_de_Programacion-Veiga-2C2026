#ifndef CUADRICULA_H
#define CUADRICULA_H

#include <cstddef>
#include <cstdint>
#include <vector>

#include "casilla_del_mapa.h"

class Cuadricula {
private:
    int cantidad_de_columnas;
    int cantidad_de_filas;
    std::vector<CasillaDelMapa> casillas;

    size_t calcular_indice(int columna, int fila) const;

public:
    Cuadricula(int columnas, int filas, const CasillaDelMapa& casilla_por_defecto);

    bool esta_dentro(int columna, int fila) const;

    CasillaDelMapa obtener_casilla(int columna, int fila) const;
    void establecer_casilla(int columna, int fila, const CasillaDelMapa& casilla);

    void desplazar_y_redimensionar(
        int agregar_izquierda, int agregar_arriba, int agregar_derecha, int agregar_abajo,
        const CasillaDelMapa& casilla_relleno);
    std::vector<uint32_t> exportar_tiles() const;
};

#endif  // CUADRICULA_H
