#include "tipo_herramienta_editor.h"

#include <map>
#include <string>

#include "tipo_entidad.h"

struct DimensionesEntidad {
    int ancho;
    int alto;
};

static constexpr int DIMENSION_POR_DEFECTO = 1;
static constexpr int ANCHO_CABANIA = 9;
static constexpr int ALTO_CABANIA = 9;
static constexpr int ANCHO_ENTRADA_CAVERNA = 3;
static constexpr int ALTO_ENTRADA_CAVERNA = 4;
static constexpr int ANCHO_PUESTO = 1;
static constexpr int ALTO_PUESTO = 1;
static constexpr int ANCHO_CENTRO_COMUNITARIO = 12;
static constexpr int ALTO_CENTRO_COMUNITARIO = 10;
static constexpr int ANCHO_MERCADO = 10;
static constexpr int ALTO_MERCADO = 10;
static constexpr int ANCHO_ESCALERA = 1;
static constexpr int ALTO_ESCALERA = 1;
static constexpr int ANCHO_SALIDA_CAVERNA = 1;
static constexpr int ALTO_SALIDA_CAVERNA = 1;
static constexpr int ANCHO_TRANSICION = 1;
static constexpr int ALTO_TRANSICION = 2;

const std::string& ConfiguracionEntidadesEditor::obtener_nombre(TipoEntidad entidad) {
    static const std::string NOMBRE_DESCONOCIDA = "Desconocida";
    static const std::map<TipoEntidad, std::string> NOMBRES_ENTIDADES = {
        {TipoEntidad::CABANIA, "Cabaña"},
        {TipoEntidad::ENTRADA_CAVERNA, "Entrada Caverna"},
        {TipoEntidad::PUESTO_MARNIE, "Puesto Marnie"},
        {TipoEntidad::PUESTO_CLINT, "Puesto Clint"},
        {TipoEntidad::PUESTO_PIERRE, "Puesto Pierre"},
        {TipoEntidad::PUESTO_ROBIN, "Puesto Robin"},
        {TipoEntidad::CENTRO_COMUNITARIO, "Centro Comunitario"},
        {TipoEntidad::MERCADO, "Mercado"},
        {TipoEntidad::ESCALERA_NIVEL, "Escalera Mazmorra"},
        {TipoEntidad::SALIDA_CAVERNA, "Salida Caverna"},
        {TipoEntidad::TRANSICION_PUEBLO, "Salida a Pueblo"},
        {TipoEntidad::TRANSICION_GRANJA, "Salida a Granja"}};

    auto iterador = NOMBRES_ENTIDADES.find(entidad);
    if (iterador != NOMBRES_ENTIDADES.end()) {
        return iterador->second;
    }
    return NOMBRE_DESCONOCIDA;
}

void ConfiguracionEntidadesEditor::consultar_dimensiones_por_defecto(
    TipoEntidad entidad, int& ancho, int& alto) {
    static const std::map<TipoEntidad, DimensionesEntidad> DIMENSIONES_ENTIDADES = {
        {TipoEntidad::CABANIA, {ANCHO_CABANIA, ALTO_CABANIA}},
        {TipoEntidad::ENTRADA_CAVERNA, {ANCHO_ENTRADA_CAVERNA, ALTO_ENTRADA_CAVERNA}},
        {TipoEntidad::PUESTO_MARNIE, {ANCHO_PUESTO, ALTO_PUESTO}},
        {TipoEntidad::PUESTO_CLINT, {ANCHO_PUESTO, ALTO_PUESTO}},
        {TipoEntidad::PUESTO_PIERRE, {ANCHO_PUESTO, ALTO_PUESTO}},
        {TipoEntidad::PUESTO_ROBIN, {ANCHO_PUESTO, ALTO_PUESTO}},
        {TipoEntidad::CENTRO_COMUNITARIO, {ANCHO_CENTRO_COMUNITARIO, ALTO_CENTRO_COMUNITARIO}},
        {TipoEntidad::MERCADO, {ANCHO_MERCADO, ALTO_MERCADO}},
        {TipoEntidad::ESCALERA_NIVEL, {ANCHO_ESCALERA, ALTO_ESCALERA}},
        {TipoEntidad::SALIDA_CAVERNA, {ANCHO_SALIDA_CAVERNA, ALTO_SALIDA_CAVERNA}},
        {TipoEntidad::TRANSICION_PUEBLO, {ANCHO_TRANSICION, ALTO_TRANSICION}},
        {TipoEntidad::TRANSICION_GRANJA, {ANCHO_TRANSICION, ALTO_TRANSICION}}};

    auto iterador = DIMENSIONES_ENTIDADES.find(entidad);
    if (iterador != DIMENSIONES_ENTIDADES.end()) {
        ancho = iterador->second.ancho;
        alto = iterador->second.alto;
    } else {
        ancho = DIMENSION_POR_DEFECTO;
        alto = DIMENSION_POR_DEFECTO;
    }
}

bool ConfiguracionEntidadesEditor::es_puesto_comerciante(TipoEntidad entidad) {
    switch (entidad) {
        case TipoEntidad::PUESTO_MARNIE:
        case TipoEntidad::PUESTO_CLINT:
        case TipoEntidad::PUESTO_PIERRE:
        case TipoEntidad::PUESTO_ROBIN:
            return true;
        default:
            return false;
    }
}
