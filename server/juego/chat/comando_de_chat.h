#ifndef COMANDO_DE_CHAT_H
#define COMANDO_DE_CHAT_H

#include <string>

#include "contexto_de_comando_de_chat.h"

// Un comando con barra del chat ("/ayuda", "/dinero", etc.). Los cheats y la ayuda implementan
// esta interfaz y la registran en el ChatDePartida.
// Dos comandos no deberían reconocer la misma palabra, gana el primero que se registró.
class ComandoDeChat {
public:
    // Recibe la palabra clave en minúsculas, sin la barra y sin argumentos.
    virtual bool reconoce(const std::string& palabra_clave) const = 0;

    // Forma de invocación y descripción breve para mostrar en /ayuda y errores de uso.
    virtual std::string uso() const = 0;
    virtual std::string descripcion() const = 0;

    std::string mensaje_de_uso() const {
        return "Uso: " + uso();
    }

    // Recibe el contexto ya separado y responde con contexto.respuestas.
    virtual void ejecutar(const ContextoDeComandoDeChat& contexto) = 0;

    virtual ~ComandoDeChat() = default;
};

#endif
