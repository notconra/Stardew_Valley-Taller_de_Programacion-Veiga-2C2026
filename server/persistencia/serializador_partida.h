#ifndef SERIALIZADOR_PARTIDA_H
#define SERIALIZADOR_PARTIDA_H

#include <array>
#include <cstdint>
#include <istream>
#include <ostream>
#include <string>
#include <vector>

#include "datos_partida_guardada.h"

class EscritorBinario;
class LectorBinario;

class SerializadorPartida {
private:
    static constexpr std::array<uint8_t, 4> FIRMA_ARCHIVO = {'S', 'V', 'P', 'T'};
    static constexpr uint16_t VERSION_MINIMA_SOPORTADA = 10;
    static constexpr uint16_t VERSION_ACTUAL = 11;

    static void escribir_ranura(EscritorBinario& escritor, const RanuraInventario& ranura);
    static RanuraInventario leer_ranura(LectorBinario& lector);
    static void escribir_ranuras(
        EscritorBinario& escritor, const std::vector<RanuraInventario>& ranuras);
    static std::vector<RanuraInventario> leer_ranuras(LectorBinario& lector);

    static void escribir_color(EscritorBinario& escritor, const ColorRGB& color);
    static ColorRGB leer_color(LectorBinario& lector);
    static void escribir_apariencia(
        EscritorBinario& escritor, const AparienciaPersonaje& apariencia);
    static AparienciaPersonaje leer_apariencia(LectorBinario& lector);

    static void escribir_jugador(EscritorBinario& escritor, const DatosJugadorGuardado& jugador);
    static DatosJugadorGuardado leer_jugador(LectorBinario& lector);
    static void escribir_jugadores(
        EscritorBinario& escritor, const std::vector<DatosJugadorGuardado>& jugadores);
    static std::vector<DatosJugadorGuardado> leer_jugadores(LectorBinario& lector);

    static void escribir_mapas(
        EscritorBinario& escritor, const std::vector<DatosMapaGuardado>& mapas);
    static std::vector<DatosMapaGuardado> leer_mapas(LectorBinario& lector);

    static void escribir_niveles_mazmorra(
        EscritorBinario& escritor, const std::vector<std::string>& niveles);
    static std::vector<std::string> leer_niveles_mazmorra(LectorBinario& lector);

    static void escribir_cofres(
        EscritorBinario& escritor, const std::vector<DatosCofreGuardado>& cofres);
    static std::vector<DatosCofreGuardado> leer_cofres(LectorBinario& lector);

    static void escribir_muebles(
        EscritorBinario& escritor, const std::vector<DatosMuebleGuardado>& muebles);
    static std::vector<DatosMuebleGuardado> leer_muebles(LectorBinario& lector);

    static void escribir_animales(
        EscritorBinario& escritor, const std::vector<DatosAnimalGuardado>& animales);
    static std::vector<DatosAnimalGuardado> leer_animales(LectorBinario& lector);

    static void escribir_vacas_para_ordeniar(
        EscritorBinario& escritor, const std::vector<uint32_t>& vacas);
    static std::vector<uint32_t> leer_vacas_para_ordeniar(LectorBinario& lector);

    static void escribir_cultivos(
        EscritorBinario& escritor, const std::vector<DatosCultivoGuardado>& cultivos);
    static std::vector<DatosCultivoGuardado> leer_cultivos(LectorBinario& lector);

    static void escribir_centro(EscritorBinario& escritor, const DatosCentroGuardado& centro);
    static DatosCentroGuardado leer_centro(LectorBinario& lector);

public:
    SerializadorPartida() = delete;

    static void serializar(std::ostream& stream, const DatosPartidaGuardada& datos);
    static DatosPartidaGuardada deserializar(std::istream& stream);

    static void guardar_en_archivo(
        const std::string& ruta_archivo, const DatosPartidaGuardada& datos);
    static DatosPartidaGuardada cargar_desde_archivo(const std::string& ruta_archivo);
};

#endif  // SERIALIZADOR_PARTIDA_H
