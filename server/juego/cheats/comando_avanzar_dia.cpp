#include "comando_avanzar_dia.h"

#include <cmath>
#include <stdexcept>
#include <string>

#include "../mundo.h"

ComandoAvanzarDia::ComandoAvanzarDia(Mundo& mundo_partida) : mundo(mundo_partida) {
}

bool ComandoAvanzarDia::reconoce(const std::string& palabra_clave) const {
    return palabra_clave == "avanzar_dia";
}

std::string ComandoAvanzarDia::uso() const {
    return "/avanzar_dia (horas)";
}

std::string ComandoAvanzarDia::descripcion() const {
    return "pasa al dia siguiente o suma horas.";
}

void ComandoAvanzarDia::ejecutar(const ContextoDeComandoDeChat& contexto) {
    if (contexto.argumentos.empty()) {
        mundo.avanzar_dia();
        uint32_t dia = mundo.obtener_dia();
        contexto.respuestas.responder_a_jugador(
            contexto.id_jugador,
            "Dia avanzado al dia " + std::to_string(dia) + ", 06:00.");
        return;
    }

    uint32_t minutos = 0;
    try {
        size_t posicion = 0;
        double horas = std::stod(contexto.argumentos[0], &posicion);
        if (posicion != contexto.argumentos[0].size() || horas <= 0.0) {
            contexto.respuestas.responder_a_jugador(contexto.id_jugador, mensaje_de_uso());
            return;
        }
        minutos = static_cast<uint32_t>(std::round(horas * MINUTOS_POR_HORA));
    } catch (const std::logic_error&) {
        contexto.respuestas.responder_a_jugador(contexto.id_jugador, mensaje_de_uso());
        return;
    }

    if (minutos == 0) {
        contexto.respuestas.responder_a_jugador(contexto.id_jugador, mensaje_de_uso());
        return;
    }
    mundo.avanzar_minutos(minutos);

    HoraDelJuego hora = mundo.hora_actual();
    std::string hora_texto = (hora.hora < 10 ? "0" : "") + std::to_string(hora.hora);
    std::string minuto_texto = (hora.minuto < 10 ? "0" : "") + std::to_string(hora.minuto);
    contexto.respuestas.responder_a_jugador(
        contexto.id_jugador,
        "Hora avanzada. Ahora son las " + hora_texto + ":" + minuto_texto + " (Dia " +
            std::to_string(hora.dia) + ").");
}
