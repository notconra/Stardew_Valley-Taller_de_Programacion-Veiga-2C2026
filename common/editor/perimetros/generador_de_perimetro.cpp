#include "generador_de_perimetro.h"

#include <map>

#include "editor/capa_del_mapa.h"
#include "editor/catalogo_de_terrenos.h"
#include "editor/mapa_editable.h"
#include "generador_perimetro_caverna.h"
#include "generador_perimetro_granja.h"
#include "generador_perimetro_mercado.h"
#include "generador_perimetro_pueblo.h"
#include "propiedad_de_casilla.h"

void GeneradorDePerimetro::pintar_pared_bloqueante(
    MapaEditable& mapa, int columna, int fila, uint32_t tile_suelo, uint8_t propiedades_suelo,
    uint32_t tile_estructura) {
    mapa.pintar_en_capa(TipoCapa::SUELO, columna, fila, tile_suelo, propiedades_suelo);
    mapa.pintar_en_capa(
        TipoCapa::ESTRUCTURAS,
        columna,
        fila,
        tile_estructura,
        PropiedadDeCasilla::BLOQUEA);
    mapa.borrar_en_capa(TipoCapa::FRENTE, columna, fila);
}

void GeneradorDePerimetro::abrir_paso_libre(
    MapaEditable& mapa, int columna, int fila, uint32_t tile_suelo, uint8_t propiedades_suelo) {
    mapa.pintar_en_capa(TipoCapa::SUELO, columna, fila, tile_suelo, propiedades_suelo);
    mapa.borrar_en_capa(TipoCapa::ESTRUCTURAS, columna, fila);
    mapa.borrar_en_capa(TipoCapa::FRENTE, columna, fila);
}

void GeneradorDePerimetro::generar_para_sector(MapaEditable& mapa) {
    static const GeneradorPerimetroGranja granja;
    static const GeneradorPerimetroPueblo pueblo;
    static const GeneradorPerimetroMercado mercado;
    static const GeneradorPerimetroCaverna caverna;
    static const std::map<SectorActual, const GeneradorDePerimetro*> GENERADORES = {
        {SectorActual::GRANJA, &granja},
        {SectorActual::PUEBLO, &pueblo},
        {SectorActual::MERCADO, &mercado},
        {SectorActual::CAVERNA, &caverna},
    };

    auto iterador = GENERADORES.find(mapa.obtener_sector());
    if (iterador != GENERADORES.end()) {
        iterador->second->generar(mapa);
    }
}
