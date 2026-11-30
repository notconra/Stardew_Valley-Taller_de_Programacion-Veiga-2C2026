#include "mapa_editable.h"

#include <map>
#include <stdexcept>
#include <unordered_set>
#include <utility>
#include <vector>

#include "perimetros/generador_de_perimetro.h"
#include "propiedad_de_casilla.h"

MapaEditable::MapaEditable(
    SectorActual sector_actual, int columnas_iniciales, int filas_iniciales, uint32_t id_tile_base,
    uint8_t propiedades_base)
    : sector(sector_actual),
      cantidad_de_columnas(columnas_iniciales),
      cantidad_de_filas(filas_iniciales),
      capas{
          CapaDelMapa(
              columnas_iniciales, filas_iniciales, CasillaDelMapa(id_tile_base, propiedades_base)),
          CapaDelMapa(
              columnas_iniciales, filas_iniciales, CasillaDelMapa(0, PropiedadDeCasilla::NINGUNA)),
          CapaDelMapa(
              columnas_iniciales, filas_iniciales, CasillaDelMapa(0, PropiedadDeCasilla::NINGUNA))},
      gestor_entidades(),
      gestor_estampas() {
    if (columnas_iniciales <= 0 || filas_iniciales <= 0) {
        throw std::invalid_argument("Las dimensiones del mapa deben ser positivas.");
    }
}

const CapaDelMapa& MapaEditable::obtener_capa(TipoCapa tipo) const {
    return capas.at(static_cast<size_t>(tipo));
}

CapaDelMapa& MapaEditable::obtener_capa_modificable(TipoCapa tipo) {
    return capas.at(static_cast<size_t>(tipo));
}

SectorActual MapaEditable::obtener_sector() const {
    return sector;
}

int MapaEditable::obtener_cantidad_de_columnas() const {
    return cantidad_de_columnas;
}

int MapaEditable::obtener_cantidad_de_filas() const {
    return cantidad_de_filas;
}

bool MapaEditable::esta_dentro(int columna, int fila) const {
    return (columna >= 0) && (columna < cantidad_de_columnas) && (fila >= 0) &&
           (fila < cantidad_de_filas);
}

bool MapaEditable::casilla_es_transitable(int columna, int fila) const {
    if (!esta_dentro(columna, fila)) {
        return false;
    }
    if (!obtener_capa(TipoCapa::SUELO).consultar_casilla(columna, fila).es_transitable()) {
        return false;
    }
    CasillaDelMapa casilla_estructura =
        obtener_capa(TipoCapa::ESTRUCTURAS).consultar_casilla(columna, fila);
    if (casilla_estructura.obtener_id_tile() > 0 && !casilla_estructura.es_transitable()) {
        return false;
    }
    CasillaDelMapa casilla_frente = obtener_capa(TipoCapa::FRENTE).consultar_casilla(columna, fila);
    return !casilla_frente.tiene_propiedad(PropiedadDeCasilla::BLOQUEA);
}

bool MapaEditable::es_pasillo_puerta_mercado(int columna, int fila) const {
    if (sector != SectorActual::MERCADO) {
        return false;
    }
    int columna_puerta = cantidad_de_columnas / 2;
    return columna == columna_puerta &&
           (fila == cantidad_de_filas - 2 || fila == cantidad_de_filas - 1);
}

CasillaDelMapa MapaEditable::obtener_casilla_en_capa(TipoCapa tipo, int columna, int fila) const {
    if (!esta_dentro(columna, fila)) {
        return CasillaDelMapa();
    }
    return obtener_capa(tipo).consultar_casilla(columna, fila);
}

void MapaEditable::pintar_en_capa(
    TipoCapa tipo, int columna, int fila, uint32_t id_tile, uint8_t propiedades) {
    if (!esta_dentro(columna, fila)) {
        return;
    }
    obtener_capa_modificable(tipo).pintar(columna, fila, id_tile, propiedades);
}

void MapaEditable::borrar_en_capa(TipoCapa tipo, int columna, int fila) {
    if (!esta_dentro(columna, fila)) {
        return;
    }
    obtener_capa_modificable(tipo).borrar(columna, fila);
}

void MapaEditable::pintar_zona(
    int columna_inicio, int fila_inicio, int ancho, int alto, uint32_t id_tile,
    uint8_t propiedades) {
    for (int fila = fila_inicio; fila < fila_inicio + alto; ++fila) {
        for (int columna = columna_inicio; columna < columna_inicio + ancho; ++columna) {
            pintar_en_capa(TipoCapa::SUELO, columna, fila, id_tile, propiedades);
        }
    }
}

void MapaEditable::limpiar_bordes_este_y_sur(
    uint32_t tile_relleno, uint8_t propiedades_relleno,
    const std::unordered_set<uint32_t>& tiles_suelo_a_restaurar) {
    if (cantidad_de_columnas <= 0 || cantidad_de_filas <= 0) {
        return;
    }

    int columna_este = cantidad_de_columnas - 1;
    for (int fila = 0; fila < cantidad_de_filas; ++fila) {
        uint32_t tile_suelo =
            obtener_casilla_en_capa(TipoCapa::SUELO, columna_este, fila).obtener_id_tile();
        if (tiles_suelo_a_restaurar.contains(tile_suelo)) {
            pintar_en_capa(TipoCapa::SUELO, columna_este, fila, tile_relleno, propiedades_relleno);
        }
        borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_este, fila);
        borrar_en_capa(TipoCapa::FRENTE, columna_este, fila);
    }

    int fila_sur_base = cantidad_de_filas - 1;
    for (int columna = 0; columna < cantidad_de_columnas; ++columna) {
        uint32_t tile_suelo =
            obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila_sur_base).obtener_id_tile();
        if (tiles_suelo_a_restaurar.contains(tile_suelo)) {
            pintar_en_capa(
                TipoCapa::SUELO,
                columna,
                fila_sur_base,
                tile_relleno,
                propiedades_relleno);
        }
        borrar_en_capa(TipoCapa::ESTRUCTURAS, columna, fila_sur_base);
        borrar_en_capa(TipoCapa::FRENTE, columna, fila_sur_base);
        if (cantidad_de_filas >= 2) {
            borrar_en_capa(TipoCapa::FRENTE, columna, cantidad_de_filas - 2);
        }
    }
}

void MapaEditable::redimensionar_sector(int nuevas_columnas, int nuevas_filas) {
    if (nuevas_columnas == cantidad_de_columnas && nuevas_filas == cantidad_de_filas) {
        return;
    }

    static const std::map<SectorActual, ConfiguracionRedimension> CONFIGURACIONES = {
        {SectorActual::GRANJA,
         {CatalogoDeTerrenos::obtener_tile_base(SectorActual::GRANJA),
          PropiedadDeCasilla::CULTIVABLE | PropiedadDeCasilla::DECORABLE |
              PropiedadDeCasilla::ADMITE_HIERBA,
          true,
          true,
          {CatalogoDeEstampas::TILE_PASTO_PERIMETRAL,
           CatalogoDeEstampas::TILE_PASTO_OSCURO_PERIMETRAL,
           CatalogoDeEstampas::TILE_BORDE_SUR_TIERRA_GRANJA}}},
        {SectorActual::PUEBLO,
         {CatalogoDeTerrenos::obtener_tile_base(SectorActual::PUEBLO),
          PropiedadDeCasilla::DECORABLE,
          true,
          true,
          {}}},
        {SectorActual::MERCADO,
         {CatalogoDeTerrenos::obtener_tile_base(SectorActual::MERCADO),
          PropiedadDeCasilla::DECORABLE,
          false,
          true,
          {}}},
        {SectorActual::CAVERNA, {0, PropiedadDeCasilla::BLOQUEA, false, false, {}}},
    };

    auto iterador = CONFIGURACIONES.find(sector);
    if (iterador == CONFIGURACIONES.end()) {
        return;
    }
    const ConfiguracionRedimension& configuracion = iterador->second;
    if (configuracion.limpiar_bordes) {
        limpiar_bordes_este_y_sur(
            configuracion.tile_relleno,
            configuracion.propiedades_relleno,
            configuracion.tiles_suelo_a_restaurar);
    }
    expandir(
        0,
        0,
        nuevas_columnas - cantidad_de_columnas,
        nuevas_filas - cantidad_de_filas,
        configuracion.tile_relleno,
        configuracion.propiedades_relleno);
    if (configuracion.regenerar_perimetro) {
        regenerar_perimetro();
    }
}

void MapaEditable::expandir(
    int agregar_izquierda, int agregar_arriba, int agregar_derecha, int agregar_abajo,
    uint32_t id_tile_relleno, uint8_t propiedades_relleno) {
    int nuevas_columnas = cantidad_de_columnas + agregar_izquierda + agregar_derecha;
    int nuevas_filas = cantidad_de_filas + agregar_arriba + agregar_abajo;
    if (nuevas_columnas <= 0 || nuevas_filas <= 0) {
        return;
    }

    std::array<CapaDelMapa, 3> nuevas_capas = capas;
    nuevas_capas[static_cast<size_t>(TipoCapa::SUELO)].desplazar_y_redimensionar(
        agregar_izquierda,
        agregar_arriba,
        agregar_derecha,
        agregar_abajo,
        CasillaDelMapa(id_tile_relleno, propiedades_relleno));
    nuevas_capas[static_cast<size_t>(TipoCapa::ESTRUCTURAS)].desplazar_y_redimensionar(
        agregar_izquierda,
        agregar_arriba,
        agregar_derecha,
        agregar_abajo,
        CasillaDelMapa(0, PropiedadDeCasilla::NINGUNA));
    nuevas_capas[static_cast<size_t>(TipoCapa::FRENTE)].desplazar_y_redimensionar(
        agregar_izquierda,
        agregar_arriba,
        agregar_derecha,
        agregar_abajo,
        CasillaDelMapa(0, PropiedadDeCasilla::NINGUNA));

    std::vector<EntidadDelMapa> entidades_conservadas = gestor_entidades.preparar_desplazamiento(
        cantidad_de_columnas,
        cantidad_de_filas,
        nuevas_columnas,
        nuevas_filas,
        agregar_izquierda,
        agregar_arriba);
    std::vector<EstampaUbicada> estampas_conservadas = gestor_estampas.preparar_desplazamiento(
        nuevas_columnas,
        nuevas_filas,
        agregar_izquierda,
        agregar_arriba);

    capas = std::move(nuevas_capas);
    cantidad_de_columnas = nuevas_columnas;
    cantidad_de_filas = nuevas_filas;
    gestor_entidades.reemplazar_entidades(std::move(entidades_conservadas));
    gestor_estampas.reemplazar_estampas(std::move(estampas_conservadas));
}

std::vector<uint32_t> MapaEditable::exportar_tiles_de_capa(TipoCapa tipo) const {
    return obtener_capa(tipo).exportar_tiles();
}

void MapaEditable::regenerar_perimetro() {
    GeneradorDePerimetro::generar_para_sector(*this);
}

bool MapaEditable::tiene_transicion_en_borde(Direccion borde, int indice) const {
    return gestor_entidades
        .tiene_transicion_en_borde(borde, indice, cantidad_de_columnas, cantidad_de_filas);
}

bool MapaEditable::estampa_puede_colocarse_en(
    const DefinicionEstampa& estampa, int columna_origen, int fila_origen) const {
    return gestor_estampas.puede_colocarse_en(*this, estampa, columna_origen, fila_origen);
}

bool MapaEditable::casilla_pertenece_a_estanque(int columna, int fila) const {
    return gestor_estampas.casilla_pertenece_a_estanque(*this, columna, fila);
}

const EstampaUbicada* MapaEditable::buscar_estampa_en_casilla(int columna, int fila) const {
    return gestor_estampas.buscar_en_casilla(*this, columna, fila);
}

bool MapaEditable::retirar_estampa_en_casilla(
    int columna, int fila, uint32_t tile_base, uint8_t propiedades_base) {
    return gestor_estampas.retirar_en_casilla(*this, columna, fila, tile_base, propiedades_base);
}

void MapaEditable::estampar(const DefinicionEstampa& estampa, int columna_origen, int fila_origen) {
    gestor_estampas.estampar(*this, estampa, columna_origen, fila_origen);
}

void MapaEditable::calcular_interaccion_puesto(
    int columna, int fila, Direccion orientacion, int& columna_interaccion, int& fila_interaccion,
    int& columna_atencion, int& fila_atencion) const {
    GestorDeEntidades::calcular_interaccion_puesto(
        *this,
        columna,
        fila,
        orientacion,
        columna_interaccion,
        fila_interaccion,
        columna_atencion,
        fila_atencion);
}

uint32_t MapaEditable::ubicar_entidad(
    TipoEntidad tipo, int columna, int fila, int ancho, int alto, Direccion orientacion) {
    return gestor_entidades.ubicar(*this, tipo, columna, fila, ancho, alto, orientacion);
}

bool MapaEditable::mover_entidad(uint32_t identificador, int nueva_columna, int nueva_fila) {
    return gestor_entidades.mover(*this, identificador, nueva_columna, nueva_fila);
}

bool MapaEditable::retirar_entidad(uint32_t identificador) {
    return gestor_entidades.retirar(*this, identificador);
}

bool MapaEditable::es_transicion_de_borde(TipoEntidad tipo) {
    return GestorDeEntidades::es_transicion_de_borde(tipo);
}

bool MapaEditable::ajustar_posicion_transicion_borde(
    int columna_entrada, int fila_entrada, int& columna_salida, int& fila_salida, int& ancho_salida,
    int& alto_salida) const {
    return GestorDeEntidades::ajustar_posicion_transicion_borde(
        cantidad_de_columnas,
        cantidad_de_filas,
        columna_entrada,
        fila_entrada,
        columna_salida,
        fila_salida,
        ancho_salida,
        alto_salida);
}

bool MapaEditable::entidad_puede_ubicarse_en(
    TipoEntidad tipo, int columna, int fila, int ancho, int alto,
    uint32_t identificador_a_ignorar) const {
    return gestor_entidades
        .puede_ubicarse_en(*this, tipo, columna, fila, ancho, alto, identificador_a_ignorar);
}

EntidadDelMapa* MapaEditable::buscar_entidad_en_casilla(int columna, int fila) {
    return gestor_entidades.buscar_en_casilla(columna, fila);
}

const EntidadDelMapa* MapaEditable::buscar_entidad_en_casilla(int columna, int fila) const {
    return gestor_entidades.buscar_en_casilla(columna, fila);
}

EntidadDelMapa* MapaEditable::buscar_entidad_por_identificador(uint32_t identificador) {
    return gestor_entidades.buscar_por_id(identificador);
}

std::vector<EntidadDelMapa> MapaEditable::listar_entidades_por_tipo(TipoEntidad tipo) const {
    return gestor_entidades.listar_por_tipo(tipo);
}

const std::vector<EntidadDelMapa>& MapaEditable::listar_todas_las_entidades() const {
    return gestor_entidades.listar_todas();
}

const std::vector<EstampaUbicada>& MapaEditable::listar_estampas_ubicadas() const {
    return gestor_estampas.listar_todas();
}

void MapaEditable::vaciar_entidades() {
    gestor_entidades.vaciar();
}
