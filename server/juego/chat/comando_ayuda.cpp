#include "comando_ayuda.h"

#include <cctype>
#include <memory>
#include <string>

#include "chat_de_partida.h"

ComandoAyuda::ComandoAyuda(const ChatDePartida& chat_partida) : chat(chat_partida) {
}

bool ComandoAyuda::reconoce(const std::string& palabra_clave) const {
    return palabra_clave == "ayuda";
}

std::string ComandoAyuda::uso() const {
    return "/ayuda (comando)";
}

std::string ComandoAyuda::descripcion() const {
    return "lista comandos o detalla uno.";
}

std::string ComandoAyuda::normalizar_consulta(const std::string& texto) {
    std::string resultado = texto;
    if (!resultado.empty() && resultado.front() == '/') {
        resultado.erase(resultado.begin());
    }
    for (char& caracter : resultado) {
        caracter = static_cast<char>(std::tolower(static_cast<unsigned char>(caracter)));
    }
    return resultado;
}

std::string ComandoAyuda::formatear_linea(const ComandoDeChat& comando) {
    return comando.uso() + ": " + comando.descripcion();
}

void ComandoAyuda::ejecutar(const ContextoDeComandoDeChat& contexto) {
    if (contexto.argumentos.empty()) {
        std::string respuesta = "Comandos disponibles (usa /ayuda nombre):\n";
        for (const std::unique_ptr<ComandoDeChat>& comando : chat.comandos_registrados()) {
            respuesta += "\n- " + formatear_linea(*comando);
        }
        contexto.respuestas.responder_a_jugador(contexto.id_jugador, respuesta);
        return;
    }

    const std::string consulta = normalizar_consulta(contexto.argumentos[0]);
    for (const std::unique_ptr<ComandoDeChat>& comando : chat.comandos_registrados()) {
        if (comando->reconoce(consulta)) {
            contexto.respuestas.responder_a_jugador(contexto.id_jugador, formatear_linea(*comando));
            return;
        }
    }

    contexto.respuestas.responder_a_jugador(
        contexto.id_jugador,
        "No existe el comando /" + consulta + ". " + mensaje_de_uso());
}
