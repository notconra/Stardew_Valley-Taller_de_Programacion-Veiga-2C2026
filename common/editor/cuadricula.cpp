#include "cuadricula.h"

#include <stdexcept>
#include <utility>
#include <vector>

Cuadricula::Cuadricula(int columnas, int filas, const CasillaDelMapa& casilla_por_defecto)
    : cantidad_de_columnas(columnas), cantidad_de_filas(filas) {
    if (columnas <= 0 || filas <= 0) {
        throw std::invalid_argument("Las dimensiones de la cuadricula deben ser positivas.");
    }
    casillas.assign(
        static_cast<size_t>(columnas) * static_cast<size_t>(filas),
        casilla_por_defecto);
}

size_t Cuadricula::calcular_indice(int columna, int fila) const {
    return static_cast<size_t>(fila) * static_cast<size_t>(cantidad_de_columnas) +
           static_cast<size_t>(columna);
}

bool Cuadricula::esta_dentro(int columna, int fila) const {
    return (columna >= 0) && (columna < cantidad_de_columnas) && (fila >= 0) &&
           (fila < cantidad_de_filas);
}

CasillaDelMapa Cuadricula::obtener_casilla(int columna, int fila) const {
    if (!esta_dentro(columna, fila)) {
        return CasillaDelMapa(0, PropiedadDeCasilla::BLOQUEA);
    }
    return casillas[calcular_indice(columna, fila)];
}

void Cuadricula::establecer_casilla(int columna, int fila, const CasillaDelMapa& casilla) {
    if (esta_dentro(columna, fila)) {
        casillas[calcular_indice(columna, fila)] = casilla;
    }
}

void Cuadricula::desplazar_y_redimensionar(
    int agregar_izquierda, int agregar_arriba, int agregar_derecha, int agregar_abajo,
    const CasillaDelMapa& casilla_relleno) {
    int nuevas_columnas = cantidad_de_columnas + agregar_izquierda + agregar_derecha;
    int nuevas_filas = cantidad_de_filas + agregar_arriba + agregar_abajo;
    if (nuevas_columnas <= 0 || nuevas_filas <= 0) {
        return;
    }

    std::vector<CasillaDelMapa> nueva_matriz(
        static_cast<size_t>(nuevas_columnas) * static_cast<size_t>(nuevas_filas),
        casilla_relleno);

    int fila = 0;
    while (fila < cantidad_de_filas) {
        int fila_destino = fila + agregar_arriba;
        if (fila_destino >= 0 && fila_destino < nuevas_filas) {
            int columna = 0;
            while (columna < cantidad_de_columnas) {
                int columna_destino = columna + agregar_izquierda;
                if (columna_destino >= 0 && columna_destino < nuevas_columnas) {
                    size_t indice_nuevo =
                        static_cast<size_t>(fila_destino * nuevas_columnas + columna_destino);
                    size_t indice_viejo =
                        static_cast<size_t>(fila * cantidad_de_columnas + columna);
                    nueva_matriz[indice_nuevo] = casillas[indice_viejo];
                }
                columna++;
            }
        }
        fila++;
    }

    cantidad_de_columnas = nuevas_columnas;
    cantidad_de_filas = nuevas_filas;
    casillas = std::move(nueva_matriz);
}

std::vector<uint32_t> Cuadricula::exportar_tiles() const {
    std::vector<uint32_t> identificadores(casillas.size(), 0);
    size_t indice = 0;
    while (indice < casillas.size()) {
        identificadores[indice] = casillas[indice].obtener_id_tile();
        indice++;
    }
    return identificadores;
}
