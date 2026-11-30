#include "casilla_del_mapa.h"

CasillaDelMapa::CasillaDelMapa()
    : identificador_de_tile(0), mascara_de_propiedades(PropiedadDeCasilla::NINGUNA) {
}

CasillaDelMapa::CasillaDelMapa(uint32_t id_tile, uint8_t propiedades)
    : identificador_de_tile(id_tile), mascara_de_propiedades(propiedades) {
}

uint32_t CasillaDelMapa::obtener_id_tile() const {
    return identificador_de_tile;
}

uint8_t CasillaDelMapa::obtener_propiedades() const {
    return mascara_de_propiedades;
}

bool CasillaDelMapa::tiene_propiedad(uint8_t propiedad) const {
    return (mascara_de_propiedades & propiedad) != 0;
}

bool CasillaDelMapa::es_transitable() const {
    return (mascara_de_propiedades & PropiedadDeCasilla::BLOQUEA) == 0;
}
