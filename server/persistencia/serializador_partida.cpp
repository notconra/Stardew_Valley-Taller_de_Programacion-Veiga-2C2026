#include "serializador_partida.h"

#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "escritor_binario.h"
#include "lector_binario.h"

void SerializadorPartida::escribir_ranura(
    EscritorBinario& escritor, const RanuraInventario& ranura) {
    escritor.escribir_u16(static_cast<uint16_t>(ranura.tipo));
    escritor.escribir_u16(ranura.cantidad);
    escritor.escribir_u8(static_cast<uint8_t>(ranura.calidad));
}

RanuraInventario SerializadorPartida::leer_ranura(LectorBinario& lector) {
    RanuraInventario ranura;
    ranura.tipo = static_cast<TipoItem>(lector.leer_u16());
    ranura.cantidad = lector.leer_u16();
    ranura.calidad = static_cast<Calidad>(lector.leer_u8());
    return ranura;
}

void SerializadorPartida::escribir_ranuras(
    EscritorBinario& escritor, const std::vector<RanuraInventario>& ranuras) {
    escritor.escribir_u8(static_cast<uint8_t>(ranuras.size()));
    for (const RanuraInventario& ranura : ranuras) {
        escribir_ranura(escritor, ranura);
    }
}

std::vector<RanuraInventario> SerializadorPartida::leer_ranuras(LectorBinario& lector) {
    std::vector<RanuraInventario> ranuras;
    const uint8_t cantidad = lector.leer_u8();
    ranuras.reserve(cantidad);
    for (uint8_t i = 0; i < cantidad; ++i) {
        ranuras.push_back(leer_ranura(lector));
    }
    return ranuras;
}

void SerializadorPartida::escribir_color(EscritorBinario& escritor, const ColorRGB& color) {
    escritor.escribir_u8(color.rojo);
    escritor.escribir_u8(color.verde);
    escritor.escribir_u8(color.azul);
}

ColorRGB SerializadorPartida::leer_color(LectorBinario& lector) {
    ColorRGB color;
    color.rojo = lector.leer_u8();
    color.verde = lector.leer_u8();
    color.azul = lector.leer_u8();
    return color;
}

void SerializadorPartida::escribir_apariencia(
    EscritorBinario& escritor, const AparienciaPersonaje& apariencia) {
    escritor.escribir_bool(apariencia.es_femenino);
    escritor.escribir_u8(apariencia.indice_piel);
    escribir_color(escritor, apariencia.color_ojos);
    escritor.escribir_u8(apariencia.indice_pelo);
    escribir_color(escritor, apariencia.color_pelo);
    escritor.escribir_u8(apariencia.indice_remera);
    escritor.escribir_u8(apariencia.indice_pantalon);
    escribir_color(escritor, apariencia.color_pantalon);
    escritor.escribir_u16(static_cast<uint16_t>(apariencia.indice_sombrero));
}

AparienciaPersonaje SerializadorPartida::leer_apariencia(LectorBinario& lector) {
    AparienciaPersonaje apariencia;
    apariencia.es_femenino = lector.leer_bool();
    apariencia.indice_piel = lector.leer_u8();
    apariencia.color_ojos = leer_color(lector);
    apariencia.indice_pelo = lector.leer_u8();
    apariencia.color_pelo = leer_color(lector);
    apariencia.indice_remera = lector.leer_u8();
    apariencia.indice_pantalon = lector.leer_u8();
    apariencia.color_pantalon = leer_color(lector);
    apariencia.indice_sombrero = static_cast<int16_t>(lector.leer_u16());
    return apariencia;
}

void SerializadorPartida::escribir_jugador(
    EscritorBinario& escritor, const DatosJugadorGuardado& jugador) {
    escritor.escribir_u32(jugador.id_cliente);
    escritor.escribir_u32(jugador.id_jugador);
    escritor.escribir_texto(jugador.nombre_jugador);
    escritor.escribir_texto(jugador.mapa_actual);
    escritor.escribir_double(jugador.x);
    escritor.escribir_double(jugador.y);
    escritor.escribir_u8(static_cast<uint8_t>(jugador.mirando));
    escritor.escribir_u8(jugador.ranura_activa);

    escribir_ranuras(escritor, jugador.inventario);
    escribir_apariencia(escritor, jugador.apariencia);

    escritor.escribir_u16(jugador.vida);
    escritor.escribir_u16(jugador.energia);
    escritor.escribir_u32(jugador.monedas);
    escritor.escribir_bool(jugador.tiene_mejora_de_pelea);
    escritor.escribir_bool(jugador.tiene_cama);
    escritor.escribir_texto(jugador.mapa_cama);
    escritor.escribir_u32(jugador.columna_cama);
    escritor.escribir_u32(jugador.fila_cama);

    escritor.escribir_u16(static_cast<uint16_t>(jugador.regalos_pendientes.size()));
    for (const RegaloRecibido& regalo : jugador.regalos_pendientes) {
        escritor.escribir_texto(regalo.remitente);
        escribir_ranura(escritor, regalo.item);
    }
}

DatosJugadorGuardado SerializadorPartida::leer_jugador(LectorBinario& lector) {
    DatosJugadorGuardado jugador;
    jugador.id_cliente = lector.leer_u32();
    jugador.id_jugador = lector.leer_u32();
    jugador.nombre_jugador = lector.leer_texto();
    jugador.mapa_actual = lector.leer_texto();
    jugador.x = lector.leer_double();
    jugador.y = lector.leer_double();
    jugador.mirando = static_cast<Direccion>(lector.leer_u8());
    jugador.ranura_activa = lector.leer_u8();

    jugador.inventario = leer_ranuras(lector);
    jugador.apariencia = leer_apariencia(lector);

    jugador.vida = lector.leer_u16();
    jugador.energia = lector.leer_u16();
    jugador.monedas = lector.leer_u32();
    jugador.tiene_mejora_de_pelea = lector.leer_bool();
    jugador.tiene_cama = lector.leer_bool();
    jugador.mapa_cama = lector.leer_texto();
    jugador.columna_cama = lector.leer_u32();
    jugador.fila_cama = lector.leer_u32();

    uint16_t cantidad_regalos = lector.leer_u16();
    jugador.regalos_pendientes.reserve(cantidad_regalos);
    for (uint16_t i = 0; i < cantidad_regalos; ++i) {
        RegaloRecibido regalo;
        regalo.remitente = lector.leer_texto();
        regalo.item = leer_ranura(lector);
        jugador.regalos_pendientes.push_back(regalo);
    }
    return jugador;
}

void SerializadorPartida::escribir_jugadores(
    EscritorBinario& escritor, const std::vector<DatosJugadorGuardado>& jugadores) {
    escritor.escribir_u8(static_cast<uint8_t>(jugadores.size()));
    for (const DatosJugadorGuardado& jugador : jugadores) {
        escribir_jugador(escritor, jugador);
    }
}

std::vector<DatosJugadorGuardado> SerializadorPartida::leer_jugadores(LectorBinario& lector) {
    std::vector<DatosJugadorGuardado> jugadores;
    uint8_t cantidad = lector.leer_u8();
    jugadores.reserve(cantidad);
    for (uint8_t i = 0; i < cantidad; ++i) {
        jugadores.push_back(leer_jugador(lector));
    }
    return jugadores;
}

void SerializadorPartida::escribir_mapas(
    EscritorBinario& escritor, const std::vector<DatosMapaGuardado>& mapas) {
    escritor.escribir_u16(static_cast<uint16_t>(mapas.size()));
    for (const DatosMapaGuardado& mapa : mapas) {
        escritor.escribir_texto(mapa.id_mapa);
        escritor.escribir_u32(static_cast<uint32_t>(mapa.casillas_modificadas.size()));
        for (const ModificacionCasilla& casilla : mapa.casillas_modificadas) {
            escritor.escribir_u32(casilla.columna);
            escritor.escribir_u32(casilla.fila);
            escritor.escribir_u8(casilla.propiedad);
        }
    }
}

std::vector<DatosMapaGuardado> SerializadorPartida::leer_mapas(LectorBinario& lector) {
    std::vector<DatosMapaGuardado> mapas;
    uint16_t cantidad_mapas = lector.leer_u16();
    mapas.reserve(cantidad_mapas);
    for (uint16_t indice_mapa = 0; indice_mapa < cantidad_mapas; ++indice_mapa) {
        DatosMapaGuardado mapa;
        mapa.id_mapa = lector.leer_texto();
        uint32_t cantidad_casillas = lector.leer_u32();
        mapa.casillas_modificadas.reserve(cantidad_casillas);
        for (uint32_t indice_casilla = 0; indice_casilla < cantidad_casillas; ++indice_casilla) {
            ModificacionCasilla casilla;
            casilla.columna = lector.leer_u32();
            casilla.fila = lector.leer_u32();
            casilla.propiedad = lector.leer_u8();
            mapa.casillas_modificadas.push_back(casilla);
        }
        mapas.push_back(mapa);
    }
    return mapas;
}

void SerializadorPartida::escribir_niveles_mazmorra(
    EscritorBinario& escritor, const std::vector<std::string>& niveles) {
    escritor.escribir_u8(static_cast<uint8_t>(niveles.size()));
    for (const std::string& nivel : niveles) {
        escritor.escribir_texto(nivel);
    }
}

std::vector<std::string> SerializadorPartida::leer_niveles_mazmorra(LectorBinario& lector) {
    std::vector<std::string> niveles;
    uint8_t cantidad = lector.leer_u8();
    niveles.reserve(cantidad);
    for (uint8_t i = 0; i < cantidad; ++i) {
        niveles.push_back(lector.leer_texto());
    }
    return niveles;
}

void SerializadorPartida::escribir_cofres(
    EscritorBinario& escritor, const std::vector<DatosCofreGuardado>& cofres) {
    escritor.escribir_u16(static_cast<uint16_t>(cofres.size()));
    for (const DatosCofreGuardado& cofre : cofres) {
        escritor.escribir_texto(cofre.id_mapa);
        escritor.escribir_u32(cofre.columna);
        escritor.escribir_u32(cofre.fila);
        escribir_ranuras(escritor, cofre.inventario);
    }
}

std::vector<DatosCofreGuardado> SerializadorPartida::leer_cofres(LectorBinario& lector) {
    std::vector<DatosCofreGuardado> cofres;
    uint16_t cantidad = lector.leer_u16();
    cofres.reserve(cantidad);
    for (uint16_t i = 0; i < cantidad; ++i) {
        DatosCofreGuardado cofre;
        cofre.id_mapa = lector.leer_texto();
        cofre.columna = lector.leer_u32();
        cofre.fila = lector.leer_u32();
        cofre.inventario = leer_ranuras(lector);
        cofres.push_back(cofre);
    }
    return cofres;
}

void SerializadorPartida::escribir_muebles(
    EscritorBinario& escritor, const std::vector<DatosMuebleGuardado>& muebles) {
    escritor.escribir_u16(static_cast<uint16_t>(muebles.size()));
    for (const DatosMuebleGuardado& mueble : muebles) {
        escritor.escribir_texto(mueble.id_mapa);
        escritor.escribir_u16(static_cast<uint16_t>(mueble.tipo));
        escritor.escribir_u32(mueble.columna);
        escritor.escribir_u32(mueble.fila);
    }
}

std::vector<DatosMuebleGuardado> SerializadorPartida::leer_muebles(LectorBinario& lector) {
    std::vector<DatosMuebleGuardado> muebles;
    uint16_t cantidad = lector.leer_u16();
    muebles.reserve(cantidad);
    for (uint16_t i = 0; i < cantidad; ++i) {
        DatosMuebleGuardado mueble;
        mueble.id_mapa = lector.leer_texto();
        mueble.tipo = static_cast<TipoObjeto>(lector.leer_u16());
        mueble.columna = lector.leer_u32();
        mueble.fila = lector.leer_u32();
        muebles.push_back(mueble);
    }
    return muebles;
}

void SerializadorPartida::escribir_animales(
    EscritorBinario& escritor, const std::vector<DatosAnimalGuardado>& animales) {
    escritor.escribir_u16(static_cast<uint16_t>(animales.size()));
    for (const DatosAnimalGuardado& animal : animales) {
        escritor.escribir_u32(animal.id);
        escritor.escribir_u8(static_cast<uint8_t>(animal.tipo));
        escritor.escribir_u8(animal.variante);
        escritor.escribir_u32(animal.columna);
        escritor.escribir_u32(animal.fila);
        escritor.escribir_u8(static_cast<uint8_t>(animal.mirando));
        escritor.escribir_u32(animal.dias_acumulados);
    }
}

std::vector<DatosAnimalGuardado> SerializadorPartida::leer_animales(LectorBinario& lector) {
    std::vector<DatosAnimalGuardado> animales;
    uint16_t cantidad = lector.leer_u16();
    animales.reserve(cantidad);
    for (uint16_t i = 0; i < cantidad; ++i) {
        DatosAnimalGuardado animal;
        animal.id = lector.leer_u32();
        animal.tipo = static_cast<TipoAnimal>(lector.leer_u8());
        animal.variante = lector.leer_u8();
        animal.columna = lector.leer_u32();
        animal.fila = lector.leer_u32();
        animal.mirando = static_cast<Direccion>(lector.leer_u8());
        animal.dias_acumulados = lector.leer_u32();
        animales.push_back(animal);
    }
    return animales;
}

void SerializadorPartida::escribir_vacas_para_ordeniar(
    EscritorBinario& escritor, const std::vector<uint32_t>& vacas) {
    escritor.escribir_u16(static_cast<uint16_t>(vacas.size()));
    for (uint32_t id_vaca : vacas) {
        escritor.escribir_u32(id_vaca);
    }
}

std::vector<uint32_t> SerializadorPartida::leer_vacas_para_ordeniar(LectorBinario& lector) {
    std::vector<uint32_t> vacas;
    uint16_t cantidad = lector.leer_u16();
    vacas.reserve(cantidad);
    for (uint16_t i = 0; i < cantidad; ++i) {
        vacas.push_back(lector.leer_u32());
    }
    return vacas;
}

void SerializadorPartida::escribir_cultivos(
    EscritorBinario& escritor, const std::vector<DatosCultivoGuardado>& cultivos) {
    escritor.escribir_u16(static_cast<uint16_t>(cultivos.size()));
    for (const DatosCultivoGuardado& cultivo : cultivos) {
        escritor.escribir_texto(cultivo.id_mapa);
        escritor.escribir_u32(cultivo.columna);
        escritor.escribir_u32(cultivo.fila);
        escritor.escribir_u8(static_cast<uint8_t>(cultivo.tipo));
        escritor.escribir_u16(cultivo.dias_de_crecimiento);
        escritor.escribir_bool(cultivo.madura);
        escritor.escribir_u16(cultivo.faltas);
        escritor.escribir_bool(cultivo.ya_dio_fruto);
    }
}

std::vector<DatosCultivoGuardado> SerializadorPartida::leer_cultivos(LectorBinario& lector) {
    std::vector<DatosCultivoGuardado> cultivos;
    uint16_t cantidad = lector.leer_u16();
    cultivos.reserve(cantidad);
    for (uint16_t i = 0; i < cantidad; ++i) {
        DatosCultivoGuardado cultivo;
        cultivo.id_mapa = lector.leer_texto();
        cultivo.columna = lector.leer_u32();
        cultivo.fila = lector.leer_u32();
        cultivo.tipo = static_cast<TipoCultivo>(lector.leer_u8());
        cultivo.dias_de_crecimiento = lector.leer_u16();
        cultivo.madura = lector.leer_bool();
        cultivo.faltas = lector.leer_u16();
        cultivo.ya_dio_fruto = lector.leer_bool();
        cultivos.push_back(cultivo);
    }
    return cultivos;
}

void SerializadorPartida::escribir_centro(
    EscritorBinario& escritor, const DatosCentroGuardado& centro) {
    escritor.escribir_bool(centro.terminado);
    escritor.escribir_u8(static_cast<uint8_t>(centro.lotes.size()));
    for (const DatosLoteGuardado& lote : centro.lotes) {
        escritor.escribir_u8(static_cast<uint8_t>(lote.tipo));
        escritor.escribir_bool(lote.completo);
        escritor.escribir_u32(lote.dia_completado);
        escritor.escribir_u8(static_cast<uint8_t>(lote.aportado.size()));
        for (uint32_t aportado : lote.aportado) {
            escritor.escribir_u32(aportado);
        }
    }
}

DatosCentroGuardado SerializadorPartida::leer_centro(LectorBinario& lector) {
    DatosCentroGuardado centro;
    centro.terminado = lector.leer_bool();
    uint8_t cantidad_lotes = lector.leer_u8();
    centro.lotes.reserve(cantidad_lotes);
    for (uint8_t i = 0; i < cantidad_lotes; ++i) {
        DatosLoteGuardado lote;
        lote.tipo = static_cast<TipoLote>(lector.leer_u8());
        lote.completo = lector.leer_bool();
        lote.dia_completado = lector.leer_u32();
        uint8_t cantidad_requisitos = lector.leer_u8();
        lote.aportado.reserve(cantidad_requisitos);
        for (uint8_t j = 0; j < cantidad_requisitos; ++j) {
            lote.aportado.push_back(lector.leer_u32());
        }
        centro.lotes.push_back(lote);
    }
    return centro;
}

void SerializadorPartida::serializar(std::ostream& stream, const DatosPartidaGuardada& datos) {
    EscritorBinario escritor(stream);

    escritor.escribir_bytes(FIRMA_ARCHIVO.data(), FIRMA_ARCHIVO.size());
    escritor.escribir_u16(VERSION_ACTUAL);

    escritor.escribir_texto(datos.codigo);
    escritor.escribir_texto(datos.nombre);
    escritor.escribir_texto(datos.nombre_mundo);
    escritor.escribir_u8(datos.jugadores_maximos);
    escritor.escribir_bool(datos.multijugador);
    escritor.escribir_u32(datos.mundo.dia);
    escritor.escribir_u32(datos.mundo.segundos_jugados);

    escribir_jugadores(escritor, datos.mundo.jugadores);
    escribir_mapas(escritor, datos.mundo.mapas);
    escribir_niveles_mazmorra(escritor, datos.mundo.niveles_mazmorra);
    escribir_cofres(escritor, datos.mundo.cofres);
    escribir_muebles(escritor, datos.mundo.muebles);
    escribir_animales(escritor, datos.mundo.animales);
    escribir_vacas_para_ordeniar(escritor, datos.mundo.vacas_para_ordeniar);
    escribir_cultivos(escritor, datos.mundo.cultivos);
    escribir_centro(escritor, datos.mundo.centro);
}

DatosPartidaGuardada SerializadorPartida::deserializar(std::istream& stream) {
    LectorBinario lector(stream);

    std::array<uint8_t, 4> firma{};
    lector.leer_bytes(firma.data(), firma.size());
    if (firma != FIRMA_ARCHIVO) {
        throw std::runtime_error("Firma de archivo inválida: no es un archivo de partida válido");
    }

    uint16_t version = lector.leer_u16();
    if (version < VERSION_MINIMA_SOPORTADA || version > VERSION_ACTUAL) {
        throw std::runtime_error("Versión de partida no soportada: " + std::to_string(version));
    }

    DatosPartidaGuardada datos;
    datos.codigo = lector.leer_texto();
    datos.nombre = lector.leer_texto();
    if (version >= VERSION_ACTUAL) {
        datos.nombre_mundo = lector.leer_texto();
    }
    datos.jugadores_maximos = lector.leer_u8();
    datos.multijugador = lector.leer_bool();
    datos.mundo.dia = lector.leer_u32();
    datos.mundo.segundos_jugados = lector.leer_u32();

    datos.mundo.jugadores = leer_jugadores(lector);
    datos.mundo.mapas = leer_mapas(lector);
    datos.mundo.niveles_mazmorra = leer_niveles_mazmorra(lector);
    datos.mundo.cofres = leer_cofres(lector);
    datos.mundo.muebles = leer_muebles(lector);
    datos.mundo.animales = leer_animales(lector);
    datos.mundo.vacas_para_ordeniar = leer_vacas_para_ordeniar(lector);
    datos.mundo.cultivos = leer_cultivos(lector);
    datos.mundo.centro = leer_centro(lector);

    return datos;
}

void SerializadorPartida::guardar_en_archivo(
    const std::string& ruta_archivo, const DatosPartidaGuardada& datos) {
    std::filesystem::path ruta(ruta_archivo);
    if (ruta.has_parent_path()) {
        std::filesystem::create_directories(ruta.parent_path());
    }

    std::ofstream archivo(ruta_archivo, std::ios::binary | std::ios::trunc);
    if (!archivo.is_open()) {
        throw std::runtime_error("No se pudo abrir el archivo para escritura: " + ruta_archivo);
    }

    serializar(archivo, datos);
}

DatosPartidaGuardada SerializadorPartida::cargar_desde_archivo(const std::string& ruta_archivo) {
    std::ifstream archivo(ruta_archivo, std::ios::binary);
    if (!archivo.is_open()) {
        throw std::runtime_error("No se pudo abrir el archivo para lectura: " + ruta_archivo);
    }

    return deserializar(archivo);
}
