#include "escritor_tmx.h"

#include <cstddef>
#include <fstream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

EscritorTMX::EscritorTMX(
    int columnas, int filas, int ancho_casilla_pixeles, int alto_casilla_pixeles)
    : ancho_en_casillas(columnas),
      alto_en_casillas(filas),
      ancho_de_casilla(ancho_casilla_pixeles),
      alto_de_casilla(alto_casilla_pixeles),
      tilesets(),
      orden_de_capas(),
      capas_de_tiles(),
      capas_de_objetos() {
    if (columnas <= 0 || filas <= 0 || ancho_casilla_pixeles <= 0 || alto_casilla_pixeles <= 0) {
        throw std::invalid_argument("Las dimensiones del TMX deben ser positivas.");
    }
}

void EscritorTMX::agregar_tileset(const DefinicionTilesetTMX& tileset) {
    tilesets.push_back(tileset);
}

void EscritorTMX::definir_capa_de_tiles(
    const std::string& nombre_capa, std::vector<uint32_t> casillas) {
    if (capas_de_tiles.find(nombre_capa) == capas_de_tiles.end()) {
        orden_de_capas.push_back(nombre_capa);
    }
    capas_de_tiles[nombre_capa] = std::move(casillas);
}

void EscritorTMX::agregar_objeto(
    const std::string& nombre_capa_objetos, const ObjetoMapaTMX& objeto) {
    capas_de_objetos[nombre_capa_objetos].push_back(objeto);
}

void EscritorTMX::agregar_transicion(
    const std::string& nombre_capa_objetos, int posicion_x, int posicion_y, int ancho, int alto,
    const std::string& mapa_destino, int columna_destino, int fila_destino,
    const std::string& llegada) {
    ObjetoMapaTMX transicion;
    transicion.nombre = "transicion";
    transicion.tipo = "transicion";
    transicion.posicion_x = posicion_x;
    transicion.posicion_y = posicion_y;
    transicion.ancho = ancho;
    transicion.alto = alto;
    transicion.propiedades["mapa_destino"] = mapa_destino;
    transicion.propiedades["columna_destino"] = std::to_string(columna_destino);
    transicion.propiedades["fila_destino"] = std::to_string(fila_destino);
    if (!llegada.empty()) {
        transicion.propiedades["llegada"] = llegada;
    }
    agregar_objeto(nombre_capa_objetos, transicion);
}

void EscritorTMX::agregar_llegada(
    const std::string& nombre_capa_objetos, const std::string& nombre, int columna, int fila) {
    ObjetoMapaTMX llegada;
    llegada.nombre = nombre;
    llegada.tipo = "llegada";
    llegada.posicion_x = columna * ancho_de_casilla;
    llegada.posicion_y = fila * alto_de_casilla;
    llegada.ancho = ancho_de_casilla;
    llegada.alto = alto_de_casilla;
    llegada.propiedades["tipo"] = "llegada";
    llegada.propiedades["nombre"] = nombre;
    agregar_objeto(nombre_capa_objetos, llegada);
}

void EscritorTMX::agregar_puesto(
    const std::string& nombre_capa_objetos, int posicion_x, int posicion_y, int ancho, int alto,
    const std::string& identificador_puesto, int columna_atencion, int fila_atencion,
    int columna_npc, int fila_npc, Direccion orientacion_npc, bool tiene_posicion_npc) {
    ObjetoMapaTMX puesto;
    puesto.nombre = identificador_puesto;
    puesto.tipo = "puesto";
    puesto.posicion_x = posicion_x;
    puesto.posicion_y = posicion_y;
    puesto.ancho = ancho;
    puesto.alto = alto;
    puesto.propiedades["tipo"] = "puesto";
    puesto.propiedades["id_puesto"] = identificador_puesto;
    puesto.propiedades["columna_atencion"] = std::to_string(columna_atencion);
    puesto.propiedades["fila_atencion"] = std::to_string(fila_atencion);
    if (tiene_posicion_npc) {
        puesto.propiedades["columna_npc"] = std::to_string(columna_npc);
        puesto.propiedades["fila_npc"] = std::to_string(fila_npc);
        std::string texto_orientacion = "abajo";
        switch (orientacion_npc) {
            case Direccion::ARRIBA:
                texto_orientacion = "arriba";
                break;
            case Direccion::DERECHA:
                texto_orientacion = "derecha";
                break;
            case Direccion::IZQUIERDA:
                texto_orientacion = "izquierda";
                break;
            case Direccion::ABAJO:
            default:
                break;
        }
        puesto.propiedades["orientacion_npc"] = texto_orientacion;
    }
    agregar_objeto(nombre_capa_objetos, puesto);
}

std::string EscritorTMX::escapar_xml(const std::string& texto) const {
    std::string resultado;
    resultado.reserve(texto.size());
    for (char caracter : texto) {
        switch (caracter) {
            case '&':
                resultado += "&amp;";
                break;
            case '<':
                resultado += "&lt;";
                break;
            case '>':
                resultado += "&gt;";
                break;
            case '"':
                resultado += "&quot;";
                break;
            default:
                resultado += caracter;
                break;
        }
    }
    return resultado;
}

bool EscritorTMX::guardar(const std::string& ruta_archivo_destino) const {
    std::ofstream archivo(ruta_archivo_destino);
    if (!archivo.is_open()) {
        return false;
    }

    archivo << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    archivo << "<map version=\"1.10\" tiledversion=\"1.12.2\" orientation=\"orthogonal\" "
            << "renderorder=\"right-down\" width=\"" << ancho_en_casillas << "\" height=\""
            << alto_en_casillas << "\" tilewidth=\"" << ancho_de_casilla << "\" tileheight=\""
            << alto_de_casilla << "\" infinite=\"0\">\n";

    // 1. Escribir Tilesets
    for (const DefinicionTilesetTMX& tileset : tilesets) {
        archivo << " <tileset firstgid=\"" << tileset.primer_identificador_global << "\" name=\""
                << escapar_xml(tileset.nombre) << "\" tilewidth=\"" << tileset.ancho_tile
                << "\" tileheight=\"" << tileset.alto_tile << "\" tilecount=\""
                << tileset.cantidad_de_tiles << "\" columns=\"" << tileset.cantidad_de_columnas
                << "\">\n";
        archivo << "  <image source=\"" << escapar_xml(tileset.ruta_imagen) << "\" width=\""
                << tileset.ancho_imagen << "\" height=\"" << tileset.alto_imagen << "\"/>\n";
        for (const auto& [identificador_tile, propiedades] : tileset.propiedades_de_tiles) {
            archivo << "  <tile id=\"" << identificador_tile << "\">\n";
            archivo << "   <properties>\n";
            for (const auto& [nombre_propiedad, valor_propiedad] : propiedades) {
                archivo << "    <property name=\"" << escapar_xml(nombre_propiedad) << "\" value=\""
                        << escapar_xml(valor_propiedad) << "\"/>\n";
            }
            archivo << "   </properties>\n";
            archivo << "  </tile>\n";
        }
        archivo << " </tileset>\n";
    }

    // 2. Escribir Capas de Tiles (en formato CSV legible)
    for (const std::string& nombre_capa : orden_de_capas) {
        auto iterador_capa = capas_de_tiles.find(nombre_capa);
        if (iterador_capa != capas_de_tiles.end()) {
            const std::vector<uint32_t>& datos = iterador_capa->second;
            archivo << " <layer name=\"" << escapar_xml(nombre_capa) << "\" width=\""
                    << ancho_en_casillas << "\" height=\"" << alto_en_casillas << "\">\n";
            archivo << "  <data encoding=\"csv\">\n";

            for (int fila = 0; fila < alto_en_casillas; ++fila) {
                for (int columna = 0; columna < ancho_en_casillas; ++columna) {
                    size_t indice_casilla =
                        static_cast<size_t>(fila) * static_cast<size_t>(ancho_en_casillas) +
                        static_cast<size_t>(columna);
                    uint32_t valor_gid = indice_casilla < datos.size() ? datos[indice_casilla] : 0;
                    archivo << valor_gid;

                    bool es_ultima =
                        (fila == alto_en_casillas - 1 && columna == ancho_en_casillas - 1);
                    if (!es_ultima) {
                        archivo << ",";
                    }
                }
                archivo << "\n";
            }
            archivo << "  </data>\n";
            archivo << " </layer>\n";
        }
    }

    // 3. Escribir Capas de Objetos (Transiciones, Puestos, etc.)
    int identificador_objeto = 1;
    for (const auto& par_capa_objetos : capas_de_objetos) {
        archivo << " <objectgroup name=\"" << escapar_xml(par_capa_objetos.first) << "\">\n";
        for (const ObjetoMapaTMX& objeto : par_capa_objetos.second) {
            archivo << "  <object id=\"" << identificador_objeto << "\" name=\""
                    << escapar_xml(objeto.nombre) << "\" type=\"" << escapar_xml(objeto.tipo)
                    << "\" x=\"" << objeto.posicion_x << "\" y=\"" << objeto.posicion_y
                    << "\" width=\"" << objeto.ancho << "\" height=\"" << objeto.alto << "\">\n";

            if (!objeto.propiedades.empty()) {
                archivo << "   <properties>\n";
                for (const auto& propiedad : objeto.propiedades) {
                    archivo << "    <property name=\"" << escapar_xml(propiedad.first)
                            << "\" value=\"" << escapar_xml(propiedad.second) << "\"/>\n";
                }
                archivo << "   </properties>\n";
            }
            archivo << "  </object>\n";
            identificador_objeto++;
        }
        archivo << " </objectgroup>\n";
    }

    archivo << "</map>\n";
    archivo.flush();
    return archivo.good();
}
