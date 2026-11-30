#include "gestor_de_entidades.h"

#include <cstddef>
#include <map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "capa_del_mapa.h"
#include "casilla_del_mapa.h"
#include "mapa_editable.h"
#include "propiedad_de_casilla.h"

GestorDeEntidades::GestorDeEntidades() : entidades(), proximo_id_entidad(1) {
}

int GestorDeEntidades::buscar_indice(uint32_t id_entidad) const {
    for (size_t indice = 0; indice < entidades.size(); ++indice) {
        if (entidades[indice].obtener_identificador() == id_entidad) {
            return static_cast<int>(indice);
        }
    }
    return -1;
}

bool GestorDeEntidades::es_puesto_comerciante(TipoEntidad tipo) {
    static const std::unordered_set<TipoEntidad> PUESTOS = {
        TipoEntidad::PUESTO_MARNIE,
        TipoEntidad::PUESTO_CLINT,
        TipoEntidad::PUESTO_PIERRE,
        TipoEntidad::PUESTO_ROBIN,
    };
    return PUESTOS.contains(tipo);
}

bool GestorDeEntidades::es_transicion_de_borde(TipoEntidad tipo) {
    return tipo == TipoEntidad::TRANSICION_PUEBLO || tipo == TipoEntidad::TRANSICION_GRANJA;
}

bool GestorDeEntidades::requiere_regenerar_perimetro(TipoEntidad tipo, SectorActual sector) {
    return (tipo == TipoEntidad::TRANSICION_PUEBLO && sector == SectorActual::GRANJA) ||
           (tipo == TipoEntidad::TRANSICION_GRANJA && sector == SectorActual::PUEBLO);
}

void GestorDeEntidades::actualizar_punto_de_atencion(
    const MapaEditable& mapa, EntidadDelMapa& entidad) {
    if (!es_puesto_comerciante(entidad.obtener_tipo())) {
        return;
    }
    int columna = 0;
    int fila = 0;
    entidad.consultar_origen(columna, fila);
    int columna_interaccion = 0;
    int fila_interaccion = 0;
    int columna_atencion = 0;
    int fila_atencion = 0;
    calcular_interaccion_puesto(
        mapa,
        columna,
        fila,
        entidad.obtener_orientacion(),
        columna_interaccion,
        fila_interaccion,
        columna_atencion,
        fila_atencion);
    entidad.configurar_punto_de_atencion(columna_atencion, fila_atencion);
}

void GestorDeEntidades::intercambiar_puestos(
    const MapaEditable& mapa, EntidadDelMapa& origen, EntidadDelMapa& destino) {
    int col_origen = 0;
    int fila_origen = 0;
    int col_destino = 0;
    int fila_destino = 0;
    origen.consultar_origen(col_origen, fila_origen);
    destino.consultar_origen(col_destino, fila_destino);

    Direccion orientacion_origen = origen.obtener_orientacion();
    Direccion orientacion_destino = destino.obtener_orientacion();

    origen.trasladar_a(col_destino, fila_destino);
    origen.establecer_orientacion(orientacion_destino);

    destino.trasladar_a(col_origen, fila_origen);
    destino.establecer_orientacion(orientacion_origen);

    actualizar_punto_de_atencion(mapa, origen);
    actualizar_punto_de_atencion(mapa, destino);
}

bool GestorDeEntidades::ajustar_posicion_transicion_borde(
    int cols, int filas, int col_entrada, int fila_entrada, int& col_salida, int& fila_salida,
    int& ancho_salida, int& alto_salida) {
    if (cols < 4 || filas < 6) {
        return false;
    }
    if ((col_entrada == 0 || col_entrada == cols - 1) &&
        fila_entrada >= MapaEditable::ALTO_VALLA_NORTE_CASILLAS && fila_entrada <= filas - 4) {
        col_salida = col_entrada;
        fila_salida = fila_entrada;
        ancho_salida = 1;
        alto_salida = 2;
        return true;
    }
    if (((fila_entrada >= 0 && fila_entrada <= 1) ||
         (fila_entrada >= filas - 2 && fila_entrada <= filas - 1)) &&
        col_entrada >= 1 && col_entrada <= cols - 3) {
        col_salida = col_entrada;
        fila_salida = (fila_entrada <= 1) ? 0 : (filas - 1);
        ancho_salida = 2;
        alto_salida = 1;
        return true;
    }
    return false;
}

void GestorDeEntidades::calcular_interaccion_puesto(
    const MapaEditable& mapa, int columna, int fila, Direccion orientacion, int& col_interaccion,
    int& fila_interaccion, int& col_atencion, int& fila_atencion) {
    static const std::map<Direccion, std::pair<int, int>> DESPLAZAMIENTOS = {
        {Direccion::ABAJO, {0, 1}},
        {Direccion::ARRIBA, {0, -1}},
        {Direccion::DERECHA, {1, 0}},
        {Direccion::IZQUIERDA, {-1, 0}},
    };

    int distancia_columna = 0;
    int distancia_fila = 0;
    auto iterador = DESPLAZAMIENTOS.find(orientacion);
    if (iterador != DESPLAZAMIENTOS.end()) {
        distancia_columna = iterador->second.first;
        distancia_fila = iterador->second.second;
    }

    col_interaccion = columna + distancia_columna;
    fila_interaccion = fila + distancia_fila;

    bool casilla_frente_bloquea =
        mapa.esta_dentro(col_interaccion, fila_interaccion) &&
        (mapa.obtener_casilla_en_capa(TipoCapa::ESTRUCTURAS, col_interaccion, fila_interaccion)
             .tiene_propiedad(PropiedadDeCasilla::BLOQUEA) ||
         mapa.obtener_casilla_en_capa(TipoCapa::SUELO, col_interaccion, fila_interaccion)
             .tiene_propiedad(PropiedadDeCasilla::BLOQUEA));
    if (casilla_frente_bloquea) {
        col_atencion = columna + 2 * distancia_columna;
        fila_atencion = fila + 2 * distancia_fila;
    } else {
        col_atencion = col_interaccion;
        fila_atencion = fila_interaccion;
    }
}

bool GestorDeEntidades::puede_ubicarse_en(
    const MapaEditable& mapa, TipoEntidad tipo, int columna, int fila, int ancho, int alto,
    uint32_t id_a_ignorar) const {
    int cols = mapa.obtener_cantidad_de_columnas();
    int filas = mapa.obtener_cantidad_de_filas();
    bool es_transicion = es_transicion_de_borde(tipo);
    bool es_entrada_caverna = (tipo == TipoEntidad::ENTRADA_CAVERNA);
    int columna_objetivo = columna;
    int fila_objetivo = fila;
    int ancho_objetivo = ancho;
    int alto_objetivo = alto;

    if (es_transicion) {
        if (!ajustar_posicion_transicion_borde(
                cols,
                filas,
                columna,
                fila,
                columna_objetivo,
                fila_objetivo,
                ancho_objetivo,
                alto_objetivo)) {
            return false;
        }
    } else if (es_entrada_caverna) {
        if (fila_objetivo != 0 || columna_objetivo < 1 ||
            columna_objetivo + ancho_objetivo > cols - 1) {
            return false;
        }
    }

    if (columna_objetivo < 0 || columna_objetivo + ancho_objetivo > cols || fila_objetivo < 0 ||
        fila_objetivo + alto_objetivo > filas) {
        return false;
    }

    for (const EntidadDelMapa& entidad : entidades) {
        if (entidad.obtener_identificador() != id_a_ignorar && entidad.obtener_tipo() == tipo) {
            return false;
        }
    }

    bool es_puesto = es_puesto_comerciante(tipo);
    for (int f = fila_objetivo; f < fila_objetivo + alto_objetivo; ++f) {
        for (int c = columna_objetivo; c < columna_objetivo + ancho_objetivo; ++c) {
            if (mapa.es_pasillo_puerta_mercado(c, f)) {
                return false;
            }
            if (!es_transicion && !es_entrada_caverna && !es_puesto &&
                !mapa.casilla_es_transitable(c, f)) {
                return false;
            }
        }
    }

    EntidadDelMapa
        entidad_temporal(0, tipo, columna_objetivo, fila_objetivo, ancho_objetivo, alto_objetivo);
    for (const EntidadDelMapa& entidad : entidades) {
        if (entidad.obtener_identificador() != id_a_ignorar &&
            entidad.se_superpone_con(entidad_temporal)) {
            return false;
        }
    }
    return true;
}

uint32_t GestorDeEntidades::ubicar(
    MapaEditable& mapa, TipoEntidad tipo, int columna, int fila, int ancho, int alto,
    Direccion orientacion) {
    int columna_final = columna;
    int fila_final = fila;
    int ancho_final = ancho;
    int alto_final = alto;
    if (es_transicion_de_borde(tipo)) {
        int col_aj = 0;
        int fil_aj = 0;
        int anc_aj = 0;
        int alt_aj = 0;
        if (ajustar_posicion_transicion_borde(
                mapa.obtener_cantidad_de_columnas(),
                mapa.obtener_cantidad_de_filas(),
                columna,
                fila,
                col_aj,
                fil_aj,
                anc_aj,
                alt_aj)) {
            columna_final = col_aj;
            fila_final = fil_aj;
            ancho_final = anc_aj;
            alto_final = alt_aj;
        }
    }

    uint32_t nuevo_id = proximo_id_entidad;
    entidades.emplace_back(
        nuevo_id,
        tipo,
        columna_final,
        fila_final,
        ancho_final,
        alto_final,
        orientacion);
    proximo_id_entidad++;

    actualizar_punto_de_atencion(mapa, entidades.back());
    if (requiere_regenerar_perimetro(tipo, mapa.obtener_sector())) {
        mapa.regenerar_perimetro();
    }
    return nuevo_id;
}

bool GestorDeEntidades::mover(
    MapaEditable& mapa, uint32_t id_entidad, int nueva_columna, int nueva_fila) {
    int indice = buscar_indice(id_entidad);
    if (indice < 0) {
        return false;
    }
    EntidadDelMapa& entidad = entidades[static_cast<size_t>(indice)];
    TipoEntidad tipo = entidad.obtener_tipo();
    bool es_puesto = es_puesto_comerciante(tipo);

    EntidadDelMapa* otra_entidad = buscar_en_casilla(nueva_columna, nueva_fila);
    if (otra_entidad != nullptr && otra_entidad->obtener_identificador() != id_entidad &&
        es_puesto && es_puesto_comerciante(otra_entidad->obtener_tipo())) {
        intercambiar_puestos(mapa, entidad, *otra_entidad);
        return true;
    }

    int ancho = 0;
    int alto = 0;
    entidad.consultar_dimensiones(ancho, alto);
    int columna_final = nueva_columna;
    int fila_final = nueva_fila;
    int ancho_final = ancho;
    int alto_final = alto;

    if (es_transicion_de_borde(tipo)) {
        if (!ajustar_posicion_transicion_borde(
                mapa.obtener_cantidad_de_columnas(),
                mapa.obtener_cantidad_de_filas(),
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

    if (!puede_ubicarse_en(
            mapa,
            tipo,
            columna_final,
            fila_final,
            ancho_final,
            alto_final,
            id_entidad)) {
        return false;
    }

    entidad.trasladar_a(columna_final, fila_final);
    if (es_transicion_de_borde(tipo)) {
        entidad.redimensionar(ancho_final, alto_final);
    }
    actualizar_punto_de_atencion(mapa, entidad);
    if (requiere_regenerar_perimetro(tipo, mapa.obtener_sector())) {
        mapa.regenerar_perimetro();
    }
    return true;
}

bool GestorDeEntidades::retirar(MapaEditable& mapa, uint32_t id_entidad) {
    int indice = buscar_indice(id_entidad);
    if (indice < 0) {
        return false;
    }
    TipoEntidad tipo = entidades[static_cast<size_t>(indice)].obtener_tipo();
    entidades.erase(entidades.begin() + indice);
    if (requiere_regenerar_perimetro(tipo, mapa.obtener_sector())) {
        mapa.regenerar_perimetro();
    }
    return true;
}

EntidadDelMapa* GestorDeEntidades::buscar_por_id(uint32_t id_entidad) {
    int indice = buscar_indice(id_entidad);
    if (indice < 0) {
        return nullptr;
    }
    return &entidades[static_cast<size_t>(indice)];
}

EntidadDelMapa* GestorDeEntidades::buscar_en_casilla(int columna, int fila) {
    for (EntidadDelMapa& entidad : entidades) {
        if (entidad.ocupa_casilla(columna, fila)) {
            return &entidad;
        }
    }
    return nullptr;
}

const EntidadDelMapa* GestorDeEntidades::buscar_en_casilla(int columna, int fila) const {
    for (const EntidadDelMapa& entidad : entidades) {
        if (entidad.ocupa_casilla(columna, fila)) {
            return &entidad;
        }
    }
    return nullptr;
}

std::vector<EntidadDelMapa> GestorDeEntidades::listar_por_tipo(TipoEntidad tipo) const {
    std::vector<EntidadDelMapa> filtradas;
    for (const EntidadDelMapa& entidad : entidades) {
        if (entidad.obtener_tipo() == tipo) {
            filtradas.push_back(entidad);
        }
    }
    return filtradas;
}

const std::vector<EntidadDelMapa>& GestorDeEntidades::listar_todas() const {
    return entidades;
}

void GestorDeEntidades::vaciar() {
    entidades.clear();
}

bool GestorDeEntidades::tiene_transicion_en_borde(
    Direccion borde, int indice, int total_columnas, int total_filas) const {
    for (const EntidadDelMapa& entidad : entidades) {
        if (!es_transicion_de_borde(entidad.obtener_tipo())) {
            continue;
        }
        int col = 0;
        int fil = 0;
        int ancho = 0;
        int alto = 0;
        entidad.consultar_origen(col, fil);
        entidad.consultar_dimensiones(ancho, alto);

        if (borde == Direccion::ARRIBA) {
            if (fil <= 1 && indice >= col && indice < col + ancho) {
                return true;
            }
        } else if (borde == Direccion::ABAJO) {
            if (fil + alto >= total_filas - 1 && indice >= col && indice < col + ancho) {
                return true;
            }
        } else if (borde == Direccion::IZQUIERDA) {
            if (col <= 1 && indice >= fil && indice < fil + alto) {
                return true;
            }
        } else if (borde == Direccion::DERECHA) {
            if (col + ancho >= total_columnas - 1 && indice >= fil && indice < fil + alto) {
                return true;
            }
        }
    }
    return false;
}

std::vector<EntidadDelMapa> GestorDeEntidades::preparar_desplazamiento(
    int ancho_anterior, int alto_anterior, int nuevas_columnas, int nuevas_filas,
    int agregar_izquierda, int agregar_arriba) const {
    std::vector<EntidadDelMapa> entidades_conservadas;
    entidades_conservadas.reserve(entidades.size());
    for (const EntidadDelMapa& entidad : entidades) {
        EntidadDelMapa copia = entidad;
        int col_origen = 0;
        int fil_origen = 0;
        int ancho_entidad = 0;
        int alto_entidad = 0;
        copia.consultar_origen(col_origen, fil_origen);
        copia.consultar_dimensiones(ancho_entidad, alto_entidad);

        int nueva_columna = col_origen + agregar_izquierda;
        int nueva_fila = fil_origen + agregar_arriba;
        if (agregar_izquierda == 0 && agregar_arriba == 0 &&
            es_transicion_de_borde(copia.obtener_tipo())) {
            if (col_origen == ancho_anterior - 1 && ancho_entidad == 1) {
                nueva_columna = nuevas_columnas - 1;
            }
            if (fil_origen == alto_anterior - 1 && alto_entidad == 1) {
                nueva_fila = nuevas_filas - 1;
            }
        }
        copia.trasladar_a(nueva_columna, nueva_fila);
        if (copia.esta_contenida_en_rectangulo(0, 0, nuevas_columnas, nuevas_filas)) {
            entidades_conservadas.push_back(std::move(copia));
        }
    }
    return entidades_conservadas;
}

void GestorDeEntidades::reemplazar_entidades(std::vector<EntidadDelMapa> nuevas_entidades) {
    entidades = std::move(nuevas_entidades);
}
