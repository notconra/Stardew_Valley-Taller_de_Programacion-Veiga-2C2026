#ifndef HISTORIAL_DE_MUNDO_H
#define HISTORIAL_DE_MUNDO_H

#include <cstddef>
#include <deque>

#include "definicion_de_mundo.h"

class HistorialDeMundo {
private:
    static constexpr size_t LIMITE_POR_DEFECTO = 20;

    size_t limite_entradas;
    DefinicionDeMundo estado_respaldo;
    std::deque<DefinicionDeMundo> pila_deshacer;
    std::deque<DefinicionDeMundo> pila_rehacer;

public:
    explicit HistorialDeMundo(
        const DefinicionDeMundo& estado_inicial, size_t limite_maximo = LIMITE_POR_DEFECTO);

    void registrar(const DefinicionDeMundo& mundo_actual);
    void reiniciar(const DefinicionDeMundo& mundo_actual);
    bool deshacer(DefinicionDeMundo& mundo_actual);
    bool rehacer(DefinicionDeMundo& mundo_actual);

    bool puede_deshacer() const;
    bool puede_rehacer() const;
};

#endif  // HISTORIAL_DE_MUNDO_H
