#include "catalogo_de_estampas.h"

#include <array>
#include <cstddef>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "../lector_de_mapas_tmx/lector_de_mapas.h"
#include "propiedad_de_casilla.h"

void CatalogoDeEstampas::agregar_casillas_de_capa(
    DefinicionEstampa& estampa, const LectorDeMapasTMX& lector, const std::string& nombre_capa_tmx,
    TipoCapa capa_destino, uint8_t propiedades) {
    const std::vector<uint32_t> datos = lector.cargar_capa_con_flags(nombre_capa_tmx);
    if (datos.empty()) {
        return;
    }

    const size_t casillas_esperadas =
        static_cast<size_t>(estampa.ancho_casillas) * static_cast<size_t>(estampa.alto_casillas);
    if (datos.size() != casillas_esperadas) {
        throw std::runtime_error(
            "La capa '" + nombre_capa_tmx + "' de la estampa '" + estampa.nombre +
            "' no coincide con las dimensiones del mapa.");
    }

    for (int fila = 0; fila < estampa.alto_casillas; ++fila) {
        for (int columna = 0; columna < estampa.ancho_casillas; ++columna) {
            const size_t indice =
                static_cast<size_t>(fila) * static_cast<size_t>(estampa.ancho_casillas) +
                static_cast<size_t>(columna);
            const uint32_t id_tile = datos[indice];
            if (id_tile != 0) {
                estampa.casillas.push_back(
                    CasillaEstampa{columna, fila, id_tile, capa_destino, propiedades});
            }
        }
    }
}

DefinicionEstampa CatalogoDeEstampas::cargar_estampa_desde_tmx(const RegistroEstampa& registro) {
    const std::string ruta = std::string(DIRECTORIO_ESTAMPAS) + registro.archivo_tmx;
    LectorDeMapasTMX lector(ruta);
    const TamanioMapa tamanio = lector.leer_tamanio();

    DefinicionEstampa estampa{
        registro.tipo,
        registro.nombre,
        tamanio.ancho_en_casillas,
        tamanio.alto_en_casillas,
        {}};

    agregar_casillas_de_capa(
        estampa,
        lector,
        CAPA_SUELO_TMX,
        TipoCapa::SUELO,
        registro.propiedades_suelo);
    agregar_casillas_de_capa(
        estampa,
        lector,
        CAPA_ESTRUCTURAS_TMX,
        TipoCapa::ESTRUCTURAS,
        PropiedadDeCasilla::BLOQUEA);
    agregar_casillas_de_capa(
        estampa,
        lector,
        CAPA_FRENTE_TMX,
        TipoCapa::FRENTE,
        PropiedadDeCasilla::NINGUNA);

    return estampa;
}

const std::map<TipoEstampa, DefinicionEstampa>& CatalogoDeEstampas::obtener_mapa_estampas() {
    static const std::map<TipoEstampa, DefinicionEstampa> MAPA_ESTAMPAS = []() {
        static constexpr std::array<RegistroEstampa, 32> REGISTROS = {{
            {TipoEstampa::ESTANQUE_NATURAL,
             "Estanque",
             "estanque_natural.tmx",
             PropiedadDeCasilla::BLOQUEA},
            {TipoEstampa::CAMINO_RECTO_HORIZONTAL,
             "Camino Recto [R]",
             "camino_recto_horizontal.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAMINO_RECTO_VERTICAL,
             "Camino Vertical",
             "camino_recto_vertical.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAMINO_UNION_T_NORTE,
             "Unión T [R]",
             "camino_union_t_norte.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAMINO_UNION_T_SUR,
             "Unión T-Sur",
             "camino_union_t_sur.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAMINO_UNION_T_OESTE,
             "Unión T-Oeste",
             "camino_union_t_oeste.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAMINO_UNION_T_ESTE,
             "Unión T-Este",
             "camino_union_t_este.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAMINO_CRUZ,
             "Cruce de Caminos",
             "camino_cruz.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAMINO_ESQUINA_NOROESTE,
             "Esquina [R]",
             "camino_esquina_noroeste.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAMINO_ESQUINA_NORESTE,
             "Esquina Noreste",
             "camino_esquina_noreste.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAMINO_ESQUINA_SUDOESTE,
             "Esquina Sudoeste",
             "camino_esquina_sudoeste.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAMINO_ESQUINA_SUDESTE,
             "Esquina Sudeste",
             "camino_esquina_sudeste.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::FAROLA_URBANA, "Farol", "farola_urbana.tmx", PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CASA_CELESTE,
             "Casa Celeste",
             "casa_celeste.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::TRAILER_PAM,
             "Casa Rodante",
             "trailer_pam.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::MERCADO_MESA_FRUTAS,
             "Mesa de Frutas",
             "mercado_mesa_frutas.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO,
             "Mostrador Principal [R]",
             "mercado_mostrador_izquierdo.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::MERCADO_MOSTRADOR_DERECHO,
             "Mostrador Derecho [R]",
             "mercado_mostrador_derecho.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::MERCADO_PUESTO_IZQUIERDO,
             "Puesto de Atención [R]",
             "mercado_puesto_izquierdo.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::MERCADO_PUESTO_DERECHO,
             "Puesto Derecho [R]",
             "mercado_puesto_derecho.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA,
             "Estantería Comercial [R]",
             "mercado_estanteria_izquierda.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::MERCADO_ESTANTERIA_DERECHA,
             "Estantería Derecha [R]",
             "mercado_estanteria_derecha.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::MERCADO_PLANTA_MACETA,
             "Planta en Maceta",
             "mercado_planta_maceta.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAVERNA_POZO_AGUA,
             "Pozo de Agua",
             "caverna_pozo_agua.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAVERNA_PUENTE_MADERA,
             "Tablas de Madera",
             "caverna_puente_madera.tmx",
             PropiedadDeCasilla::DECORABLE},
            {TipoEstampa::CAVERNA_ZONA_ADOQUIN,
             "Zona de Adoquines",
             "caverna_zona_adoquin.tmx",
             PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
            {TipoEstampa::CAVERNA_PARCHE_TIERRA,
             "Parche de Tierra",
             "caverna_parche_tierra.tmx",
             PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL},
            {TipoEstampa::CAVERNA_VIA_HORIZONTAL,
             "Via Minera (Horizontal) [R]",
             "caverna_via_horizontal.tmx",
             PropiedadDeCasilla::DECORABLE},
            {TipoEstampa::CAVERNA_VIA_VERTICAL,
             "Via Minera (Vertical) [R]",
             "caverna_via_vertical.tmx",
             PropiedadDeCasilla::DECORABLE},
            {TipoEstampa::CAVERNA_CARTEL_PELIGRO,
             "Cartel de Peligro",
             "caverna_cartel_peligro.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAVERNA_VAGONETA_CARBON,
             "Carrito de Carbón",
             "caverna_vagoneta_carbon.tmx",
             PropiedadDeCasilla::NINGUNA},
            {TipoEstampa::CAVERNA_MESA_Y_BARRIL,
             "Mesa y Barril",
             "caverna_mesa_y_barril.tmx",
             PropiedadDeCasilla::NINGUNA},
        }};

        std::map<TipoEstampa, DefinicionEstampa> mapa;
        for (const RegistroEstampa& registro : REGISTROS) {
            mapa.emplace(registro.tipo, cargar_estampa_desde_tmx(registro));
        }
        return mapa;
    }();
    return MAPA_ESTAMPAS;
}

const std::map<SectorActual, std::vector<DefinicionEstampa>>&
CatalogoDeEstampas::obtener_estampas_por_sector() {
    static const std::map<SectorActual, std::vector<DefinicionEstampa>> ESTAMPAS_POR_SECTOR = {
        {SectorActual::GRANJA, {obtener_estampa(TipoEstampa::ESTANQUE_NATURAL)}},
        {SectorActual::PUEBLO,
         {obtener_estampa(TipoEstampa::CASA_CELESTE),
          obtener_estampa(TipoEstampa::TRAILER_PAM),
          obtener_estampa(TipoEstampa::CAMINO_RECTO_HORIZONTAL),
          obtener_estampa(TipoEstampa::CAMINO_UNION_T_NORTE),
          obtener_estampa(TipoEstampa::CAMINO_ESQUINA_NOROESTE),
          obtener_estampa(TipoEstampa::CAMINO_CRUZ),
          obtener_estampa(TipoEstampa::FAROLA_URBANA)}},
        {SectorActual::CAVERNA,
         {obtener_estampa(TipoEstampa::CAVERNA_POZO_AGUA),
          obtener_estampa(TipoEstampa::CAVERNA_PUENTE_MADERA),
          obtener_estampa(TipoEstampa::CAVERNA_ZONA_ADOQUIN),
          obtener_estampa(TipoEstampa::CAVERNA_PARCHE_TIERRA),
          obtener_estampa(TipoEstampa::CAVERNA_VIA_HORIZONTAL),
          obtener_estampa(TipoEstampa::CAVERNA_CARTEL_PELIGRO),
          obtener_estampa(TipoEstampa::CAVERNA_VAGONETA_CARBON),
          obtener_estampa(TipoEstampa::CAVERNA_MESA_Y_BARRIL)}},
        {SectorActual::MERCADO,
         {obtener_estampa(TipoEstampa::MERCADO_MESA_FRUTAS),
          obtener_estampa(TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO),
          obtener_estampa(TipoEstampa::MERCADO_PUESTO_IZQUIERDO),
          obtener_estampa(TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA),
          obtener_estampa(TipoEstampa::MERCADO_PLANTA_MACETA)}}};
    return ESTAMPAS_POR_SECTOR;
}

const DefinicionEstampa& CatalogoDeEstampas::obtener_estampa(TipoEstampa tipo) {
    const auto& mapa = obtener_mapa_estampas();
    auto iterador = mapa.find(tipo);
    if (iterador == mapa.end()) {
        throw std::runtime_error(
            "El tipo de estampa solicitado no se encuentra registrado en el catalogo.");
    }
    return iterador->second;
}

const std::vector<DefinicionEstampa>& CatalogoDeEstampas::listar_estampas_por_sector(
    SectorActual sector) {
    static const std::vector<DefinicionEstampa> VACIO;
    const auto& mapa = obtener_estampas_por_sector();
    auto iterador = mapa.find(sector);
    if (iterador != mapa.end()) {
        return iterador->second;
    }
    return VACIO;
}

TipoEstampa CatalogoDeEstampas::rotar_estampa(TipoEstampa tipo) {
    switch (tipo) {
        case TipoEstampa::CAMINO_RECTO_HORIZONTAL:
            return TipoEstampa::CAMINO_RECTO_VERTICAL;
        case TipoEstampa::CAMINO_RECTO_VERTICAL:
            return TipoEstampa::CAMINO_RECTO_HORIZONTAL;
        case TipoEstampa::CAMINO_UNION_T_NORTE:
            return TipoEstampa::CAMINO_UNION_T_ESTE;
        case TipoEstampa::CAMINO_UNION_T_ESTE:
            return TipoEstampa::CAMINO_UNION_T_SUR;
        case TipoEstampa::CAMINO_UNION_T_SUR:
            return TipoEstampa::CAMINO_UNION_T_OESTE;
        case TipoEstampa::CAMINO_UNION_T_OESTE:
            return TipoEstampa::CAMINO_UNION_T_NORTE;
        case TipoEstampa::CAMINO_ESQUINA_NOROESTE:
            return TipoEstampa::CAMINO_ESQUINA_NORESTE;
        case TipoEstampa::CAMINO_ESQUINA_NORESTE:
            return TipoEstampa::CAMINO_ESQUINA_SUDESTE;
        case TipoEstampa::CAMINO_ESQUINA_SUDESTE:
            return TipoEstampa::CAMINO_ESQUINA_SUDOESTE;
        case TipoEstampa::CAMINO_ESQUINA_SUDOESTE:
            return TipoEstampa::CAMINO_ESQUINA_NOROESTE;
        case TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO:
            return TipoEstampa::MERCADO_MOSTRADOR_DERECHO;
        case TipoEstampa::MERCADO_MOSTRADOR_DERECHO:
            return TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO;
        case TipoEstampa::MERCADO_PUESTO_IZQUIERDO:
            return TipoEstampa::MERCADO_PUESTO_DERECHO;
        case TipoEstampa::MERCADO_PUESTO_DERECHO:
            return TipoEstampa::MERCADO_PUESTO_IZQUIERDO;
        case TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA:
            return TipoEstampa::MERCADO_ESTANTERIA_DERECHA;
        case TipoEstampa::MERCADO_ESTANTERIA_DERECHA:
            return TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA;
        case TipoEstampa::CAVERNA_VIA_HORIZONTAL:
            return TipoEstampa::CAVERNA_VIA_VERTICAL;
        case TipoEstampa::CAVERNA_VIA_VERTICAL:
            return TipoEstampa::CAVERNA_VIA_HORIZONTAL;
        default:
            return tipo;
    }
}

bool CatalogoDeEstampas::es_tile_de_estanque(uint32_t identificador_tile) {
    switch (identificador_tile) {
        case TILE_AGUA_ESTANQUE:
        case TILE_AGUA_NENUFAR:
        case TILE_AGUA_ONDAS:
        case TILE_AGUA_ROCA:
        case TILE_AGUA_PROFUNDA_NOROESTE:
        case TILE_AGUA_PROFUNDA_NORTE:
        case TILE_AGUA_PROFUNDA_NORESTE:
        case TILE_AGUA_PROFUNDA_OESTE:
        case TILE_AGUA_PROFUNDA_SOMBRA:
        case TILE_AGUA_PROFUNDA_ESTE:
        case TILE_AGUA_PROFUNDA_SUR:
        case TILE_AGUA_BORDE_ESTE:
        case TILE_AGUA_BORDE_SUR:
        case TILE_AGUA_FONDO:
            return true;
        default:
            return false;
    }
}

bool CatalogoDeEstampas::es_estampa_decorativa(TipoEstampa tipo) {
    switch (tipo) {
        case TipoEstampa::FAROLA_URBANA:
        case TipoEstampa::MERCADO_MESA_FRUTAS:
        case TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO:
        case TipoEstampa::MERCADO_MOSTRADOR_DERECHO:
        case TipoEstampa::MERCADO_PUESTO_IZQUIERDO:
        case TipoEstampa::MERCADO_PUESTO_DERECHO:
        case TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA:
        case TipoEstampa::MERCADO_ESTANTERIA_DERECHA:
        case TipoEstampa::MERCADO_PLANTA_MACETA:
        case TipoEstampa::CAVERNA_POZO_AGUA:
        case TipoEstampa::CAVERNA_ANDAMIO_MINERO:
        case TipoEstampa::CAVERNA_CARTEL_PELIGRO:
        case TipoEstampa::CAVERNA_VAGONETA_CARBON:
        case TipoEstampa::CAVERNA_MESA_Y_BARRIL:
            return true;
        default:
            return false;
    }
}

uint32_t CatalogoDeEstampas::obtener_tile_suelo_cueva(int fila_local, int columna_local) {
    static constexpr int ANCHO_CUEVA = 3;
    static constexpr int ALTO_CUEVA = 4;
    static constexpr uint32_t TILES_SUELO_CUEVA[ALTO_CUEVA][ANCHO_CUEVA] = {
        {TILE_PASTO_PERIMETRAL, TILE_PASTO_PERIMETRAL, TILE_PASTO_PERIMETRAL},
        {TILE_CUEVA_INTERIOR_OSCURO, TILE_CUEVA_INTERIOR_OSCURO, TILE_CUEVA_INTERIOR_OSCURO},
        {TILE_CUEVA_INTERIOR_OSCURO, TILE_CUEVA_SUELO_UMBRAL, TILE_CUEVA_INTERIOR_OSCURO},
        {TILE_CUEVA_TIERRA_SALIDA, TILE_CUEVA_TIERRA_SALIDA, TILE_CUEVA_TIERRA_SALIDA}};
    if (fila_local < 0 || fila_local >= ALTO_CUEVA || columna_local < 0 ||
        columna_local >= ANCHO_CUEVA) {
        return 0;
    }
    return TILES_SUELO_CUEVA[fila_local][columna_local];
}

uint32_t CatalogoDeEstampas::obtener_tile_estructuras_cueva(int fila_local, int columna_local) {
    static constexpr int ANCHO_CUEVA = 3;
    static constexpr int ALTO_CUEVA = 4;
    static constexpr uint32_t TILES_ESTRUCTURAS_CUEVA[ALTO_CUEVA][ANCHO_CUEVA] = {
        {TILE_CUEVA_BORDE_SUPERIOR_IZQ,
         TILE_CUEVA_BORDE_SUPERIOR_MED,
         TILE_CUEVA_BORDE_SUPERIOR_DER},
        {TILE_CUEVA_PARED_MED_IZQ, TILE_CUEVA_ARCO_SUPERIOR, TILE_CUEVA_PARED_MED_DER},
        {TILE_CUEVA_PARED_INF_IZQ, 0, TILE_CUEVA_PARED_INF_DER},
        {TILE_CUEVA_BASE_IZQ, 0, TILE_CUEVA_BASE_DER}};
    if (fila_local < 0 || fila_local >= ALTO_CUEVA || columna_local < 0 ||
        columna_local >= ANCHO_CUEVA) {
        return 0;
    }
    return TILES_ESTRUCTURAS_CUEVA[fila_local][columna_local];
}
