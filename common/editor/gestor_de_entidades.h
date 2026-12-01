#ifndef GESTOR_DE_ENTIDADES_H
#define GESTOR_DE_ENTIDADES_H

#include <cstdint>
#include <vector>

#include "catalogo_de_terrenos.h"
#include "entidad_del_mapa.h"
#include "tipo_entidad.h"

class MapaEditable;

class GestorDeEntidades {
private:
    std::vector<EntidadDelMapa> entidades;
    uint32_t proximo_id_entidad;

    int buscar_indice(uint32_t id_entidad) const;
    static void actualizar_punto_de_atencion(const MapaEditable& mapa, EntidadDelMapa& entidad);
    static bool requiere_regenerar_perimetro(TipoEntidad tipo, SectorActual sector);
    void intercambiar_puestos(
        const MapaEditable& mapa, EntidadDelMapa& origen, EntidadDelMapa& destino);

public:
    GestorDeEntidades();

    static bool es_puesto_comerciante(TipoEntidad tipo);
    static bool es_transicion_de_borde(TipoEntidad tipo);
    static bool ajustar_posicion_transicion_borde(
        int cols, int filas, int col_entrada, int fila_entrada, int& col_salida, int& fila_salida,
        int& ancho_salida, int& alto_salida);
    static void calcular_interaccion_puesto(
        const MapaEditable& mapa, int columna, int fila, Direccion orientacion,
        int& col_interaccion, int& fila_interaccion, int& col_atencion, int& fila_atencion);

    bool puede_ubicarse_en(
        const MapaEditable& mapa, TipoEntidad tipo, int columna, int fila, int ancho, int alto,
        uint32_t id_a_ignorar) const;
    uint32_t ubicar(
        MapaEditable& mapa, TipoEntidad tipo, int columna, int fila, int ancho, int alto,
        Direccion orientacion);
    bool mover(MapaEditable& mapa, uint32_t id_entidad, int nueva_columna, int nueva_fila);
    bool retirar(MapaEditable& mapa, uint32_t id_entidad);

    EntidadDelMapa* buscar_por_id(uint32_t id_entidad);
    EntidadDelMapa* buscar_en_casilla(int columna, int fila);
    const EntidadDelMapa* buscar_en_casilla(int columna, int fila) const;

    std::vector<EntidadDelMapa> listar_por_tipo(TipoEntidad tipo) const;
    const std::vector<EntidadDelMapa>& listar_todas() const;
    void vaciar();

    bool tiene_transicion_en_borde(
        Direccion borde, int indice, int total_columnas, int total_filas) const;

    std::vector<EntidadDelMapa> preparar_desplazamiento(
        int ancho_anterior, int alto_anterior, int nuevas_columnas, int nuevas_filas,
        int agregar_izquierda, int agregar_arriba) const;
    void reemplazar_entidades(std::vector<EntidadDelMapa> nuevas_entidades);
};

#endif  // GESTOR_DE_ENTIDADES_H
