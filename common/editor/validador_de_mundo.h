#ifndef VALIDADOR_DE_MUNDO_H
#define VALIDADOR_DE_MUNDO_H

#include <array>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "definicion_de_mundo.h"
#include "tipo_entidad.h"

struct ErrorValidacion {
    std::string mensaje;
    int indice_sector = -1;
};

struct ResultadoValidacion {
    bool es_valido;
    std::vector<ErrorValidacion> errores;

    ResultadoValidacion();
    void agregar_error(const std::string& error, int indice_sector = -1);
};

class ValidadorDeMundo {
private:
    struct PuertaDeEdificio {
        int desplazamiento_columna;
        int desplazamiento_fila;
        int ancho_puerta;
    };

    struct PuestoRequerido {
        TipoEntidad tipo;
        const char* nombre;
    };

    struct MensajesEdificio {
        const char* falta;
        const char* puerta_bloqueada;
        const char* sin_acceso;
    };

    struct MensajesTransicionBorde {
        const char* falta;
        const char* duplicada;
        const char* borde_invalido;
    };

    static constexpr int INDICE_SECTOR_GRANJA = 0;
    static constexpr int INDICE_SECTOR_PUEBLO = 1;
    static constexpr int INDICE_SECTOR_MERCADO = 2;
    static constexpr int INDICE_PRIMER_SECTOR_CAVERNA = 3;

    static constexpr int COLUMNA_PUERTA_CABANIA = 5;
    static constexpr int FILA_PUERTA_CABANIA = 7;
    static constexpr int COLUMNA_PUERTA_ENTRADA_CAVERNA = 1;
    static constexpr int FILA_PUERTA_ENTRADA_CAVERNA = 3;
    static constexpr int COLUMNA_PUERTA_CENTRO_COMUNITARIO = 5;
    static constexpr int FILA_PUERTA_CENTRO_COMUNITARIO = 9;
    static constexpr int COLUMNA_PUERTA_MERCADO = 5;
    static constexpr int FILA_PUERTA_MERCADO = 9;

    static constexpr std::array<int, 4> DESPLAZAMIENTOS_COLUMNA = {0, 0, 1, -1};
    static constexpr std::array<int, 4> DESPLAZAMIENTOS_FILA = {1, -1, 0, 0};

    static constexpr std::array<PuestoRequerido, 4> PUESTOS_MERCADO = {{
        {TipoEntidad::PUESTO_MARNIE, "Marnie"},
        {TipoEntidad::PUESTO_CLINT, "Clint"},
        {TipoEntidad::PUESTO_PIERRE, "Pierre"},
        {TipoEntidad::PUESTO_ROBIN, "Robin"},
    }};

    static const std::map<TipoEntidad, PuertaDeEdificio>& obtener_puertas_por_tipo();
    static std::vector<std::pair<int, int>> recolectar_perimetro_entidad(
        const EntidadDelMapa& entidad);
    static bool tiene_acceso_perimetral_transitable(
        const MapaEditable& mapa, const EntidadDelMapa& entidad);
    static bool casilla_puerta_transitable(const MapaEditable& mapa, const EntidadDelMapa& entidad);
    static bool calcular_casilla_llegada_borde(
        const MapaEditable& mapa, const EntidadDelMapa& transicion, int& columna_llegada,
        int& fila_llegada);
    static bool existe_camino_desde_casillas(
        const MapaEditable& mapa, const std::vector<std::pair<int, int>>& casillas_inicio,
        const EntidadDelMapa& destino);
    static bool existe_camino_transitable(
        const MapaEditable& mapa, const EntidadDelMapa& origen, const EntidadDelMapa& destino);
    static bool existe_camino_desde_coordenada(
        const MapaEditable& mapa, int columna_inicio, int fila_inicio,
        const EntidadDelMapa& destino);
    static bool tiene_entrada_de_nivel_libre(
        const MapaEditable& mapa, const EntidadDelMapa& salida, const EntidadDelMapa& escalera);

    static std::vector<EntidadDelMapa> validar_edificio_requerido(
        const MapaEditable& mapa, TipoEntidad tipo, int indice_sector,
        const MensajesEdificio& mensajes, ResultadoValidacion& resultado);
    static bool validar_transicion_de_borde(
        const MapaEditable& mapa, TipoEntidad tipo, int indice_sector,
        const MensajesTransicionBorde& mensajes, int& columna_llegada, int& fila_llegada,
        ResultadoValidacion& resultado);

    static void validar_granja(const MapaEditable& granja, ResultadoValidacion& resultado);
    static void validar_pueblo(const MapaEditable& pueblo, ResultadoValidacion& resultado);
    static void validar_mercado(const MapaEditable& mercado, ResultadoValidacion& resultado);
    static void validar_cavernas(const DefinicionDeMundo& mundo, ResultadoValidacion& resultado);

public:
    ValidadorDeMundo() = delete;

    static ResultadoValidacion validar(const DefinicionDeMundo& mundo);
};

#endif  // VALIDADOR_DE_MUNDO_H
