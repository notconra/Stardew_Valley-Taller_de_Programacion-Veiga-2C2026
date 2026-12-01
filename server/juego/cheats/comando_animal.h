#ifndef COMANDO_ANIMAL_H
#define COMANDO_ANIMAL_H

#include <string>

#include "../chat/comando_de_chat.h"

class Mundo;

class ComandoAnimal : public ComandoDeChat {
private:
    Mundo& mundo;

public:
    explicit ComandoAnimal(Mundo& mundo_de_juego);

    bool reconoce(const std::string& palabra_clave) const override;
    std::string uso() const override;
    std::string descripcion() const override;
    void ejecutar(const ContextoDeComandoDeChat& contexto) override;
};

#endif
