#include "mapa_editable.h"

#include <map>
#include <stdexcept>
#include <unordered_set>
#include <utility>
#include <vector>

#include "perimetros/generador_de_perimetro.h"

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
      entidades(),
      proximo_identificador_de_entidad(1),
      estampas_ubicadas() {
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

int MapaEditable::buscar_indice_de_entidad(uint32_t identificador) const {
    size_t indice = 0;
    int indice_encontrado = -1;
    while (indice < entidades.size() && indice_encontrado == -1) {
        if (entidades[indice].obtener_identificador() == identificador) {
            indice_encontrado = static_cast<int>(indice);
        } else {
            indice++;
        }
    }
    return indice_encontrado;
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
    bool suelo_transitable =
        obtener_capa(TipoCapa::SUELO).consultar_casilla(columna, fila).es_transitable();
    if (!suelo_transitable) {
        return false;
    }
    CasillaDelMapa casilla_estructura =
        obtener_capa(TipoCapa::ESTRUCTURAS).consultar_casilla(columna, fila);
    if (casilla_estructura.obtener_id_tile() > 0 && !casilla_estructura.es_transitable()) {
        return false;
    }
    CasillaDelMapa casilla_frente = obtener_capa(TipoCapa::FRENTE).consultar_casilla(columna, fila);
    if (casilla_frente.tiene_propiedad(PropiedadDeCasilla::BLOQUEA)) {
        return false;
    }
    return true;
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
    int fila_actual = fila_inicio;
    while (fila_actual < fila_inicio + alto) {
        int columna_actual = columna_inicio;
        while (columna_actual < columna_inicio + ancho) {
            pintar_en_capa(TipoCapa::SUELO, columna_actual, fila_actual, id_tile, propiedades);
            columna_actual++;
        }
        fila_actual++;
    }
}

uint32_t MapaEditable::ubicar_entidad(
    TipoEntidad tipo, int columna, int fila, int ancho, int alto, Direccion orientacion) {
    int columna_final = columna;
    int fila_final = fila;
    int ancho_final = ancho;
    int alto_final = alto;
    if (es_transicion_de_borde(tipo)) {
        int columna_ajustada = 0;
        int fila_ajustada = 0;
        int ancho_ajustado = 0;
        int alto_ajustado = 0;
        if (ajustar_posicion_transicion_borde(
                columna,
                fila,
                columna_ajustada,
                fila_ajustada,
                ancho_ajustado,
                alto_ajustado)) {
            columna_final = columna_ajustada;
            fila_final = fila_ajustada;
            ancho_final = ancho_ajustado;
            alto_final = alto_ajustado;
        }
    }

    uint32_t nuevo_identificador = proximo_identificador_de_entidad;
    proximo_identificador_de_entidad++;
    entidades.emplace_back(
        nuevo_identificador,
        tipo,
        columna_final,
        fila_final,
        ancho_final,
        alto_final,
        orientacion);
    bool es_puesto_mercado =
        (tipo == TipoEntidad::PUESTO_MARNIE || tipo == TipoEntidad::PUESTO_CLINT ||
         tipo == TipoEntidad::PUESTO_PIERRE || tipo == TipoEntidad::PUESTO_ROBIN);
    if (es_puesto_mercado) {
        int columna_interaccion = 0;
        int fila_interaccion = 0;
        int columna_atencion = 0;
        int fila_atencion = 0;
        calcular_interaccion_puesto(
            columna_final,
            fila_final,
            orientacion,
            columna_interaccion,
            fila_interaccion,
            columna_atencion,
            fila_atencion);
        entidades.back().configurar_punto_de_atencion(columna_atencion, fila_atencion);
    }
    if ((tipo == TipoEntidad::TRANSICION_PUEBLO && sector == SectorActual::GRANJA) ||
        (tipo == TipoEntidad::TRANSICION_GRANJA && sector == SectorActual::PUEBLO)) {
        regenerar_perimetro();
    }
    return nuevo_identificador;
}

bool MapaEditable::es_transicion_de_borde(TipoEntidad tipo) {
    return tipo == TipoEntidad::TRANSICION_PUEBLO || tipo == TipoEntidad::TRANSICION_GRANJA;
}

bool MapaEditable::ajustar_posicion_transicion_borde(
    int columna_entrada, int fila_entrada, int& columna_salida, int& fila_salida, int& ancho_salida,
    int& alto_salida) const {
    if (cantidad_de_columnas < 4 || cantidad_de_filas < 6) {
        return false;
    }
    if ((columna_entrada == 0 || columna_entrada == cantidad_de_columnas - 1) &&
        fila_entrada >= ALTO_VALLA_NORTE_CASILLAS && fila_entrada <= cantidad_de_filas - 4) {
        columna_salida = columna_entrada;
        fila_salida = fila_entrada;
        ancho_salida = 1;
        alto_salida = 2;
        return true;
    }
    if (((fila_entrada >= 0 && fila_entrada <= 1) ||
         (fila_entrada >= cantidad_de_filas - 2 && fila_entrada <= cantidad_de_filas - 1)) &&
        columna_entrada >= 1 && columna_entrada <= cantidad_de_columnas - 3) {
        columna_salida = columna_entrada;
        fila_salida = (fila_entrada <= 1) ? 0 : (cantidad_de_filas - 1);
        ancho_salida = 2;
        alto_salida = 1;
        return true;
    }
    return false;
}

bool MapaEditable::entidad_puede_ubicarse_en(
    TipoEntidad tipo, int columna, int fila, int ancho, int alto,
    uint32_t identificador_a_ignorar) const {
    bool es_entidad_perimetral = es_transicion_de_borde(tipo);
    bool es_entrada_caverna_norte = (tipo == TipoEntidad::ENTRADA_CAVERNA);
    int columna_objetivo = columna;
    int fila_objetivo = fila;
    int ancho_objetivo = ancho;
    int alto_objetivo = alto;
    if (es_entidad_perimetral) {
        if (!ajustar_posicion_transicion_borde(
                columna,
                fila,
                columna_objetivo,
                fila_objetivo,
                ancho_objetivo,
                alto_objetivo)) {
            return false;
        }
    } else if (es_entrada_caverna_norte) {
        if (fila_objetivo != 0 || columna_objetivo < 1 ||
            columna_objetivo + ancho_objetivo > cantidad_de_columnas - 1) {
            return false;
        }
    }

    bool dentro_horizontal =
        (columna_objetivo >= 0) && (columna_objetivo + ancho_objetivo <= cantidad_de_columnas);
    bool dentro_vertical =
        (fila_objetivo >= 0) && (fila_objetivo + alto_objetivo <= cantidad_de_filas);
    if (!dentro_horizontal || !dentro_vertical) {
        return false;
    }

    bool es_puesto_mercado =
        (tipo == TipoEntidad::PUESTO_MARNIE || tipo == TipoEntidad::PUESTO_CLINT ||
         tipo == TipoEntidad::PUESTO_PIERRE || tipo == TipoEntidad::PUESTO_ROBIN);

    size_t indice_entidad = 0;
    bool ya_existe = false;
    while (indice_entidad < entidades.size() && !ya_existe) {
        if (entidades[indice_entidad].obtener_identificador() != identificador_a_ignorar &&
            entidades[indice_entidad].obtener_tipo() == tipo) {
            ya_existe = true;
        } else {
            indice_entidad++;
        }
    }
    if (ya_existe) {
        return false;
    }

    bool casillas_validas = true;
    int fila_actual = fila_objetivo;
    while (fila_actual < fila_objetivo + alto_objetivo && casillas_validas) {
        int columna_actual = columna_objetivo;
        while (columna_actual < columna_objetivo + ancho_objetivo && casillas_validas) {
            int columna_puerta = cantidad_de_columnas / 2;
            bool es_pasillo_puerta_mercado =
                (sector == SectorActual::MERCADO && columna_actual == columna_puerta &&
                 (fila_actual == cantidad_de_filas - 2 || fila_actual == cantidad_de_filas - 1));
            if (es_pasillo_puerta_mercado) {
                casillas_validas = false;
            } else if (
                !es_entidad_perimetral && !es_entrada_caverna_norte && !es_puesto_mercado &&
                !casilla_es_transitable(columna_actual, fila_actual)) {
                casillas_validas = false;
            } else {
                columna_actual++;
            }
        }
        if (casillas_validas) {
            fila_actual++;
        }
    }
    if (!casillas_validas) {
        return false;
    }

    EntidadDelMapa
        entidad_temporal(0, tipo, columna_objetivo, fila_objetivo, ancho_objetivo, alto_objetivo);
    bool hay_superposicion = false;
    size_t indice = 0;
    while (indice < entidades.size() && !hay_superposicion) {
        if (entidades[indice].obtener_identificador() != identificador_a_ignorar) {
            if (entidades[indice].se_superpone_con(entidad_temporal)) {
                hay_superposicion = true;
            } else {
                indice++;
            }
        } else {
            indice++;
        }
    }
    return !hay_superposicion;
}

bool MapaEditable::deslizar_entidad(uint32_t identificador, int nueva_columna, int nueva_fila) {
    int indice = buscar_indice_de_entidad(identificador);
    if (indice < 0) {
        return false;
    }
    size_t posicion = static_cast<size_t>(indice);
    int ancho = 0;
    int alto = 0;
    entidades[posicion].consultar_dimensiones(ancho, alto);
    TipoEntidad tipo = entidades[posicion].obtener_tipo();
    bool es_puesto_mercado =
        (tipo == TipoEntidad::PUESTO_MARNIE || tipo == TipoEntidad::PUESTO_CLINT ||
         tipo == TipoEntidad::PUESTO_PIERRE || tipo == TipoEntidad::PUESTO_ROBIN);

    EntidadDelMapa* otra_entidad = buscar_entidad_en_casilla(nueva_columna, nueva_fila);
    bool es_intercambio = false;
    if (otra_entidad != nullptr && otra_entidad->obtener_identificador() != identificador) {
        TipoEntidad tipo_otro = otra_entidad->obtener_tipo();
        bool otro_es_puesto =
            (tipo_otro == TipoEntidad::PUESTO_MARNIE || tipo_otro == TipoEntidad::PUESTO_CLINT ||
             tipo_otro == TipoEntidad::PUESTO_PIERRE || tipo_otro == TipoEntidad::PUESTO_ROBIN);
        if (es_puesto_mercado && otro_es_puesto) {
            es_intercambio = true;
        }
    }

    if (es_intercambio && otra_entidad != nullptr) {
        int columna_vieja = 0;
        int fila_vieja = 0;
        entidades[posicion].consultar_origen(columna_vieja, fila_vieja);
        Direccion orientacion_vieja = entidades[posicion].obtener_orientacion();
        Direccion orientacion_otra = otra_entidad->obtener_orientacion();

        entidades[posicion].trasladar_a(nueva_columna, nueva_fila);
        entidades[posicion].establecer_orientacion(orientacion_otra);

        otra_entidad->trasladar_a(columna_vieja, fila_vieja);
        otra_entidad->establecer_orientacion(orientacion_vieja);

        int columna_interaccion = 0;
        int fila_interaccion = 0;
        int columna_atencion = 0;
        int fila_atencion = 0;
        calcular_interaccion_puesto(
            nueva_columna,
            nueva_fila,
            orientacion_otra,
            columna_interaccion,
            fila_interaccion,
            columna_atencion,
            fila_atencion);
        entidades[posicion].configurar_punto_de_atencion(columna_atencion, fila_atencion);

        calcular_interaccion_puesto(
            columna_vieja,
            fila_vieja,
            orientacion_vieja,
            columna_interaccion,
            fila_interaccion,
            columna_atencion,
            fila_atencion);
        otra_entidad->configurar_punto_de_atencion(columna_atencion, fila_atencion);
        return true;
    }

    int columna_final = nueva_columna;
    int fila_final = nueva_fila;
    int ancho_final = ancho;
    int alto_final = alto;
    if (es_transicion_de_borde(tipo)) {
        if (!ajustar_posicion_transicion_borde(
                nueva_columna,
                nueva_fila,
                columna_final,
                fila_final,
                ancho_final,
                alto_final)) {
            return false;
        }
    } else if (tipo == TipoEntidad::ENTRADA_CAVERNA) {
        fila_final = 0;
    }

    if (!entidad_puede_ubicarse_en(
            tipo,
            columna_final,
            fila_final,
            ancho_final,
            alto_final,
            identificador)) {
        return false;
    }
    entidades[posicion].trasladar_a(columna_final, fila_final);
    if (es_transicion_de_borde(tipo)) {
        entidades[posicion].redimensionar(ancho_final, alto_final);
    }
    if (es_puesto_mercado) {
        int columna_interaccion = 0;
        int fila_interaccion = 0;
        int columna_atencion = 0;
        int fila_atencion = 0;
        calcular_interaccion_puesto(
            nueva_columna,
            nueva_fila,
            entidades[posicion].obtener_orientacion(),
            columna_interaccion,
            fila_interaccion,
            columna_atencion,
            fila_atencion);
        entidades[posicion].configurar_punto_de_atencion(columna_atencion, fila_atencion);
    }
    if ((tipo == TipoEntidad::TRANSICION_PUEBLO && sector == SectorActual::GRANJA) ||
        (tipo == TipoEntidad::TRANSICION_GRANJA && sector == SectorActual::PUEBLO)) {
        regenerar_perimetro();
    }
    return true;
}

bool MapaEditable::retirar_entidad(uint32_t identificador) {
    int indice = buscar_indice_de_entidad(identificador);
    if (indice < 0) {
        return false;
    }
    TipoEntidad tipo = entidades[static_cast<size_t>(indice)].obtener_tipo();
    entidades.erase(entidades.begin() + indice);
    if ((tipo == TipoEntidad::TRANSICION_PUEBLO && sector == SectorActual::GRANJA) ||
        (tipo == TipoEntidad::TRANSICION_GRANJA && sector == SectorActual::PUEBLO)) {
        regenerar_perimetro();
    }
    return true;
}

EntidadDelMapa* MapaEditable::buscar_entidad_por_identificador(uint32_t identificador) {
    int indice = buscar_indice_de_entidad(identificador);
    if (indice < 0) {
        return nullptr;
    }
    return &entidades[static_cast<size_t>(indice)];
}

EntidadDelMapa* MapaEditable::buscar_entidad_en_casilla(int columna, int fila) {
    size_t indice = 0;
    EntidadDelMapa* entidad_encontrada = nullptr;
    while (indice < entidades.size() && entidad_encontrada == nullptr) {
        if (entidades[indice].ocupa_casilla(columna, fila)) {
            entidad_encontrada = &entidades[indice];
        } else {
            indice++;
        }
    }
    return entidad_encontrada;
}

const EntidadDelMapa* MapaEditable::buscar_entidad_en_casilla(int columna, int fila) const {
    size_t indice = 0;
    auto* entidad_encontrada = static_cast<const EntidadDelMapa*>(nullptr);
    while (indice < entidades.size() && entidad_encontrada == nullptr) {
        if (entidades[indice].ocupa_casilla(columna, fila)) {
            entidad_encontrada = &entidades[indice];
        } else {
            indice++;
        }
    }
    return entidad_encontrada;
}

std::vector<EntidadDelMapa> MapaEditable::listar_entidades_por_tipo(TipoEntidad tipo) const {
    std::vector<EntidadDelMapa> filtradas;
    size_t indice = 0;
    while (indice < entidades.size()) {
        if (entidades[indice].obtener_tipo() == tipo) {
            filtradas.push_back(entidades[indice]);
        }
        indice++;
    }
    return filtradas;
}

const std::vector<EntidadDelMapa>& MapaEditable::listar_todas_las_entidades() const {
    return entidades;
}

const std::vector<EstampaUbicada>& MapaEditable::listar_estampas_ubicadas() const {
    return estampas_ubicadas;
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

void MapaEditable::redimensionar(
    int nuevas_columnas, int nuevas_filas, uint32_t id_tile_relleno, uint8_t propiedades_relleno) {
    expandir(
        0,
        0,
        nuevas_columnas - cantidad_de_columnas,
        nuevas_filas - cantidad_de_filas,
        id_tile_relleno,
        propiedades_relleno);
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
    redimensionar(
        nuevas_columnas,
        nuevas_filas,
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

    int ancho_anterior = cantidad_de_columnas;
    int alto_anterior = cantidad_de_filas;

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

    std::vector<EntidadDelMapa> entidades_conservadas;
    entidades_conservadas.reserve(entidades.size());
    size_t indice = 0;
    while (indice < entidades.size()) {
        EntidadDelMapa entidad_copia = entidades[indice];
        int columna_origen = 0;
        int fila_origen = 0;
        int ancho_entidad = 0;
        int alto_entidad = 0;
        entidad_copia.consultar_origen(columna_origen, fila_origen);
        entidad_copia.consultar_dimensiones(ancho_entidad, alto_entidad);
        int nueva_columna = columna_origen + agregar_izquierda;
        int nueva_fila = fila_origen + agregar_arriba;
        if (agregar_izquierda == 0 && agregar_arriba == 0 &&
            es_transicion_de_borde(entidad_copia.obtener_tipo())) {
            if (columna_origen == ancho_anterior - 1 && ancho_entidad == 1) {
                nueva_columna = nuevas_columnas - 1;
            }
            if (fila_origen == alto_anterior - 1 && alto_entidad == 1) {
                nueva_fila = nuevas_filas - 1;
            }
        }
        entidad_copia.trasladar_a(nueva_columna, nueva_fila);
        if (entidad_copia.esta_contenida_en_rectangulo(0, 0, nuevas_columnas, nuevas_filas)) {
            entidades_conservadas.push_back(std::move(entidad_copia));
        }
        indice++;
    }

    std::vector<EstampaUbicada> estampas_conservadas;
    estampas_conservadas.reserve(estampas_ubicadas.size());
    size_t indice_estampa = 0;
    while (indice_estampa < estampas_ubicadas.size()) {
        EstampaUbicada estampa = estampas_ubicadas[indice_estampa];
        estampa.columna = estampa.columna + agregar_izquierda;
        estampa.fila = estampa.fila + agregar_arriba;
        if (estampa.columna >= 0 && estampa.fila >= 0 &&
            estampa.columna + estampa.ancho <= nuevas_columnas &&
            estampa.fila + estampa.alto <= nuevas_filas) {
            estampas_conservadas.push_back(estampa);
        }
        indice_estampa++;
    }

    capas = std::move(nuevas_capas);
    cantidad_de_columnas = nuevas_columnas;
    cantidad_de_filas = nuevas_filas;
    entidades = std::move(entidades_conservadas);
    estampas_ubicadas = std::move(estampas_conservadas);
}

void MapaEditable::vaciar_entidades() {
    entidades.clear();
}

std::vector<uint32_t> MapaEditable::exportar_tiles_de_capa(TipoCapa tipo) const {
    return obtener_capa(tipo).exportar_tiles();
}

bool MapaEditable::estampa_puede_colocarse_en(
    const DefinicionEstampa& estampa, int columna_origen, int fila_origen) const {
    if (estampa.ancho_casillas <= 0 || estampa.alto_casillas <= 0) {
        return false;
    }
    if (columna_origen < 0 || fila_origen < 0) {
        return false;
    }
    if (columna_origen + estampa.ancho_casillas > cantidad_de_columnas ||
        fila_origen + estampa.alto_casillas > cantidad_de_filas) {
        return false;
    }

    int columna_puerta = cantidad_de_columnas / 2;
    size_t indice_casilla = 0;
    bool casillas_validas = true;
    while (indice_casilla < estampa.casillas.size() && casillas_validas) {
        int columna_actual =
            columna_origen + estampa.casillas[indice_casilla].desplazamiento_columna;
        int fila_actual = fila_origen + estampa.casillas[indice_casilla].desplazamiento_fila;
        TipoCapa capa_casilla = estampa.casillas[indice_casilla].capa;

        bool es_pasillo_puerta_mercado =
            (sector == SectorActual::MERCADO && columna_actual == columna_puerta &&
             (fila_actual == cantidad_de_filas - 2 || fila_actual == cantidad_de_filas - 1));

        bool fuera_de_margen =
            (columna_actual < 1 || columna_actual >= cantidad_de_columnas - 1 || fila_actual < 1 ||
             fila_actual >= cantidad_de_filas - 1);

        if (fuera_de_margen) {
            casillas_validas = false;
        } else if (es_pasillo_puerta_mercado) {
            casillas_validas = false;
        } else if (
            capa_casilla == TipoCapa::ESTRUCTURAS &&
            obtener_capa(TipoCapa::ESTRUCTURAS)
                    .consultar_casilla(columna_actual, fila_actual)
                    .obtener_id_tile() > 0) {
            casillas_validas = false;
        } else if (
            capa_casilla == TipoCapa::FRENTE &&
            obtener_capa(TipoCapa::FRENTE)
                    .consultar_casilla(columna_actual, fila_actual)
                    .obtener_id_tile() > 0) {
            casillas_validas = false;
        } else if (
            capa_casilla == TipoCapa::ESTRUCTURAS &&
            obtener_capa(TipoCapa::SUELO)
                .consultar_casilla(columna_actual, fila_actual)
                .tiene_propiedad(PropiedadDeCasilla::BLOQUEA)) {
            casillas_validas = false;
        } else if (
            capa_casilla == TipoCapa::ESTRUCTURAS &&
            obtener_capa(TipoCapa::SUELO)
                    .consultar_casilla(columna_actual, fila_actual)
                    .obtener_id_tile() == CatalogoDeEstampas::TILE_PASTO_PERIMETRAL) {
            casillas_validas = false;
        } else if (
            capa_casilla == TipoCapa::ESTRUCTURAS &&
            buscar_entidad_en_casilla(columna_actual, fila_actual) != nullptr) {
            const EntidadDelMapa* entidad_encontrada =
                buscar_entidad_en_casilla(columna_actual, fila_actual);
            TipoEntidad tipo_encontrado = entidad_encontrada->obtener_tipo();
            bool es_puesto_mercado =
                (tipo_encontrado == TipoEntidad::PUESTO_MARNIE ||
                 tipo_encontrado == TipoEntidad::PUESTO_CLINT ||
                 tipo_encontrado == TipoEntidad::PUESTO_PIERRE ||
                 tipo_encontrado == TipoEntidad::PUESTO_ROBIN);
            if (!es_puesto_mercado) {
                casillas_validas = false;
            } else {
                indice_casilla++;
            }
        } else if (casilla_pertenece_a_estanque(columna_actual, fila_actual)) {
            casillas_validas = false;
        } else {
            indice_casilla++;
        }
    }
    return casillas_validas;
}

bool MapaEditable::casilla_pertenece_a_estanque(int columna, int fila) const {
    if (!esta_dentro(columna, fila)) {
        return false;
    }
    size_t indice = 0;
    bool encontrado = false;
    while (indice < estampas_ubicadas.size() && !encontrado) {
        const auto& estampa = estampas_ubicadas[indice];
        if (estampa.tipo == TipoEstampa::ESTANQUE_NATURAL && columna >= estampa.columna &&
            columna < estampa.columna + estampa.ancho && fila >= estampa.fila &&
            fila < estampa.fila + estampa.alto) {
            encontrado = true;
        } else {
            indice++;
        }
    }
    if (encontrado) {
        return true;
    }
    uint32_t id_suelo =
        obtener_capa(TipoCapa::SUELO).consultar_casilla(columna, fila).obtener_id_tile();
    return CatalogoDeEstampas::es_tile_de_estanque(id_suelo);
}

const EstampaUbicada* MapaEditable::buscar_estampa_en_casilla(int columna, int fila) const {
    if (!esta_dentro(columna, fila)) {
        return nullptr;
    }
    int indice = static_cast<int>(estampas_ubicadas.size()) - 1;
    auto* estampa_encontrada = static_cast<const EstampaUbicada*>(nullptr);
    while (indice >= 0 && estampa_encontrada == nullptr) {
        if (columna >= estampas_ubicadas[static_cast<size_t>(indice)].columna &&
            columna < estampas_ubicadas[static_cast<size_t>(indice)].columna +
                          estampas_ubicadas[static_cast<size_t>(indice)].ancho &&
            fila >= estampas_ubicadas[static_cast<size_t>(indice)].fila &&
            fila < estampas_ubicadas[static_cast<size_t>(indice)].fila +
                       estampas_ubicadas[static_cast<size_t>(indice)].alto) {
            estampa_encontrada = &estampas_ubicadas[static_cast<size_t>(indice)];
        } else {
            indice--;
        }
    }
    return estampa_encontrada;
}

bool MapaEditable::retirar_estanque_en_casilla(
    int columna, int fila, uint32_t tile_base, uint8_t propiedades_base) {
    if (!esta_dentro(columna, fila)) {
        return false;
    }

    int indice_encontrado = -1;
    int indice = static_cast<int>(estampas_ubicadas.size()) - 1;
    while (indice >= 0 && indice_encontrado < 0) {
        auto& estampa = estampas_ubicadas[static_cast<size_t>(indice)];
        if (columna >= estampa.columna && columna < estampa.columna + estampa.ancho &&
            fila >= estampa.fila && fila < estampa.fila + estampa.alto) {
            indice_encontrado = indice;
        } else {
            indice--;
        }
    }

    if (indice_encontrado >= 0) {
        EstampaUbicada estampa_a_retirar =
            estampas_ubicadas[static_cast<size_t>(indice_encontrado)];
        if (CatalogoDeEstampas::es_estampa_decorativa(estampa_a_retirar.tipo)) {
            auto& definicion_estampa = CatalogoDeEstampas::obtener_estampa(estampa_a_retirar.tipo);
            size_t indice_casilla = 0;
            while (indice_casilla < definicion_estampa.casillas.size()) {
                auto& casilla = definicion_estampa.casillas[indice_casilla];
                int columna_destino = estampa_a_retirar.columna + casilla.desplazamiento_columna;
                int fila_destino = estampa_a_retirar.fila + casilla.desplazamiento_fila;
                if (esta_dentro(columna_destino, fila_destino)) {
                    borrar_en_capa(casilla.capa, columna_destino, fila_destino);
                }
                indice_casilla++;
            }
        } else {
            int fila_actual = estampa_a_retirar.fila;
            while (fila_actual < estampa_a_retirar.fila + estampa_a_retirar.alto) {
                int columna_actual = estampa_a_retirar.columna;
                while (columna_actual < estampa_a_retirar.columna + estampa_a_retirar.ancho) {
                    if (esta_dentro(columna_actual, fila_actual)) {
                        pintar_en_capa(
                            TipoCapa::SUELO,
                            columna_actual,
                            fila_actual,
                            tile_base,
                            propiedades_base);
                        borrar_en_capa(TipoCapa::ESTRUCTURAS, columna_actual, fila_actual);
                        borrar_en_capa(TipoCapa::FRENTE, columna_actual, fila_actual);
                    }
                    columna_actual++;
                }
                fila_actual++;
            }
        }
        estampas_ubicadas.erase(estampas_ubicadas.begin() + indice_encontrado);
        return true;
    }

    uint32_t tile_clic =
        obtener_capa(TipoCapa::SUELO).consultar_casilla(columna, fila).obtener_id_tile();
    if (!CatalogoDeEstampas::es_tile_de_estanque(tile_clic)) {
        return false;
    }

    std::vector<std::vector<bool>> visitados(
        cantidad_de_filas,
        std::vector<bool>(cantidad_de_columnas, false));
    std::vector<std::pair<int, int>> cola;
    cola.push_back({columna, fila});
    visitados[fila][columna] = true;
    size_t indice_cola = 0;

    int desplazamientos_x[4] = {0, 0, 1, -1};
    int desplazamientos_y[4] = {1, -1, 0, 0};

    while (indice_cola < cola.size()) {
        int actual_x = cola[indice_cola].first;
        int actual_y = cola[indice_cola].second;
        indice_cola++;

        pintar_en_capa(TipoCapa::SUELO, actual_x, actual_y, tile_base, propiedades_base);
        borrar_en_capa(TipoCapa::ESTRUCTURAS, actual_x, actual_y);
        borrar_en_capa(TipoCapa::FRENTE, actual_x, actual_y);

        int vecino = 0;
        while (vecino < 4) {
            int vecino_x = actual_x + desplazamientos_x[vecino];
            int vecino_y = actual_y + desplazamientos_y[vecino];
            if (esta_dentro(vecino_x, vecino_y) && !visitados[vecino_y][vecino_x]) {
                uint32_t tile_vecino = obtener_capa(TipoCapa::SUELO)
                                           .consultar_casilla(vecino_x, vecino_y)
                                           .obtener_id_tile();
                if (CatalogoDeEstampas::es_tile_de_estanque(tile_vecino)) {
                    visitados[vecino_y][vecino_x] = true;
                    cola.push_back({vecino_x, vecino_y});
                }
            }
            vecino++;
        }
    }
    return true;
}

void MapaEditable::estampar(const DefinicionEstampa& estampa, int columna_origen, int fila_origen) {
    if (!estampa_puede_colocarse_en(estampa, columna_origen, fila_origen)) {
        return;
    }

    EstampaUbicada nueva_estampa{
        estampa.tipo,
        columna_origen,
        fila_origen,
        estampa.ancho_casillas,
        estampa.alto_casillas};
    estampas_ubicadas.push_back(nueva_estampa);

    size_t indice = 0;
    while (indice < estampa.casillas.size()) {
        const CasillaEstampa& casilla = estampa.casillas[indice];
        int columna_destino = columna_origen + casilla.desplazamiento_columna;
        int fila_destino = fila_origen + casilla.desplazamiento_fila;
        if (esta_dentro(columna_destino, fila_destino)) {
            pintar_en_capa(
                casilla.capa,
                columna_destino,
                fila_destino,
                casilla.id_tile,
                casilla.propiedades);
        }
        indice++;
    }
}

bool MapaEditable::columna_ocupada_por_transicion_norte(int columna) const {
    size_t indice = 0;
    bool ocupada = false;
    while (indice < entidades.size() && !ocupada) {
        TipoEntidad tipo = entidades[indice].obtener_tipo();
        if (tipo == TipoEntidad::TRANSICION_PUEBLO || tipo == TipoEntidad::TRANSICION_GRANJA) {
            int columna_entidad = 0;
            int fila_entidad = 0;
            int ancho_entidad = 0;
            int alto_entidad = 0;
            entidades[indice].consultar_origen(columna_entidad, fila_entidad);
            entidades[indice].consultar_dimensiones(ancho_entidad, alto_entidad);
            if (fila_entidad <= 1 && columna >= columna_entidad &&
                columna < columna_entidad + ancho_entidad) {
                ocupada = true;
            }
        }
        if (!ocupada) {
            indice++;
        }
    }
    return ocupada;
}

bool MapaEditable::columna_ocupada_por_transicion_sur(int columna) const {
    size_t indice = 0;
    bool ocupada = false;
    while (indice < entidades.size() && !ocupada) {
        TipoEntidad tipo = entidades[indice].obtener_tipo();
        if (tipo == TipoEntidad::TRANSICION_PUEBLO || tipo == TipoEntidad::TRANSICION_GRANJA) {
            int columna_entidad = 0;
            int fila_entidad = 0;
            int ancho_entidad = 0;
            int alto_entidad = 0;
            entidades[indice].consultar_origen(columna_entidad, fila_entidad);
            entidades[indice].consultar_dimensiones(ancho_entidad, alto_entidad);
            if (fila_entidad + alto_entidad >= cantidad_de_filas - 1 &&
                columna >= columna_entidad && columna < columna_entidad + ancho_entidad) {
                ocupada = true;
            }
        }
        if (!ocupada) {
            indice++;
        }
    }
    return ocupada;
}

bool MapaEditable::fila_ocupada_por_transicion_oeste(int fila) const {
    size_t indice = 0;
    bool ocupada = false;
    while (indice < entidades.size() && !ocupada) {
        TipoEntidad tipo = entidades[indice].obtener_tipo();
        if (tipo == TipoEntidad::TRANSICION_PUEBLO || tipo == TipoEntidad::TRANSICION_GRANJA) {
            int columna_entidad = 0;
            int fila_entidad = 0;
            int ancho_entidad = 0;
            int alto_entidad = 0;
            entidades[indice].consultar_origen(columna_entidad, fila_entidad);
            entidades[indice].consultar_dimensiones(ancho_entidad, alto_entidad);
            if (columna_entidad <= 1 && fila >= fila_entidad &&
                fila < fila_entidad + alto_entidad) {
                ocupada = true;
            }
        }
        if (!ocupada) {
            indice++;
        }
    }
    return ocupada;
}

bool MapaEditable::fila_ocupada_por_transicion_este(int fila) const {
    size_t indice = 0;
    bool ocupada = false;
    while (indice < entidades.size() && !ocupada) {
        TipoEntidad tipo = entidades[indice].obtener_tipo();
        if (tipo == TipoEntidad::TRANSICION_PUEBLO || tipo == TipoEntidad::TRANSICION_GRANJA) {
            int columna_entidad = 0;
            int fila_entidad = 0;
            int ancho_entidad = 0;
            int alto_entidad = 0;
            entidades[indice].consultar_origen(columna_entidad, fila_entidad);
            entidades[indice].consultar_dimensiones(ancho_entidad, alto_entidad);
            if (columna_entidad + ancho_entidad >= cantidad_de_columnas - 1 &&
                fila >= fila_entidad && fila < fila_entidad + alto_entidad) {
                ocupada = true;
            }
        }
        if (!ocupada) {
            indice++;
        }
    }
    return ocupada;
}

int MapaEditable::obtener_columna_maxima_ocupada() const {
    int columna_maxima = 0;
    size_t indice = 0;
    while (indice < entidades.size()) {
        int columna_origen = 0;
        int fila_origen = 0;
        int ancho = 0;
        int alto = 0;
        entidades[indice].consultar_origen(columna_origen, fila_origen);
        entidades[indice].consultar_dimensiones(ancho, alto);
        int extremo_columna = columna_origen + ancho - 1;
        if (extremo_columna > columna_maxima) {
            columna_maxima = extremo_columna;
        }
        indice++;
    }
    return columna_maxima;
}

int MapaEditable::obtener_fila_maxima_ocupada() const {
    int fila_maxima = 0;
    size_t indice = 0;
    while (indice < entidades.size()) {
        int columna_origen = 0;
        int fila_origen = 0;
        int ancho = 0;
        int alto = 0;
        entidades[indice].consultar_origen(columna_origen, fila_origen);
        entidades[indice].consultar_dimensiones(ancho, alto);
        int extremo_fila = fila_origen + alto - 1;
        if (extremo_fila > fila_maxima) {
            fila_maxima = extremo_fila;
        }
        indice++;
    }
    return fila_maxima;
}

void MapaEditable::regenerar_perimetro() {
    GeneradorDePerimetro::generar_para_sector(*this);
}

void MapaEditable::calcular_interaccion_puesto(
    int columna, int fila, Direccion orientacion, int& columna_interaccion, int& fila_interaccion,
    int& columna_atencion, int& fila_atencion) const {
    int distancia_columna = 0;
    int distancia_fila = 0;
    if (orientacion == Direccion::ABAJO) {
        distancia_fila = 1;
    } else if (orientacion == Direccion::ARRIBA) {
        distancia_fila = -1;
    } else if (orientacion == Direccion::DERECHA) {
        distancia_columna = 1;
    } else if (orientacion == Direccion::IZQUIERDA) {
        distancia_columna = -1;
    }

    columna_interaccion = columna + distancia_columna;
    fila_interaccion = fila + distancia_fila;

    bool casilla_frente_bloquea =
        esta_dentro(columna_interaccion, fila_interaccion) &&
        (obtener_casilla_en_capa(TipoCapa::ESTRUCTURAS, columna_interaccion, fila_interaccion)
             .tiene_propiedad(PropiedadDeCasilla::BLOQUEA) ||
         obtener_casilla_en_capa(TipoCapa::SUELO, columna_interaccion, fila_interaccion)
             .tiene_propiedad(PropiedadDeCasilla::BLOQUEA));
    if (casilla_frente_bloquea) {
        columna_atencion = columna + 2 * distancia_columna;
        fila_atencion = fila + 2 * distancia_fila;
    } else {
        columna_atencion = columna_interaccion;
        fila_atencion = fila_interaccion;
    }
}
