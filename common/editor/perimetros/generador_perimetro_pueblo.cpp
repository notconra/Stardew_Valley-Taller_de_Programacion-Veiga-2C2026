#include "generador_perimetro_pueblo.h"

#include "direccion.h"
#include "editor/capa_del_mapa.h"
#include "editor/catalogo_de_estampas.h"
#include "editor/mapa_editable.h"
#include "propiedad_de_casilla.h"

void GeneradorPerimetroPueblo::abrir_paso_en_borde(
    MapaEditable& mapa, int columna, int fila_punta, int fila_base) {
    mapa.borrar_en_capa(TipoCapa::FRENTE, columna, fila_punta);
    mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna, fila_punta);
    mapa.borrar_en_capa(TipoCapa::FRENTE, columna, fila_base);
    mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna, fila_base);
}

void GeneradorPerimetroPueblo::pintar_tramo_de_valla(
    MapaEditable& mapa, int columna, int fila_punta, int fila_base, uint32_t tile_punta,
    uint32_t tile_base) {
    mapa.pintar_en_capa(
        TipoCapa::FRENTE,
        columna,
        fila_punta,
        tile_punta,
        PropiedadDeCasilla::NINGUNA);
    mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna, fila_punta);
    mapa.pintar_en_capa(
        TipoCapa::ESTRUCTURAS,
        columna,
        fila_base,
        tile_base,
        PropiedadDeCasilla::BLOQUEA);
    mapa.borrar_en_capa(TipoCapa::FRENTE, columna, fila_base);
}

void GeneradorPerimetroPueblo::generar_muro_norte(MapaEditable& mapa, int cantidad_de_columnas) {
    if (mapa.tiene_transicion_en_borde(Direccion::ARRIBA, 0) ||
        mapa.tiene_transicion_en_borde(Direccion::IZQUIERDA, 0) ||
        mapa.tiene_transicion_en_borde(Direccion::IZQUIERDA, 1)) {
        abrir_paso_en_borde(mapa, 0, 0, 1);
    } else {
        pintar_tramo_de_valla(
            mapa,
            0,
            0,
            1,
            CatalogoDeEstampas::TILE_VALLA_PUEBLO_PUNTA_NOROESTE,
            CatalogoDeEstampas::TILE_VALLA_PUEBLO_ESQUINA_NOROESTE);
    }

    int columna_noreste = cantidad_de_columnas - 1;
    if (mapa.tiene_transicion_en_borde(Direccion::ARRIBA, columna_noreste) ||
        mapa.tiene_transicion_en_borde(Direccion::DERECHA, 0) ||
        mapa.tiene_transicion_en_borde(Direccion::DERECHA, 1)) {
        abrir_paso_en_borde(mapa, columna_noreste, 0, 1);
    } else {
        pintar_tramo_de_valla(
            mapa,
            columna_noreste,
            0,
            1,
            CatalogoDeEstampas::TILE_VALLA_PUEBLO_PUNTA_NORESTE,
            CatalogoDeEstampas::TILE_VALLA_PUEBLO_ESQUINA_NORESTE);
    }

    for (int columna = 1; columna < columna_noreste; ++columna) {
        if (mapa.tiene_transicion_en_borde(Direccion::ARRIBA, columna)) {
            abrir_paso_en_borde(mapa, columna, 0, 1);
        } else {
            pintar_tramo_de_valla(
                mapa,
                columna,
                0,
                1,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_PUNTAS_NORTE,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_RIEL_NORTE);
        }
    }
}

void GeneradorPerimetroPueblo::generar_muro_sur(
    MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas) {
    int fila_punta_sur = cantidad_de_filas - 2;
    int fila_base_sur = cantidad_de_filas - 1;

    if (mapa.tiene_transicion_en_borde(Direccion::ABAJO, 0) ||
        mapa.tiene_transicion_en_borde(Direccion::IZQUIERDA, fila_punta_sur) ||
        mapa.tiene_transicion_en_borde(Direccion::IZQUIERDA, fila_base_sur)) {
        abrir_paso_en_borde(mapa, 0, fila_punta_sur, fila_base_sur);
    } else {
        pintar_tramo_de_valla(
            mapa,
            0,
            fila_punta_sur,
            fila_base_sur,
            CatalogoDeEstampas::TILE_VALLA_PUEBLO_PUNTA_SUDOESTE,
            CatalogoDeEstampas::TILE_VALLA_PUEBLO_ESQUINA_SUDOESTE);
    }

    int columna_sureste = cantidad_de_columnas - 1;
    if (mapa.tiene_transicion_en_borde(Direccion::ABAJO, columna_sureste) ||
        mapa.tiene_transicion_en_borde(Direccion::DERECHA, fila_punta_sur) ||
        mapa.tiene_transicion_en_borde(Direccion::DERECHA, fila_base_sur)) {
        abrir_paso_en_borde(mapa, columna_sureste, fila_punta_sur, fila_base_sur);
    } else {
        pintar_tramo_de_valla(
            mapa,
            columna_sureste,
            fila_punta_sur,
            fila_base_sur,
            CatalogoDeEstampas::TILE_VALLA_PUEBLO_PUNTA_SUDESTE,
            CatalogoDeEstampas::TILE_VALLA_PUEBLO_ESQUINA_SUDESTE);
    }

    for (int columna = 1; columna < columna_sureste; ++columna) {
        if (mapa.tiene_transicion_en_borde(Direccion::ABAJO, columna)) {
            abrir_paso_en_borde(mapa, columna, fila_punta_sur, fila_base_sur);
        } else {
            pintar_tramo_de_valla(
                mapa,
                columna,
                fila_punta_sur,
                fila_base_sur,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_PUNTAS_SUR,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_RIEL_SUR);
        }
    }
}

void GeneradorPerimetroPueblo::generar_muros_laterales(
    MapaEditable& mapa, int cantidad_de_columnas, int cantidad_de_filas) {
    int fila_limite = cantidad_de_filas - 2;
    int columna_este = cantidad_de_columnas - 1;
    for (int fila = 2; fila < fila_limite; ++fila) {
        if (mapa.tiene_transicion_en_borde(Direccion::IZQUIERDA, fila)) {
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, 0, fila);
            mapa.borrar_en_capa(TipoCapa::FRENTE, 0, fila);
        } else {
            mapa.pintar_en_capa(
                TipoCapa::ESTRUCTURAS,
                0,
                fila,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_POSTE_OESTE,
                PropiedadDeCasilla::BLOQUEA);
            mapa.borrar_en_capa(TipoCapa::FRENTE, 0, fila);
        }

        if (mapa.tiene_transicion_en_borde(Direccion::DERECHA, fila)) {
            mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_este, fila);
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_este, fila);
        } else {
            mapa.pintar_en_capa(
                TipoCapa::ESTRUCTURAS,
                columna_este,
                fila,
                CatalogoDeEstampas::TILE_VALLA_PUEBLO_POSTE_ESTE,
                PropiedadDeCasilla::BLOQUEA);
            mapa.borrar_en_capa(TipoCapa::FRENTE, columna_este, fila);
        }
    }
}

void GeneradorPerimetroPueblo::generar(MapaEditable& mapa) const {
    int cantidad_de_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_de_filas = mapa.obtener_cantidad_de_filas();
    if (cantidad_de_filas >= 4) {
        generar_muro_norte(mapa, cantidad_de_columnas);
        generar_muro_sur(mapa, cantidad_de_columnas, cantidad_de_filas);
    }
    generar_muros_laterales(mapa, cantidad_de_columnas, cantidad_de_filas);
}
