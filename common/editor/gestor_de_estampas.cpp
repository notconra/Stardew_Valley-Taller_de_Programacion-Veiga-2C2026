#include "gestor_de_estampas.h"

#include <array>
#include <cstddef>
#include <utility>
#include <vector>

#include "capa_del_mapa.h"
#include "casilla_del_mapa.h"
#include "entidad_del_mapa.h"
#include "gestor_de_entidades.h"
#include "mapa_editable.h"
#include "propiedad_de_casilla.h"

int GestorDeEstampas::buscar_indice_en_casilla(int columna, int fila) const {
    for (int indice = static_cast<int>(estampas_ubicadas.size()) - 1; indice >= 0; --indice) {
        const EstampaUbicada& estampa = estampas_ubicadas[static_cast<size_t>(indice)];
        if (columna >= estampa.columna && columna < estampa.columna + estampa.ancho &&
            fila >= estampa.fila && fila < estampa.fila + estampa.alto) {
            return indice;
        }
    }
    return -1;
}

bool GestorDeEstampas::puede_colocarse_en(
    const MapaEditable& mapa, const DefinicionEstampa& estampa, int columna_origen,
    int fila_origen) const {
    if (estampa.ancho_casillas <= 0 || estampa.alto_casillas <= 0) {
        return false;
    }
    int cols = mapa.obtener_cantidad_de_columnas();
    int filas = mapa.obtener_cantidad_de_filas();
    if (columna_origen < 0 || fila_origen < 0 || columna_origen + estampa.ancho_casillas > cols ||
        fila_origen + estampa.alto_casillas > filas) {
        return false;
    }

    for (const CasillaEstampa& casilla : estampa.casillas) {
        int c = columna_origen + casilla.desplazamiento_columna;
        int f = fila_origen + casilla.desplazamiento_fila;

        if (c < 1 || c >= cols - 1 || f < 1 || f >= filas - 1 ||
            mapa.es_pasillo_puerta_mercado(c, f)) {
            return false;
        }

        if (casilla.capa == TipoCapa::ESTRUCTURAS) {
            CasillaDelMapa estructura = mapa.obtener_casilla_en_capa(TipoCapa::ESTRUCTURAS, c, f);
            CasillaDelMapa suelo = mapa.obtener_casilla_en_capa(TipoCapa::SUELO, c, f);
            if (estructura.obtener_id_tile() > 0 ||
                suelo.tiene_propiedad(PropiedadDeCasilla::BLOQUEA) ||
                suelo.obtener_id_tile() == CatalogoDeEstampas::TILE_PASTO_PERIMETRAL) {
                return false;
            }
            const EntidadDelMapa* entidad = mapa.buscar_entidad_en_casilla(c, f);
            if (entidad != nullptr &&
                !GestorDeEntidades::es_puesto_comerciante(entidad->obtener_tipo())) {
                return false;
            }
        } else if (
            casilla.capa == TipoCapa::FRENTE &&
            mapa.obtener_casilla_en_capa(TipoCapa::FRENTE, c, f).obtener_id_tile() > 0) {
            return false;
        }

        if (casilla_pertenece_a_estanque(mapa, c, f)) {
            return false;
        }
    }
    return true;
}

bool GestorDeEstampas::casilla_pertenece_a_estanque(
    const MapaEditable& mapa, int columna, int fila) const {
    if (!mapa.esta_dentro(columna, fila)) {
        return false;
    }
    for (const EstampaUbicada& estampa : estampas_ubicadas) {
        if (estampa.tipo == TipoEstampa::ESTANQUE_NATURAL && columna >= estampa.columna &&
            columna < estampa.columna + estampa.ancho && fila >= estampa.fila &&
            fila < estampa.fila + estampa.alto) {
            return true;
        }
    }
    uint32_t id_suelo =
        mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila).obtener_id_tile();
    return CatalogoDeEstampas::es_tile_de_estanque(id_suelo);
}

const EstampaUbicada* GestorDeEstampas::buscar_en_casilla(
    const MapaEditable& mapa, int columna, int fila) const {
    if (!mapa.esta_dentro(columna, fila)) {
        return nullptr;
    }
    int indice = buscar_indice_en_casilla(columna, fila);
    if (indice < 0) {
        return nullptr;
    }
    return &estampas_ubicadas[static_cast<size_t>(indice)];
}

void GestorDeEstampas::retirar_estanque_conectado(
    MapaEditable& mapa, int columna_origen, int fila_origen, uint32_t tile_base,
    uint8_t propiedades_base) {
    int cols = mapa.obtener_cantidad_de_columnas();
    int filas = mapa.obtener_cantidad_de_filas();
    std::vector<std::vector<bool>> visitados(
        static_cast<size_t>(filas),
        std::vector<bool>(static_cast<size_t>(cols), false));
    std::vector<std::pair<int, int>> cola;
    cola.push_back({columna_origen, fila_origen});
    visitados[static_cast<size_t>(fila_origen)][static_cast<size_t>(columna_origen)] = true;

    for (size_t indice = 0; indice < cola.size(); ++indice) {
        int actual_x = cola[indice].first;
        int actual_y = cola[indice].second;

        mapa.pintar_en_capa(TipoCapa::SUELO, actual_x, actual_y, tile_base, propiedades_base);
        mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, actual_x, actual_y);
        mapa.borrar_en_capa(TipoCapa::FRENTE, actual_x, actual_y);

        for (size_t vecino = 0; vecino < DESPLAZAMIENTOS_X.size(); ++vecino) {
            int vecino_x = actual_x + DESPLAZAMIENTOS_X[vecino];
            int vecino_y = actual_y + DESPLAZAMIENTOS_Y[vecino];
            if (mapa.esta_dentro(vecino_x, vecino_y) &&
                !visitados[static_cast<size_t>(vecino_y)][static_cast<size_t>(vecino_x)]) {
                uint32_t tile_vecino =
                    mapa.obtener_casilla_en_capa(TipoCapa::SUELO, vecino_x, vecino_y)
                        .obtener_id_tile();
                if (CatalogoDeEstampas::es_tile_de_estanque(tile_vecino)) {
                    visitados[static_cast<size_t>(vecino_y)][static_cast<size_t>(vecino_x)] = true;
                    cola.push_back({vecino_x, vecino_y});
                }
            }
        }
    }
}

bool GestorDeEstampas::retirar_en_casilla(
    MapaEditable& mapa, int columna, int fila, uint32_t tile_base, uint8_t propiedades_base) {
    if (!mapa.esta_dentro(columna, fila)) {
        return false;
    }

    int indice_encontrado = buscar_indice_en_casilla(columna, fila);
    if (indice_encontrado >= 0) {
        EstampaUbicada estampa_a_retirar =
            estampas_ubicadas[static_cast<size_t>(indice_encontrado)];
        if (CatalogoDeEstampas::es_estampa_decorativa(estampa_a_retirar.tipo)) {
            const DefinicionEstampa& definicion_estampa =
                CatalogoDeEstampas::obtener_estampa(estampa_a_retirar.tipo);
            for (const CasillaEstampa& casilla : definicion_estampa.casillas) {
                int col_destino = estampa_a_retirar.columna + casilla.desplazamiento_columna;
                int fila_destino = estampa_a_retirar.fila + casilla.desplazamiento_fila;
                if (mapa.esta_dentro(col_destino, fila_destino)) {
                    mapa.borrar_en_capa(casilla.capa, col_destino, fila_destino);
                }
            }
        } else {
            for (int f = estampa_a_retirar.fila;
                 f < estampa_a_retirar.fila + estampa_a_retirar.alto;
                 ++f) {
                for (int c = estampa_a_retirar.columna;
                     c < estampa_a_retirar.columna + estampa_a_retirar.ancho;
                     ++c) {
                    if (mapa.esta_dentro(c, f)) {
                        mapa.pintar_en_capa(TipoCapa::SUELO, c, f, tile_base, propiedades_base);
                        mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, c, f);
                        mapa.borrar_en_capa(TipoCapa::FRENTE, c, f);
                    }
                }
            }
        }
        estampas_ubicadas.erase(estampas_ubicadas.begin() + indice_encontrado);
        return true;
    }

    uint32_t tile_clic =
        mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila).obtener_id_tile();
    if (!CatalogoDeEstampas::es_tile_de_estanque(tile_clic)) {
        return false;
    }

    retirar_estanque_conectado(mapa, columna, fila, tile_base, propiedades_base);
    return true;
}

void GestorDeEstampas::estampar(
    MapaEditable& mapa, const DefinicionEstampa& estampa, int columna_origen, int fila_origen) {
    if (!puede_colocarse_en(mapa, estampa, columna_origen, fila_origen)) {
        return;
    }

    for (const CasillaEstampa& casilla : estampa.casillas) {
        int col_destino = columna_origen + casilla.desplazamiento_columna;
        int fila_destino = fila_origen + casilla.desplazamiento_fila;
        if (mapa.esta_dentro(col_destino, fila_destino)) {
            mapa.pintar_en_capa(
                casilla.capa,
                col_destino,
                fila_destino,
                casilla.id_tile,
                casilla.propiedades);
        }
    }

    estampas_ubicadas.push_back(EstampaUbicada{
        estampa.tipo,
        columna_origen,
        fila_origen,
        estampa.ancho_casillas,
        estampa.alto_casillas});
}

const std::vector<EstampaUbicada>& GestorDeEstampas::listar_todas() const {
    return estampas_ubicadas;
}

std::vector<EstampaUbicada> GestorDeEstampas::preparar_desplazamiento(
    int nuevas_columnas, int nuevas_filas, int agregar_izquierda, int agregar_arriba) const {
    std::vector<EstampaUbicada> estampas_conservadas;
    estampas_conservadas.reserve(estampas_ubicadas.size());
    for (const EstampaUbicada& estampa : estampas_ubicadas) {
        EstampaUbicada copia = estampa;
        copia.columna += agregar_izquierda;
        copia.fila += agregar_arriba;
        if (copia.columna >= 0 && copia.fila >= 0 &&
            copia.columna + copia.ancho <= nuevas_columnas &&
            copia.fila + copia.alto <= nuevas_filas) {
            estampas_conservadas.push_back(copia);
        }
    }
    return estampas_conservadas;
}

void GestorDeEstampas::reemplazar_estampas(std::vector<EstampaUbicada> nuevas_estampas) {
    estampas_ubicadas = std::move(nuevas_estampas);
}
