#include "validador_de_mundo.h"

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

ResultadoValidacion::ResultadoValidacion() : es_valido(true) {
}

void ResultadoValidacion::agregar_error(const std::string& error, int indice_sector) {
    es_valido = false;
    errores.push_back(ErrorValidacion{error, indice_sector});
}

const std::map<TipoEntidad, ValidadorDeMundo::PuertaDeEdificio>&
ValidadorDeMundo::obtener_puertas_por_tipo() {
    static const std::map<TipoEntidad, PuertaDeEdificio> PUERTAS_POR_TIPO = {
        {TipoEntidad::CABANIA, {COLUMNA_PUERTA_CABANIA, FILA_PUERTA_CABANIA, 1}},
        {TipoEntidad::ENTRADA_CAVERNA,
         {COLUMNA_PUERTA_ENTRADA_CAVERNA, FILA_PUERTA_ENTRADA_CAVERNA, 1}},
        {TipoEntidad::CENTRO_COMUNITARIO,
         {COLUMNA_PUERTA_CENTRO_COMUNITARIO, FILA_PUERTA_CENTRO_COMUNITARIO, 2}},
        {TipoEntidad::MERCADO, {COLUMNA_PUERTA_MERCADO, FILA_PUERTA_MERCADO, 2}}};
    return PUERTAS_POR_TIPO;
}

std::vector<std::pair<int, int>> ValidadorDeMundo::recolectar_perimetro_entidad(
    const EntidadDelMapa& entidad) {
    int columna_origen = 0;
    int fila_origen = 0;
    entidad.consultar_origen(columna_origen, fila_origen);
    int ancho = 0;
    int alto = 0;
    entidad.consultar_dimensiones(ancho, alto);

    std::vector<std::pair<int, int>> perimetro;
    perimetro.reserve(static_cast<size_t>(ancho * 2 + alto * 2));

    for (int columna = columna_origen; columna < columna_origen + ancho; ++columna) {
        perimetro.push_back({columna, fila_origen + alto});
    }
    for (int columna = columna_origen; columna < columna_origen + ancho; ++columna) {
        perimetro.push_back({columna, fila_origen - 1});
    }
    for (int fila = fila_origen; fila < fila_origen + alto; ++fila) {
        perimetro.push_back({columna_origen - 1, fila});
    }
    for (int fila = fila_origen; fila < fila_origen + alto; ++fila) {
        perimetro.push_back({columna_origen + ancho, fila});
    }
    return perimetro;
}

bool ValidadorDeMundo::tiene_acceso_perimetral_transitable(
    const MapaEditable& mapa, const EntidadDelMapa& entidad) {
    for (const auto& casilla : recolectar_perimetro_entidad(entidad)) {
        if (mapa.esta_dentro(casilla.first, casilla.second) &&
            mapa.casilla_es_transitable(casilla.first, casilla.second)) {
            return true;
        }
    }
    return false;
}

bool ValidadorDeMundo::casilla_puerta_transitable(
    const MapaEditable& mapa, const EntidadDelMapa& entidad) {
    const auto& puertas_por_tipo = obtener_puertas_por_tipo();
    auto iterador = puertas_por_tipo.find(entidad.obtener_tipo());
    if (iterador == puertas_por_tipo.end()) {
        return false;
    }

    int columna_origen = 0;
    int fila_origen = 0;
    entidad.consultar_origen(columna_origen, fila_origen);
    int ancho = 0;
    int alto = 0;
    entidad.consultar_dimensiones(ancho, alto);

    int columna_puerta = columna_origen + iterador->second.desplazamiento_columna;
    int fila_puerta = fila_origen + iterador->second.desplazamiento_fila;
    int fila_frente = fila_origen + alto;

    if (!mapa.esta_dentro(columna_puerta, fila_puerta)) {
        return false;
    }

    for (int offset = 0; offset < iterador->second.ancho_puerta; ++offset) {
        int columna_frente = columna_puerta + offset;
        if (mapa.esta_dentro(columna_frente, fila_frente) &&
            mapa.casilla_es_transitable(columna_frente, fila_frente)) {
            return true;
        }
    }
    return false;
}

bool ValidadorDeMundo::calcular_casilla_llegada_borde(
    const MapaEditable& mapa, const EntidadDelMapa& transicion, int& columna_llegada,
    int& fila_llegada) {
    int columna = 0;
    int fila = 0;
    int ancho = 0;
    int alto = 0;
    transicion.consultar_origen(columna, fila);
    transicion.consultar_dimensiones(ancho, alto);

    int total_columnas = mapa.obtener_cantidad_de_columnas();
    int total_filas = mapa.obtener_cantidad_de_filas();

    bool es_borde_oeste =
        (columna == 0 && ancho == 1 && alto == 2 && fila >= 2 && fila <= total_filas - 4);
    bool es_borde_este =
        (columna == total_columnas - 1 && ancho == 1 && alto == 2 && fila >= 2 &&
         fila <= total_filas - 4);
    bool es_borde_norte =
        (fila == 0 && ancho == 2 && alto == 1 && columna >= 1 && columna <= total_columnas - 3);
    bool es_borde_sur =
        (fila == total_filas - 1 && ancho == 2 && alto == 1 && columna >= 1 &&
         columna <= total_columnas - 3);

    if (es_borde_oeste) {
        columna_llegada = 1;
        fila_llegada = fila + 1;
    } else if (es_borde_este) {
        columna_llegada = total_columnas - 2;
        fila_llegada = fila + 1;
    } else if (es_borde_norte) {
        columna_llegada = columna;
        fila_llegada = 2;
    } else if (es_borde_sur) {
        columna_llegada = columna;
        fila_llegada = total_filas - 2;
    } else {
        return false;
    }

    return mapa.esta_dentro(columna_llegada, fila_llegada) &&
           mapa.casilla_es_transitable(columna_llegada, fila_llegada);
}

bool ValidadorDeMundo::existe_camino_desde_casillas(
    const MapaEditable& mapa, const std::vector<std::pair<int, int>>& casillas_inicio,
    const EntidadDelMapa& destino) {
    if (casillas_inicio.empty()) {
        return false;
    }

    int total_columnas = mapa.obtener_cantidad_de_columnas();
    int total_filas = mapa.obtener_cantidad_de_filas();
    if (total_columnas <= 0 || total_filas <= 0) {
        return false;
    }

    std::vector<uint8_t> visitados(
        static_cast<size_t>(total_filas) * static_cast<size_t>(total_columnas),
        0);
    std::vector<std::pair<int, int>> cola;
    for (const auto& casilla : casillas_inicio) {
        int columna_inicio = casilla.first;
        int fila_inicio = casilla.second;
        if (mapa.esta_dentro(columna_inicio, fila_inicio) &&
            mapa.casilla_es_transitable(columna_inicio, fila_inicio)) {
            size_t indice_casilla =
                static_cast<size_t>(fila_inicio) * static_cast<size_t>(total_columnas) +
                static_cast<size_t>(columna_inicio);
            if (visitados[indice_casilla] == 0) {
                visitados[indice_casilla] = 1;
                cola.push_back({columna_inicio, fila_inicio});
            }
        }
    }

    size_t indice_cola = 0;
    while (indice_cola < cola.size()) {
        int columna_actual = cola[indice_cola].first;
        int fila_actual = cola[indice_cola].second;
        indice_cola++;

        if (destino.ocupa_casilla(columna_actual, fila_actual) ||
            destino.ocupa_casilla(columna_actual + 1, fila_actual) ||
            destino.ocupa_casilla(columna_actual - 1, fila_actual) ||
            destino.ocupa_casilla(columna_actual, fila_actual + 1) ||
            destino.ocupa_casilla(columna_actual, fila_actual - 1)) {
            return true;
        }

        for (size_t direccion = 0; direccion < DESPLAZAMIENTOS_COLUMNA.size(); ++direccion) {
            int nueva_columna = columna_actual + DESPLAZAMIENTOS_COLUMNA[direccion];
            int nueva_fila = fila_actual + DESPLAZAMIENTOS_FILA[direccion];
            if (!mapa.esta_dentro(nueva_columna, nueva_fila)) {
                continue;
            }
            size_t indice_vecino =
                static_cast<size_t>(nueva_fila) * static_cast<size_t>(total_columnas) +
                static_cast<size_t>(nueva_columna);
            if (visitados[indice_vecino] == 0 &&
                mapa.casilla_es_transitable(nueva_columna, nueva_fila)) {
                visitados[indice_vecino] = 1;
                cola.push_back({nueva_columna, nueva_fila});
            }
        }
    }

    return false;
}

bool ValidadorDeMundo::existe_camino_transitable(
    const MapaEditable& mapa, const EntidadDelMapa& origen, const EntidadDelMapa& destino) {
    if (!tiene_acceso_perimetral_transitable(mapa, origen) ||
        !tiene_acceso_perimetral_transitable(mapa, destino)) {
        return false;
    }

    return existe_camino_desde_casillas(mapa, recolectar_perimetro_entidad(origen), destino);
}

bool ValidadorDeMundo::existe_camino_desde_coordenada(
    const MapaEditable& mapa, int columna_inicio, int fila_inicio, const EntidadDelMapa& destino) {
    return existe_camino_desde_casillas(mapa, {{columna_inicio, fila_inicio}}, destino);
}

bool ValidadorDeMundo::tiene_entrada_de_nivel_libre(
    const MapaEditable& mapa, const EntidadDelMapa& salida, const EntidadDelMapa& escalera) {
    int columna_salida = 0;
    int fila_salida = 0;
    salida.consultar_origen(columna_salida, fila_salida);

    for (size_t direccion = 0; direccion < DESPLAZAMIENTOS_COLUMNA.size(); ++direccion) {
        int columna_adyacente = columna_salida + DESPLAZAMIENTOS_COLUMNA[direccion];
        int fila_adyacente = fila_salida + DESPLAZAMIENTOS_FILA[direccion];
        if (mapa.esta_dentro(columna_adyacente, fila_adyacente) &&
            mapa.casilla_es_transitable(columna_adyacente, fila_adyacente) &&
            !escalera.ocupa_casilla(columna_adyacente, fila_adyacente)) {
            return true;
        }
    }
    return false;
}

std::vector<EntidadDelMapa> ValidadorDeMundo::validar_edificio_requerido(
    const MapaEditable& mapa, TipoEntidad tipo, int indice_sector, const MensajesEdificio& mensajes,
    ResultadoValidacion& resultado) {
    std::vector<EntidadDelMapa> entidades = mapa.listar_entidades_por_tipo(tipo);
    if (entidades.empty()) {
        resultado.agregar_error(mensajes.falta, indice_sector);
        return entidades;
    }

    if (!casilla_puerta_transitable(mapa, entidades[0])) {
        resultado.agregar_error(mensajes.puerta_bloqueada, indice_sector);
    } else if (!tiene_acceso_perimetral_transitable(mapa, entidades[0])) {
        resultado.agregar_error(mensajes.sin_acceso, indice_sector);
    }
    return entidades;
}

bool ValidadorDeMundo::validar_transicion_de_borde(
    const MapaEditable& mapa, TipoEntidad tipo, int indice_sector,
    const MensajesTransicionBorde& mensajes, int& columna_llegada, int& fila_llegada,
    ResultadoValidacion& resultado) {
    std::vector<EntidadDelMapa> transiciones = mapa.listar_entidades_por_tipo(tipo);
    if (transiciones.empty()) {
        resultado.agregar_error(mensajes.falta, indice_sector);
        return false;
    }
    if (transiciones.size() > 1) {
        resultado.agregar_error(mensajes.duplicada, indice_sector);
        return false;
    }
    if (!calcular_casilla_llegada_borde(mapa, transiciones[0], columna_llegada, fila_llegada)) {
        resultado.agregar_error(mensajes.borde_invalido, indice_sector);
        return false;
    }
    return true;
}

void ValidadorDeMundo::validar_granja(const MapaEditable& granja, ResultadoValidacion& resultado) {
    if (granja.obtener_cantidad_de_columnas() < MapaEditable::MINIMO_COLUMNAS_TOTALES_GRANJA ||
        granja.obtener_cantidad_de_filas() < MapaEditable::MINIMO_FILAS_TOTALES_GRANJA) {
        resultado.agregar_error(
            "La granja es demasiado chica. Las dimensiones mínimas con perímetro son " +
                std::to_string(MapaEditable::MINIMO_COLUMNAS_TOTALES_GRANJA) + "x" +
                std::to_string(MapaEditable::MINIMO_FILAS_TOTALES_GRANJA) +
                " casillas para poder albergar la cabaña y la entrada de la caverna sin "
                "solapamientos.",
            INDICE_SECTOR_GRANJA);
    }

    std::vector<EntidadDelMapa> cabanias = validar_edificio_requerido(
        granja,
        TipoEntidad::CABANIA,
        INDICE_SECTOR_GRANJA,
        MensajesEdificio{
            "Falta la cabaña del jugador en la granja.",
            "La puerta de entrada de la cabaña está bloqueada por agua u obstáculos.",
            "La cabaña está totalmente rodeada por obstáculos: no se puede acceder a ella."},
        resultado);

    std::vector<EntidadDelMapa> entradas_caverna = validar_edificio_requerido(
        granja,
        TipoEntidad::ENTRADA_CAVERNA,
        INDICE_SECTOR_GRANJA,
        MensajesEdificio{
            "Falta la entrada a la caverna en la granja.",
            "La puerta de entrada a la caverna está bloqueada por obstáculos.",
            "La entrada a la caverna está totalmente bloqueada por obstáculos."},
        resultado);

    if (!cabanias.empty() && !entradas_caverna.empty() &&
        !existe_camino_transitable(granja, cabanias[0], entradas_caverna[0])) {
        resultado.agregar_error(
            "No existe un camino transitable entre la cabaña y la entrada a la caverna.",
            INDICE_SECTOR_GRANJA);
    }

    int columna_acceso_pueblo = 0;
    int fila_acceso_pueblo = 0;
    bool salida_valida = validar_transicion_de_borde(
        granja,
        TipoEntidad::TRANSICION_PUEBLO,
        INDICE_SECTOR_GRANJA,
        MensajesTransicionBorde{
            "Falta la salida hacia el pueblo en la granja.",
            "Solo puede haber una salida hacia el pueblo en la granja.",
            "La salida hacia el pueblo debe ubicarse en un borde válido."},
        columna_acceso_pueblo,
        fila_acceso_pueblo,
        resultado);

    if (salida_valida && !cabanias.empty() &&
        !existe_camino_desde_coordenada(
            granja,
            columna_acceso_pueblo,
            fila_acceso_pueblo,
            cabanias[0])) {
        resultado.agregar_error(
            "No existe un camino transitable entre la cabaña y la salida hacia el pueblo.",
            INDICE_SECTOR_GRANJA);
    }
}

void ValidadorDeMundo::validar_pueblo(const MapaEditable& pueblo, ResultadoValidacion& resultado) {
    std::vector<EntidadDelMapa> centros_comunitarios = validar_edificio_requerido(
        pueblo,
        TipoEntidad::CENTRO_COMUNITARIO,
        INDICE_SECTOR_PUEBLO,
        MensajesEdificio{
            "Falta el Centro Comunitario en el pueblo.",
            "La puerta de entrada del Centro Comunitario está bloqueada por obstáculos.",
            "El Centro Comunitario está totalmente bloqueado por obstáculos."},
        resultado);

    std::vector<EntidadDelMapa> mercados = validar_edificio_requerido(
        pueblo,
        TipoEntidad::MERCADO,
        INDICE_SECTOR_PUEBLO,
        MensajesEdificio{
            "Falta el Mercado en el pueblo.",
            "La puerta de entrada del Mercado está bloqueada por obstáculos.",
            "El Mercado está totalmente bloqueado por obstáculos."},
        resultado);

    int columna_acceso_granja = 0;
    int fila_acceso_granja = 0;
    bool salida_valida = validar_transicion_de_borde(
        pueblo,
        TipoEntidad::TRANSICION_GRANJA,
        INDICE_SECTOR_PUEBLO,
        MensajesTransicionBorde{
            "Falta la salida hacia la granja en el pueblo.",
            "Solo puede haber una salida hacia la granja en el pueblo.",
            "La salida hacia la granja debe ubicarse en un borde válido y con su casilla frente "
            "al portón libre."},
        columna_acceso_granja,
        fila_acceso_granja,
        resultado);

    if (!salida_valida) {
        return;
    }

    if (!centros_comunitarios.empty() && !existe_camino_desde_coordenada(
                                             pueblo,
                                             columna_acceso_granja,
                                             fila_acceso_granja,
                                             centros_comunitarios[0])) {
        resultado.agregar_error(
            "No existe un camino transitable entre la salida hacia la granja y el Centro "
            "Comunitario.",
            INDICE_SECTOR_PUEBLO);
    }
    if (!mercados.empty() && !existe_camino_desde_coordenada(
                                 pueblo,
                                 columna_acceso_granja,
                                 fila_acceso_granja,
                                 mercados[0])) {
        resultado.agregar_error(
            "No existe un camino transitable entre la salida hacia la granja y el Mercado.",
            INDICE_SECTOR_PUEBLO);
    }
}

void ValidadorDeMundo::validar_mercado(
    const MapaEditable& mercado, ResultadoValidacion& resultado) {
    int columna_salida_mercado = mercado.obtener_cantidad_de_columnas() / 2;
    int fila_salida_mercado = mercado.obtener_cantidad_de_filas() - 2;
    bool salida_mercado_transitable =
        mercado.casilla_es_transitable(columna_salida_mercado, fila_salida_mercado);
    if (!salida_mercado_transitable) {
        resultado.agregar_error(
            "La salida hacia el pueblo en el mercado está bloqueada por obstáculos.",
            INDICE_SECTOR_MERCADO);
    }

    for (const PuestoRequerido& requerido : PUESTOS_MERCADO) {
        std::vector<EntidadDelMapa> puestos = mercado.listar_entidades_por_tipo(requerido.tipo);
        if (puestos.empty()) {
            resultado.agregar_error(
                std::string("Falta el puesto de ") + requerido.nombre + " en el mercado.",
                INDICE_SECTOR_MERCADO);
            continue;
        }
        if (puestos.size() > 1) {
            resultado.agregar_error(
                std::string("Solo puede haber un puesto de ") + requerido.nombre +
                    " en el mercado.",
                INDICE_SECTOR_MERCADO);
        } else if (!tiene_acceso_perimetral_transitable(mercado, puestos[0])) {
            resultado.agregar_error(
                std::string("El puesto de ") + requerido.nombre +
                    " está totalmente bloqueado por obstáculos.",
                INDICE_SECTOR_MERCADO);
        }
        if (salida_mercado_transitable && !existe_camino_desde_coordenada(
                                              mercado,
                                              columna_salida_mercado,
                                              fila_salida_mercado,
                                              puestos[0])) {
            resultado.agregar_error(
                std::string("No existe un camino transitable entre la salida al pueblo y el "
                            "puesto de ") +
                    requerido.nombre + ".",
                INDICE_SECTOR_MERCADO);
        }
    }
}

void ValidadorDeMundo::validar_cavernas(
    const DefinicionDeMundo& mundo, ResultadoValidacion& resultado) {
    size_t cantidad_esperada_niveles = DefinicionDeMundo::ids_sectores_mazmorra().size();
    size_t cantidad_de_niveles = mundo.obtener_cantidad_de_niveles_mazmorra();
    if (cantidad_de_niveles != cantidad_esperada_niveles) {
        resultado.agregar_error(
            "La caverna debe tener exactamente " + std::to_string(cantidad_esperada_niveles) +
            " niveles (actualmente tiene " + std::to_string(cantidad_de_niveles) + ").");
    }

    for (size_t indice_nivel = 0; indice_nivel < cantidad_de_niveles; ++indice_nivel) {
        int indice_sector_nivel = INDICE_PRIMER_SECTOR_CAVERNA + static_cast<int>(indice_nivel);
        const MapaEditable& nivel = mundo.obtener_nivel_mazmorra(indice_nivel);
        std::string numero_nivel = std::to_string(indice_nivel + 1);

        std::vector<EntidadDelMapa> escaleras =
            nivel.listar_entidades_por_tipo(TipoEntidad::ESCALERA_NIVEL);
        if (escaleras.empty()) {
            resultado.agregar_error(
                "El nivel " + numero_nivel + " de la caverna no tiene escalera de descenso.",
                indice_sector_nivel);
        } else {
            if (escaleras.size() > 1) {
                resultado.agregar_error(
                    "El nivel " + numero_nivel +
                        " de la caverna debe tener exactamente una escalera de descenso.",
                    indice_sector_nivel);
            }
            if (!tiene_acceso_perimetral_transitable(nivel, escaleras[0])) {
                resultado.agregar_error(
                    "El nivel " + numero_nivel +
                        " tiene la escalera de descenso bloqueada por obstáculos.",
                    indice_sector_nivel);
            }
        }

        std::vector<EntidadDelMapa> salidas =
            nivel.listar_entidades_por_tipo(TipoEntidad::SALIDA_CAVERNA);
        if (salidas.empty()) {
            resultado.agregar_error(
                "El nivel " + numero_nivel + " de la caverna no tiene salida.",
                indice_sector_nivel);
        } else {
            if (salidas.size() > 1) {
                resultado.agregar_error(
                    "El nivel " + numero_nivel +
                        " de la caverna debe tener exactamente una salida.",
                    indice_sector_nivel);
            }
            if (!tiene_acceso_perimetral_transitable(nivel, salidas[0])) {
                resultado.agregar_error(
                    "El nivel " + numero_nivel + " tiene la salida bloqueada por obstáculos.",
                    indice_sector_nivel);
            }
        }

        if (!escaleras.empty() && !salidas.empty()) {
            if (!tiene_entrada_de_nivel_libre(nivel, salidas[0], escaleras[0])) {
                resultado.agregar_error(
                    "El nivel " + numero_nivel +
                        " no tiene una casilla transitable adyacente a la salida para aparecer.",
                    indice_sector_nivel);
            }
            if (!existe_camino_transitable(nivel, salidas[0], escaleras[0])) {
                resultado.agregar_error(
                    "El nivel " + numero_nivel +
                        " no tiene camino transitable entre la salida y la escalera.",
                    indice_sector_nivel);
            }
        }
    }
}

ResultadoValidacion ValidadorDeMundo::validar(const DefinicionDeMundo& mundo) {
    ResultadoValidacion resultado;

    if (mundo.obtener_nombre().empty()) {
        resultado.agregar_error("El nombre del mundo no puede estar vacío.");
    }

    validar_granja(mundo.obtener_sector_granja(), resultado);
    validar_pueblo(mundo.obtener_sector_pueblo(), resultado);
    validar_mercado(mundo.obtener_sector_mercado(), resultado);
    validar_cavernas(mundo, resultado);

    return resultado;
}
