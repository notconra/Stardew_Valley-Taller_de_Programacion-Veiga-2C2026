#ifndef COMANDO_AYUDA_H
#define COMANDO_AYUDA_H

#include <string>

#include "comando_de_chat.h"

class ChatDePartida;

class ComandoAyuda : public ComandoDeChat {
private:
    const ChatDePartida& chat;

    static std::string normalizar_consulta(const std::string& texto);
    static std::string formatear_linea(const ComandoDeChat& comando);

public:
    explicit ComandoAyuda(const ChatDePartida& chat_partida);

    bool reconoce(const std::string& palabra_clave) const override;
    std::string uso() const override;
    std::string descripcion() const override;
    void ejecutar(const ContextoDeComandoDeChat& contexto) override;
};

#endif
