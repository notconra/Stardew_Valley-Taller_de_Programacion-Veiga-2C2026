#include "cargador_de_sector_tmx.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "../lector_de_mapas_tmx/lector_de_mapas.h"
#include "cargador_mercado_base_tmx.h"
#include "perimetros/generador_perimetro_caverna.h"
#include "propiedad_de_casilla.h"
#include "tipo_entidad.h"

const std::map<SectorActual, uint8_t>& CargadorDeSectorTMX::obtener_propiedades_base_por_sector() {
    static const std::map<SectorActual, uint8_t> PROPIEDADES_POR_SECTOR = {
        {SectorActual::GRANJA,
         PropiedadDeCasilla::CULTIVABLE | PropiedadDeCasilla::DECORABLE |
             PropiedadDeCasilla::ADMITE_HIERBA},
        {SectorActual::CAVERNA, PropiedadDeCasilla::BLOQUEA}};
    return PROPIEDADES_POR_SECTOR;
}

const std::map<std::string, CargadorDeSectorTMX::InformacionEntidadTransicion>&
CargadorDeSectorTMX::obtener_destinos_a_entidades() {
    static const std::map<std::string, InformacionEntidadTransicion> DESTINOS_A_ENTIDADES = {
        {"FarmHouse2", {TipoEntidad::CABANIA, 5, 6, 9, 9}},
        {"mercado", {TipoEntidad::MERCADO, 5, 8, 10, 10}},
        {"CommunityCenter", {TipoEntidad::CENTRO_COMUNITARIO, 5, 9, 12, 10}},
        {"centro_comunitario", {TipoEntidad::CENTRO_COMUNITARIO, 5, 8, 12, 10}},
        {"Town", {TipoEntidad::TRANSICION_PUEBLO, 0, 0, 1, 2}},
        {"granja", {TipoEntidad::TRANSICION_GRANJA, 0, 0, 1, 2}},
        {"caverna", {TipoEntidad::ENTRADA_CAVERNA, 1, 2, 3, 4}},
        {"mina_1", {TipoEntidad::ENTRADA_CAVERNA, 1, 2, 3, 4}},
        {"mazmorra", {TipoEntidad::ENTRADA_CAVERNA, 1, 2, 3, 4}},
        {"siguiente", {TipoEntidad::ESCALERA_NIVEL, 0, 0, 1, 1}}};
    return DESTINOS_A_ENTIDADES;
}

const std::map<std::string, TipoEntidad>& CargadorDeSectorTMX::obtener_identificadores_a_puesto() {
    static const std::map<std::string, TipoEntidad> IDENTIFICADORES_A_PUESTO = {
        {"0", TipoEntidad::PUESTO_MARNIE},
        {"1", TipoEntidad::PUESTO_CLINT},
        {"2", TipoEntidad::PUESTO_PIERRE},
        {"3", TipoEntidad::PUESTO_ROBIN},
        {"marnie", TipoEntidad::PUESTO_MARNIE},
        {"robin", TipoEntidad::PUESTO_ROBIN},
        {"pierre", TipoEntidad::PUESTO_PIERRE},
        {"clint", TipoEntidad::PUESTO_CLINT}};
    return IDENTIFICADORES_A_PUESTO;
}

MapaEditable CargadorDeSectorTMX::crear_mapa_base(
    const LectorDeMapasTMX& lector, const std::string& ruta_archivo_tmx, SectorActual sector,
    uint8_t& propiedades_base) {
    TamanioMapa tamanio = lector.leer_tamanio();
    if (tamanio.ancho_en_casillas <= 0 || tamanio.alto_en_casillas <= 0) {
        throw std::runtime_error(
            "No se pudo leer el archivo TMX o sus dimensiones son invalidas: " + ruta_archivo_tmx);
    }

    uint32_t id_tile_base =
        (sector == SectorActual::CAVERNA) ? 0 : CatalogoDeTerrenos::obtener_tile_base(sector);
    propiedades_base = PropiedadDeCasilla::DECORABLE;
    const auto& propiedades_por_sector = obtener_propiedades_base_por_sector();
    auto iterador = propiedades_por_sector.find(sector);
    if (iterador != propiedades_por_sector.end()) {
        propiedades_base = iterador->second;
    }

    return MapaEditable(
        sector,
        tamanio.ancho_en_casillas,
        tamanio.alto_en_casillas,
        id_tile_base,
        propiedades_base);
}

uint32_t CargadorDeSectorTMX::normalizar_tile_sector(uint32_t gid_tmx, SectorActual sector) {
    if (gid_tmx == 0 || sector != SectorActual::PUEBLO) {
        return gid_tmx;
    }
    uint32_t bits_espejado = gid_tmx & MASCARA_ESPEJADO_TMX;
    uint32_t id_tile = gid_tmx & MASCARA_ID_TILE;
    uint32_t desplazamiento = PRIMER_IDENTIFICADOR_PUEBLO_TMX - 1;
    if (id_tile == GID_PASTO_LANDSCAPE_PUEBLO) {
        id_tile = CatalogoDeTerrenos::obtener_tile_base(SectorActual::PUEBLO);
    } else if (id_tile >= PRIMER_IDENTIFICADOR_PUEBLO_TMX) {
        id_tile -= desplazamiento;
        while (id_tile > CANTIDAD_TILES_PUEBLO) {
            id_tile -= desplazamiento;
        }
    }
    return bits_espejado | id_tile;
}

std::vector<CargadorDeSectorTMX::AreaEntidadCompuesta>
CargadorDeSectorTMX::extraer_areas_entidades_compuestas(
    const std::vector<TransicionTMX>& transiciones) {
    const auto& destinos = obtener_destinos_a_entidades();
    std::vector<AreaEntidadCompuesta> areas;
    for (const TransicionTMX& transicion : transiciones) {
        auto iterador_destino = destinos.find(transicion.mapa_destino);
        if (iterador_destino != destinos.end()) {
            int columna = (transicion.x / ANCHO_TILE_PIXELES) -
                          iterador_destino->second.desplazamiento_columna;
            int fila =
                (transicion.y / ALTO_TILE_PIXELES) - iterador_destino->second.desplazamiento_fila;
            areas.push_back(AreaEntidadCompuesta{
                iterador_destino->second.tipo_entidad,
                columna,
                fila,
                iterador_destino->second.ancho_casillas,
                iterador_destino->second.alto_casillas});
        }
    }
    return areas;
}

bool CargadorDeSectorTMX::debe_omitir_tile_por_entidad(
    int columna, int fila, TipoCapa capa, SectorActual sector,
    const std::vector<AreaEntidadCompuesta>& areas_entidades) {
    for (const AreaEntidadCompuesta& area : areas_entidades) {
        bool dentro_del_area =
            (columna >= area.columna && columna < area.columna + area.ancho && fila >= area.fila &&
             fila < area.fila + area.alto);
        if (!dentro_del_area) {
            continue;
        }
        bool es_entidad_compuesta_sector =
            (sector == SectorActual::PUEBLO &&
             (area.tipo == TipoEntidad::CENTRO_COMUNITARIO || area.tipo == TipoEntidad::MERCADO)) ||
            (sector == SectorActual::GRANJA &&
             (area.tipo == TipoEntidad::CABANIA || area.tipo == TipoEntidad::ENTRADA_CAVERNA));
        if (!es_entidad_compuesta_sector) {
            continue;
        }

        if (capa == TipoCapa::ESTRUCTURAS || capa == TipoCapa::FRENTE) {
            return true;
        }
        if (capa == TipoCapa::SUELO && sector == SectorActual::PUEBLO) {
            int columna_local = columna - area.columna;
            int fila_local = fila - area.fila;
            if (area.tipo == TipoEntidad::CENTRO_COMUNITARIO && fila_local == 9 &&
                columna_local >= 4 && columna_local <= 7) {
                return true;
            }
            if (area.tipo == TipoEntidad::MERCADO && fila_local == 9 && columna_local >= 5 &&
                columna_local <= 6) {
                return true;
            }
        }
    }
    return false;
}

bool CargadorDeSectorTMX::es_tile_de_estructura_compuesta(uint32_t gid_tmx, SectorActual sector) {
    uint32_t id_tile = gid_tmx & MASCARA_ID_TILE;
    if (sector == SectorActual::GRANJA) {
        return id_tile >= PRIMER_GID_TILES_CABANIA;
    }
    if (sector == SectorActual::PUEBLO) {
        return id_tile >= PRIMER_GID_TILES_CENTRO_COMUNITARIO &&
               id_tile < ULTIMO_GID_TILES_CENTRO_COMUNITARIO;
    }
    if (sector == SectorActual::CAVERNA) {
        return std::find(
                   TILES_ESTRUCTURA_CAVERNA.begin(),
                   TILES_ESTRUCTURA_CAVERNA.end(),
                   id_tile) != TILES_ESTRUCTURA_CAVERNA.end();
    }
    return false;
}

void CargadorDeSectorTMX::cargar_suelo_caverna(
    MapaEditable& mapa, const std::vector<uint32_t>& capa_suelo,
    const std::vector<uint32_t>& capa_estructuras, const std::vector<uint32_t>& capa_colisiones) {
    int cantidad_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_filas = mapa.obtener_cantidad_de_filas();
    size_t indice_casilla = 0;
    for (int fila = 0; fila < cantidad_filas; ++fila) {
        for (int columna = 0; columna < cantidad_columnas; ++columna) {
            if (indice_casilla < capa_suelo.size() && capa_suelo[indice_casilla] > 0) {
                uint32_t id_suelo = capa_suelo[indice_casilla];
                uint32_t id_estructura = (indice_casilla < capa_estructuras.size())
                                             ? capa_estructuras[indice_casilla]
                                             : 0;
                uint32_t valor_colision =
                    (indice_casilla < capa_colisiones.size()) ? capa_colisiones[indice_casilla] : 0;

                uint8_t propiedades_suelo =
                    PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL;
                bool es_tramo_salida = std::find(
                                           TRAMOS_SALIDA_CAVERNA.begin(),
                                           TRAMOS_SALIDA_CAVERNA.end(),
                                           id_estructura) != TRAMOS_SALIDA_CAVERNA.end();
                bool es_tramo_salida = std::find(
                                           TRAMOS_SALIDA_CAVERNA.begin(),
                                           TRAMOS_SALIDA_CAVERNA.end(),
                                           id_estructura) != TRAMOS_SALIDA_CAVERNA.end();
                if (valor_colision != 0 &&
                    (id_estructura == 0 || GeneradorPerimetroCaverna::es_tile_muro(id_estructura) ||
                     es_tramo_salida)) {
                    propiedades_suelo = PropiedadDeCasilla::BLOQUEA;
                }
                mapa.pintar_en_capa(TipoCapa::SUELO, columna, fila, id_suelo, propiedades_suelo);
            }
            indice_casilla++;
        }
    }
}

void CargadorDeSectorTMX::cargar_capa_en_mapa(
    MapaEditable& mapa, const std::vector<uint32_t>& datos_capa, TipoCapa capa, SectorActual sector,
    uint8_t propiedades_por_defecto, const std::vector<AreaEntidadCompuesta>& areas_entidades) {
    int cantidad_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_filas = mapa.obtener_cantidad_de_filas();
    size_t indice_casilla = 0;
    for (int fila = 0; fila < cantidad_filas; ++fila) {
        for (int columna = 0; columna < cantidad_columnas; ++columna) {
            if (indice_casilla < datos_capa.size()) {
                uint32_t gid_tmx = datos_capa[indice_casilla];
                bool omitir_entidad =
                    debe_omitir_tile_por_entidad(columna, fila, capa, sector, areas_entidades);
                if (gid_tmx > 0 && !omitir_entidad &&
                    !es_tile_de_estructura_compuesta(gid_tmx, sector)) {
                    uint32_t id_tile_normalizado = normalizar_tile_sector(gid_tmx, sector);
                    mapa.pintar_en_capa(
                        capa,
                        columna,
                        fila,
                        id_tile_normalizado,
                        propiedades_por_defecto);
                }
            }
            indice_casilla++;
        }
    }
}

void CargadorDeSectorTMX::cargar_capas_estandar(
    const LectorDeMapasTMX& lector, const std::string& ruta_archivo_tmx, SectorActual sector,
    MapaEditable& mapa, uint8_t propiedades_base,
    const std::vector<AreaEntidadCompuesta>& areas_entidades) {
    std::vector<uint32_t> capa_suelo = lector.cargar_capa_con_flags(CAPA_SUELO_TMX);
    if (capa_suelo.empty()) {
        throw std::runtime_error(
            "El archivo TMX " + ruta_archivo_tmx + " no contiene la capa obligatoria '" +
            CAPA_SUELO_TMX + "'");
    }
    std::vector<uint32_t> capa_estructuras = lector.cargar_capa_con_flags(CAPA_ESTRUCTURAS_TMX);

    if (sector == SectorActual::CAVERNA) {
        std::vector<uint32_t> capa_colisiones = lector.cargar_capa_con_flags(CAPA_COLISIONES_TMX);
        cargar_suelo_caverna(mapa, capa_suelo, capa_estructuras, capa_colisiones);
    } else {
        cargar_capa_en_mapa(
            mapa,
            capa_suelo,
            TipoCapa::SUELO,
            sector,
            propiedades_base,
            areas_entidades);
    }

    if (!capa_estructuras.empty()) {
        cargar_capa_en_mapa(
            mapa,
            capa_estructuras,
            TipoCapa::ESTRUCTURAS,
            sector,
            PropiedadDeCasilla::BLOQUEA,
            areas_entidades);
    }

    std::vector<uint32_t> capa_frente = lector.cargar_capa_con_flags(CAPA_FRENTE_TMX);
    if (!capa_frente.empty()) {
        cargar_capa_en_mapa(mapa, capa_frente, TipoCapa::FRENTE, sector, 0, areas_entidades);
    }
}

void CargadorDeSectorTMX::cargar_capas_mercado_estandar(
    const LectorDeMapasTMX& lector, const std::string& ruta_archivo_tmx, MapaEditable& mapa,
    uint8_t propiedades_base) {
    std::vector<uint32_t> capa_suelo = lector.cargar_capa_con_flags(CAPA_SUELO_TMX);
    if (capa_suelo.empty()) {
        throw std::runtime_error(
            "El archivo TMX " + ruta_archivo_tmx + " no contiene la capa obligatoria '" +
            CAPA_SUELO_TMX + "'");
    }
    std::vector<uint32_t> capa_estructuras = lector.cargar_capa_con_flags(CAPA_ESTRUCTURAS_TMX);
    std::vector<uint32_t> capa_frente = lector.cargar_capa_con_flags(CAPA_FRENTE_TMX);
    std::vector<uint32_t> capa_colisiones = lector.cargar_capa_con_flags(CAPA_COLISIONES_TMX);

    int cantidad_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_filas = mapa.obtener_cantidad_de_filas();
    size_t indice_casilla = 0;
    for (int fila = 0; fila < cantidad_filas; ++fila) {
        for (int columna = 0; columna < cantidad_columnas; ++columna) {
            bool bloqueado_en_tmx =
                (indice_casilla < capa_colisiones.size() && capa_colisiones[indice_casilla] != 0);
            bool es_borde_exterior =
                (fila == 0 || fila == cantidad_filas - 1 || columna == 0 ||
                 columna == cantidad_columnas - 1);
            bool es_pared_norte =
                (fila >= 1 && fila <= FILA_FIN_PARED_NORTE_MERCADO && columna >= 1 &&
                 columna < cantidad_columnas - 1);

            uint32_t id_suelo =
                (indice_casilla < capa_suelo.size()) ? capa_suelo[indice_casilla] : 0;
            uint32_t id_estructura =
                (indice_casilla < capa_estructuras.size()) ? capa_estructuras[indice_casilla] : 0;
            uint32_t id_frente =
                (indice_casilla < capa_frente.size()) ? capa_frente[indice_casilla] : 0;

            if (id_suelo > 0) {
                uint8_t propiedad_suelo =
                    (es_pared_norte || (bloqueado_en_tmx && id_estructura == 0))
                        ? PropiedadDeCasilla::BLOQUEA
                        : propiedades_base;
                mapa.pintar_en_capa(TipoCapa::SUELO, columna, fila, id_suelo, propiedad_suelo);
            } else if (es_borde_exterior || bloqueado_en_tmx) {
                mapa.pintar_en_capa(TipoCapa::SUELO, columna, fila, 0, PropiedadDeCasilla::BLOQUEA);
            }

            if (id_estructura > 0) {
                uint8_t propiedad_estructura = (!capa_colisiones.empty() && !bloqueado_en_tmx)
                                                   ? PropiedadDeCasilla::NINGUNA
                                                   : PropiedadDeCasilla::BLOQUEA;
                mapa.pintar_en_capa(
                    TipoCapa::ESTRUCTURAS,
                    columna,
                    fila,
                    id_estructura,
                    propiedad_estructura);
            }

            if (id_frente > 0) {
                mapa.pintar_en_capa(TipoCapa::FRENTE, columna, fila, id_frente, 0);
            }
            indice_casilla++;
        }
    }
}

void CargadorDeSectorTMX::restaurar_muro_sobre_salida_caverna(
    MapaEditable& mapa, int columna_salida, int fila_salida) {
    for (int distancia = 1; distancia <= DISTANCIA_MAXIMA_MURO_SALIDA_CAVERNA; ++distancia) {
        int fila_muro = fila_salida - distancia;
        if (!mapa.esta_dentro(columna_salida, fila_muro)) {
            break;
        }
        CasillaDelMapa suelo_muro =
            mapa.obtener_casilla_en_capa(TipoCapa::SUELO, columna_salida, fila_muro);
        uint32_t estructura_muro =
            mapa.obtener_casilla_en_capa(TipoCapa::ESTRUCTURAS, columna_salida, fila_muro)
                .obtener_id_tile();
        if (!suelo_muro.tiene_propiedad(PropiedadDeCasilla::BLOQUEA) || estructura_muro != 0) {
            break;
        }
        mapa.pintar_en_capa(
            TipoCapa::ESTRUCTURAS,
            columna_salida,
            fila_muro,
            GeneradorPerimetroCaverna::tile_muro_norte(distancia, columna_salida),
            PropiedadDeCasilla::BLOQUEA);
    }
}

void CargadorDeSectorTMX::cargar_transiciones(
    MapaEditable& mapa, SectorActual sector, const std::vector<TransicionTMX>& transiciones) {
    const auto& destinos = obtener_destinos_a_entidades();
    for (const TransicionTMX& transicion : transiciones) {
        if (sector == SectorActual::CAVERNA && transicion.mapa_destino == DESTINO_GRANJA) {
            int columna_salida = transicion.x / ANCHO_TILE_PIXELES;
            int fila_salida = transicion.y / ALTO_TILE_PIXELES;
            mapa.ubicar_entidad(TipoEntidad::SALIDA_CAVERNA, columna_salida, fila_salida, 1, 1);
            restaurar_muro_sobre_salida_caverna(mapa, columna_salida, fila_salida);
            continue;
        }

        if (sector == SectorActual::MERCADO) {
            continue;
        }

        auto iterador_destino = destinos.find(transicion.mapa_destino);
        if (iterador_destino == destinos.end()) {
            continue;
        }

        int columna =
            (transicion.x / ANCHO_TILE_PIXELES) - iterador_destino->second.desplazamiento_columna;
        int fila =
            (transicion.y / ALTO_TILE_PIXELES) - iterador_destino->second.desplazamiento_fila;
        int ancho_casillas = iterador_destino->second.ancho_casillas;
        int alto_casillas = iterador_destino->second.alto_casillas;
        if (MapaEditable::es_transicion_de_borde(iterador_destino->second.tipo_entidad)) {
            int ancho_tmx = transicion.ancho / ANCHO_TILE_PIXELES;
            int alto_tmx = transicion.alto / ALTO_TILE_PIXELES;
            if (ancho_tmx > 0) {
                ancho_casillas = ancho_tmx;
            }
            if (alto_tmx > 0) {
                alto_casillas = alto_tmx;
            }
        }
        mapa.ubicar_entidad(
            iterador_destino->second.tipo_entidad,
            columna,
            fila,
            ancho_casillas,
            alto_casillas);
    }
}

void CargadorDeSectorTMX::deducir_ubicacion_puesto(
    const PuestoTMX& puesto, int& columna_npc, int& fila_npc, Direccion& orientacion) {
    int columna_zona = puesto.x / ANCHO_TILE_PIXELES;
    int fila_zona = puesto.y / ALTO_TILE_PIXELES;
    columna_npc = columna_zona;
    fila_npc = fila_zona;
    orientacion = Direccion::ABAJO;

    if (puesto.tiene_posicion_npc) {
        columna_npc = puesto.columna_npc;
        fila_npc = puesto.fila_npc;
        orientacion = puesto.orientacion_npc;
        return;
    }

    if (!puesto.tiene_atencion) {
        return;
    }

    if (puesto.fila_atencion > fila_zona) {
        orientacion = Direccion::ABAJO;
        columna_npc = puesto.columna_atencion;
        fila_npc = puesto.fila_atencion - 2;
    } else if (puesto.columna_atencion > columna_zona) {
        orientacion = Direccion::DERECHA;
        columna_npc = puesto.columna_atencion - 2;
        fila_npc = puesto.fila_atencion;
    } else if (puesto.columna_atencion < columna_zona) {
        orientacion = Direccion::IZQUIERDA;
        columna_npc = puesto.columna_atencion + 2;
        fila_npc = puesto.fila_atencion;
    } else if (puesto.fila_atencion < fila_zona) {
        orientacion = Direccion::ARRIBA;
        columna_npc = puesto.columna_atencion;
        fila_npc = puesto.fila_atencion + 2;
    }
}

void CargadorDeSectorTMX::cargar_puestos(const LectorDeMapasTMX& lector, MapaEditable& mapa) {
    const auto& identificadores_a_puesto = obtener_identificadores_a_puesto();
    std::vector<PuestoTMX> puestos = lector.cargar_puestos(CAPA_INTERACCIONES_TMX);

    for (const PuestoTMX& puesto : puestos) {
        auto iterador_puesto = identificadores_a_puesto.find(puesto.id);
        if (iterador_puesto == identificadores_a_puesto.end()) {
            continue;
        }

        int columna_npc = 0;
        int fila_npc = 0;
        Direccion orientacion = Direccion::ABAJO;
        deducir_ubicacion_puesto(puesto, columna_npc, fila_npc, orientacion);

        uint32_t id_entidad =
            mapa.ubicar_entidad(iterador_puesto->second, columna_npc, fila_npc, 1, 1);
        EntidadDelMapa* entidad_colocada = mapa.buscar_entidad_por_identificador(id_entidad);
        if (entidad_colocada == nullptr) {
            continue;
        }

        entidad_colocada->establecer_orientacion(orientacion);
        if (puesto.tiene_atencion) {
            entidad_colocada->configurar_punto_de_atencion(
                puesto.columna_atencion,
                puesto.fila_atencion);
        } else {
            int columna_interaccion = 0;
            int fila_interaccion = 0;
            int columna_atencion = 0;
            int fila_atencion = 0;
            mapa.calcular_interaccion_puesto(
                columna_npc,
                fila_npc,
                orientacion,
                columna_interaccion,
                fila_interaccion,
                columna_atencion,
                fila_atencion);
            entidad_colocada->configurar_punto_de_atencion(columna_atencion, fila_atencion);
        }
    }
}

MapaEditable CargadorDeSectorTMX::cargar_sector(
    const std::string& ruta_archivo_tmx, SectorActual sector) {
    LectorDeMapasTMX lector(ruta_archivo_tmx);
    uint8_t propiedades_base = PropiedadDeCasilla::DECORABLE;
    MapaEditable mapa = crear_mapa_base(lector, ruta_archivo_tmx, sector, propiedades_base);

    std::vector<TransicionTMX> transiciones = lector.cargar_transiciones(CAPA_TRANSICIONES_TMX);
    std::vector<AreaEntidadCompuesta> areas_entidades =
        extraer_areas_entidades_compuestas(transiciones);

    if (sector == SectorActual::MERCADO) {
        std::vector<uint32_t> capa_back2 = lector.cargar_capa_con_flags(CAPA_BACK2_TMX);
        if (!capa_back2.empty()) {
            CargadorMercadoBaseTMX::cargar(lector, capa_back2, mapa, propiedades_base);
        } else {
            cargar_capas_mercado_estandar(lector, ruta_archivo_tmx, mapa, propiedades_base);
        }
    } else {
        cargar_capas_estandar(
            lector,
            ruta_archivo_tmx,
            sector,
            mapa,
            propiedades_base,
            areas_entidades);
    }

    cargar_transiciones(mapa, sector, transiciones);
    cargar_puestos(lector, mapa);

    if (sector == SectorActual::GRANJA) {
        mapa.regenerar_perimetro();
    }

    return mapa;
}
