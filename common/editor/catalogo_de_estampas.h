#ifndef CATALOGO_DE_ESTAMPAS_H
#define CATALOGO_DE_ESTAMPAS_H

#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "capa_del_mapa.h"
#include "catalogo_de_terrenos.h"

enum class TipoEstampa : uint8_t {
    NINGUNA = 0,
    ESTANQUE_NATURAL = 1,
    // Caminos de piedra y conexiones (Pueblo)
    CAMINO_RECTO_HORIZONTAL = 2,
    CAMINO_RECTO_VERTICAL = 3,
    CAMINO_UNION_T_NORTE = 4,
    CAMINO_UNION_T_SUR = 5,
    CAMINO_UNION_T_OESTE = 6,
    CAMINO_UNION_T_ESTE = 7,
    CAMINO_CRUZ = 8,
    CAMINO_ESQUINA_NOROESTE = 9,
    CAMINO_ESQUINA_NORESTE = 10,
    CAMINO_ESQUINA_SUDOESTE = 11,
    CAMINO_ESQUINA_SUDESTE = 12,
    FAROLA_URBANA = 13,
    // Edificios del Pueblo
    CASA_CELESTE = 15,
    TRAILER_PAM = 16,
    // Muebles y Decoración del Mercado
    MERCADO_MESA_FRUTAS = 17,
    MERCADO_MOSTRADOR_IZQUIERDO = 18,
    MERCADO_MOSTRADOR_DERECHO = 19,
    MERCADO_PUESTO_IZQUIERDO = 20,
    MERCADO_PUESTO_DERECHO = 21,
    MERCADO_ESTANTERIA_IZQUIERDA = 22,
    MERCADO_ESTANTERIA_DERECHA = 23,
    MERCADO_PLANTA_MACETA = 24,
    // Estampas y Decoración de la Mina (Caverna)
    CAVERNA_POZO_AGUA = 25,
    CAVERNA_PUENTE_MADERA = 26,
    CAVERNA_ZONA_ADOQUIN = 27,
    CAVERNA_PARCHE_TIERRA = 28,
    CAVERNA_VIA_HORIZONTAL = 29,
    CAVERNA_VIA_VERTICAL = 30,
    CAVERNA_CARTEL_PELIGRO = 32,
    CAVERNA_VAGONETA_CARBON = 33,
    CAVERNA_MESA_Y_BARRIL = 34
};

struct CasillaEstampa {
    int desplazamiento_columna = 0;
    int desplazamiento_fila = 0;
    uint32_t id_tile = 0;
    TipoCapa capa = TipoCapa::SUELO;
    uint8_t propiedades = 0;
};

struct DefinicionEstampa {
    TipoEstampa tipo = TipoEstampa::NINGUNA;
    std::string nombre;
    int ancho_casillas = 0;
    int alto_casillas = 0;
    std::vector<CasillaEstampa> casillas;
};

class LectorDeMapasTMX;

class CatalogoDeEstampas {
public:
    // Tiles de agua y ribera de estanque (spring_outdoorsTileSheet.png, firstgid = 129)
    static constexpr uint32_t TILE_AGUA_ESTANQUE = 1375;
    static constexpr uint32_t TILE_AGUA_NENUFAR = 1428;
    static constexpr uint32_t TILE_AGUA_ONDAS = 1401;
    static constexpr uint32_t TILE_AGUA_ROCA = 1451;

    static constexpr uint32_t TILE_AGUA_PROFUNDA_NOROESTE = 1372;
    static constexpr uint32_t TILE_AGUA_PROFUNDA_NORTE = 1373;
    static constexpr uint32_t TILE_AGUA_PROFUNDA_NORESTE = 1374;
    static constexpr uint32_t TILE_AGUA_PROFUNDA_OESTE = 1397;
    static constexpr uint32_t TILE_AGUA_PROFUNDA_SOMBRA = 1398;
    static constexpr uint32_t TILE_AGUA_PROFUNDA_ESTE = 1399;
    static constexpr uint32_t TILE_AGUA_PROFUNDA_SUR = 1400;
    static constexpr uint32_t TILE_AGUA_BORDE_ESTE = 1378;
    static constexpr uint32_t TILE_AGUA_BORDE_SUR = 1377;
    static constexpr uint32_t TILE_AGUA_FONDO = 1396;

    // Tile de pasto verde para el perimetro exterior de la granja (spring_outdoorsTileSheet.png)
    static constexpr uint32_t TILE_PASTO_PERIMETRAL = 304;
    static constexpr uint32_t TILE_PASTO_OSCURO_PERIMETRAL = 481;
    static constexpr uint32_t TILE_BORDE_SUR_TIERRA_GRANJA = 716;
    static constexpr uint32_t TILE_BORDE_SUR_ESQUINA_IZQ = 541;
    static constexpr uint32_t TILE_BORDE_SUR_BORDE_GRANJA = 542;
    static constexpr uint32_t TILE_BORDE_SUR_ESQUINA_DER = 544;
    static constexpr uint32_t TILE_PASO_MADERA_GRANJA = 467;
    static constexpr uint32_t TILE_PASO_TIERRA_GRANJA = 716;
    static constexpr uint32_t TILE_ACANTILADO_OESTE_FIN = 573;
    static constexpr uint32_t TILE_ACANTILADO_OESTE_PARED = 598;
    static constexpr uint32_t TILE_ACANTILADO_OESTE_ROCA = 673;
    static constexpr uint32_t TILE_ACANTILADO_OESTE_INICIO = 518;
    static constexpr uint32_t TILE_ACANTILADO_ESTE_FIN = 570;
    static constexpr uint32_t TILE_ACANTILADO_ESTE_PARED = 595;
    static constexpr uint32_t TILE_ACANTILADO_ESTE_ROCA = 670;
    static constexpr uint32_t TILE_ACANTILADO_ESTE_INICIO = 519;

    // Tiles de acantilado perimetral para la granja (spring_outdoorsTileSheet.png)
    static constexpr uint32_t TILE_ACANTILADO_NORTE_IZQ_0 = 596;
    static constexpr uint32_t TILE_ACANTILADO_NORTE_IZQ_1 = 621;
    static constexpr uint32_t TILE_ACANTILADO_NORTE_IZQ_2 = 646;
    static constexpr uint32_t TILE_ACANTILADO_NORTE_IZQ_3 = 671;
    static constexpr uint32_t TILE_ACANTILADO_NORTE_FILA_0 = 597;
    static constexpr uint32_t TILE_ACANTILADO_NORTE_FILA_1 = 622;
    static constexpr uint32_t TILE_ACANTILADO_NORTE_FILA_2 = 647;
    static constexpr uint32_t TILE_ACANTILADO_NORTE_FILA_3 = 672;
    static constexpr uint32_t TILE_ACANTILADO_NORTE_DER_0 = 598;
    static constexpr uint32_t TILE_ACANTILADO_NORTE_DER_1 = 623;
    static constexpr uint32_t TILE_ACANTILADO_NORTE_DER_2 = 648;
    static constexpr uint32_t TILE_ACANTILADO_NORTE_DER_3 = 673;
    static constexpr uint32_t TILE_ACANTILADO_OESTE_A = 523;
    static constexpr uint32_t TILE_ACANTILADO_OESTE_B = 548;
    static constexpr uint32_t TILE_ACANTILADO_ESTE_A = 520;
    static constexpr uint32_t TILE_ACANTILADO_ESTE_B = 545;

    // Tiles de entrada de cueva normal en acantilado norte (3x4, spring_outdoorsTileSheet.png)
    static constexpr uint32_t TILE_CUEVA_INTERIOR_OSCURO = 346;
    static constexpr uint32_t TILE_CUEVA_SUELO_UMBRAL = 638;
    static constexpr uint32_t TILE_CUEVA_TIERRA_SALIDA = 589;
    static constexpr uint32_t TILE_CUEVA_BORDE_SUPERIOR_IZQ = 1762;
    static constexpr uint32_t TILE_CUEVA_BORDE_SUPERIOR_MED = 1763;
    static constexpr uint32_t TILE_CUEVA_BORDE_SUPERIOR_DER = 1764;
    static constexpr uint32_t TILE_CUEVA_PARED_MED_IZQ = 1787;
    static constexpr uint32_t TILE_CUEVA_ARCO_SUPERIOR = 1788;
    static constexpr uint32_t TILE_CUEVA_PARED_MED_DER = 1789;
    static constexpr uint32_t TILE_CUEVA_PARED_INF_IZQ = 1812;
    static constexpr uint32_t TILE_CUEVA_PARED_INF_DER = 1814;
    static constexpr uint32_t TILE_CUEVA_BASE_IZQ = 1837;
    static constexpr uint32_t TILE_CUEVA_BASE_DER = 1839;

    // Tiles de caminos de adoquín (spring_town.png, columnas 32, firstgid = 1)
    static constexpr uint32_t TILE_PUEBLO_CAMINO_BORDE_NORTE = 610;
    static constexpr uint32_t TILE_PUEBLO_CAMINO_BORDE_SUR = 674;
    static constexpr uint32_t TILE_PUEBLO_CAMINO_BORDE_OESTE = 641;
    static constexpr uint32_t TILE_PUEBLO_CAMINO_BORDE_ESTE = 643;
    static constexpr uint32_t TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NOROESTE = 609;
    static constexpr uint32_t TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NORESTE = 611;
    static constexpr uint32_t TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_SUDOESTE = 673;
    static constexpr uint32_t TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_SUDESTE = 675;
    static constexpr uint32_t TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NOROESTE = 706;
    static constexpr uint32_t TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NORESTE = 705;
    static constexpr uint32_t TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_SUDOESTE = 707;
    static constexpr uint32_t TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_SUDESTE = 739;

    // Tiles de valla perimetral de pueblo (spring_town.png)
    // Puntas / piquetes superiores (capa Frente):
    static constexpr uint32_t TILE_VALLA_PUEBLO_PUNTA_NOROESTE = 801;
    static constexpr uint32_t TILE_VALLA_PUEBLO_PUNTAS_NORTE = 802;
    static constexpr uint32_t TILE_VALLA_PUEBLO_PUNTA_NORESTE = 803;
    static constexpr uint32_t TILE_VALLA_PUEBLO_PUNTA_SUDOESTE = 801;
    static constexpr uint32_t TILE_VALLA_PUEBLO_PUNTAS_SUR = 802;
    static constexpr uint32_t TILE_VALLA_PUEBLO_PUNTA_SUDESTE = 803;

    // Base inferior / postes (capa Estructuras, bloquea):
    static constexpr uint32_t TILE_VALLA_PUEBLO_ESQUINA_NOROESTE = 833;
    static constexpr uint32_t TILE_VALLA_PUEBLO_RIEL_NORTE = 834;
    static constexpr uint32_t TILE_VALLA_PUEBLO_ESQUINA_NORESTE = 835;
    static constexpr uint32_t TILE_VALLA_PUEBLO_POSTE_OESTE = 865;
    static constexpr uint32_t TILE_VALLA_PUEBLO_POSTE_ESTE = 867;
    static constexpr uint32_t TILE_VALLA_PUEBLO_ESQUINA_SUDOESTE = 833;
    static constexpr uint32_t TILE_VALLA_PUEBLO_RIEL_SUR = 834;
    static constexpr uint32_t TILE_VALLA_PUEBLO_ESQUINA_SUDESTE = 835;

    static const DefinicionEstampa* buscar_estampa(TipoEstampa tipo);
    static const DefinicionEstampa& obtener_estampa(TipoEstampa tipo);
    static const std::vector<DefinicionEstampa>& listar_estampas_por_sector(SectorActual sector);
    static TipoEstampa rotar_estampa(TipoEstampa tipo);
    static bool es_tile_de_estanque(uint32_t identificador_tile);
    static bool es_estampa_decorativa(TipoEstampa tipo);
    static uint32_t obtener_tile_suelo_cueva(int fila_local, int columna_local);
    static uint32_t obtener_tile_estructuras_cueva(int fila_local, int columna_local);

private:
    struct RegistroEstampa {
        TipoEstampa tipo;
        const char* nombre;
        const char* archivo_tmx;
        uint8_t propiedades_suelo;
    };

    static constexpr const char* DIRECTORIO_ESTAMPAS = "Assets/Estampas/";
    static constexpr const char* CAPA_SUELO_TMX = "Back";
    static constexpr const char* CAPA_ESTRUCTURAS_TMX = "Buildings";
    static constexpr const char* CAPA_FRENTE_TMX = "Front";

    static constexpr std::array<uint32_t, 14> TILES_ESTANQUE = {
        TILE_AGUA_ESTANQUE,
        TILE_AGUA_NENUFAR,
        TILE_AGUA_ONDAS,
        TILE_AGUA_ROCA,
        TILE_AGUA_PROFUNDA_NOROESTE,
        TILE_AGUA_PROFUNDA_NORTE,
        TILE_AGUA_PROFUNDA_NORESTE,
        TILE_AGUA_PROFUNDA_OESTE,
        TILE_AGUA_PROFUNDA_SOMBRA,
        TILE_AGUA_PROFUNDA_ESTE,
        TILE_AGUA_PROFUNDA_SUR,
        TILE_AGUA_BORDE_ESTE,
        TILE_AGUA_BORDE_SUR,
        TILE_AGUA_FONDO};

    static constexpr std::array<TipoEstampa, 13> ESTAMPAS_DECORATIVAS = {
        TipoEstampa::FAROLA_URBANA,
        TipoEstampa::MERCADO_MESA_FRUTAS,
        TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO,
        TipoEstampa::MERCADO_MOSTRADOR_DERECHO,
        TipoEstampa::MERCADO_PUESTO_IZQUIERDO,
        TipoEstampa::MERCADO_PUESTO_DERECHO,
        TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA,
        TipoEstampa::MERCADO_ESTANTERIA_DERECHA,
        TipoEstampa::MERCADO_PLANTA_MACETA,
        TipoEstampa::CAVERNA_POZO_AGUA,
        TipoEstampa::CAVERNA_CARTEL_PELIGRO,
        TipoEstampa::CAVERNA_VAGONETA_CARBON,
        TipoEstampa::CAVERNA_MESA_Y_BARRIL};

    static void agregar_casillas_de_capa(
        DefinicionEstampa& estampa, const LectorDeMapasTMX& lector,
        const std::string& nombre_capa_tmx, TipoCapa capa_destino, uint8_t propiedades);
    static DefinicionEstampa cargar_estampa_desde_tmx(const RegistroEstampa& registro);
    static const std::map<TipoEstampa, DefinicionEstampa>& obtener_mapa_estampas();
    static const std::map<SectorActual, std::vector<DefinicionEstampa>>&
    obtener_estampas_por_sector();
    static const std::map<TipoEstampa, TipoEstampa>& obtener_siguiente_rotacion();
};

#endif  // CATALOGO_DE_ESTAMPAS_H
