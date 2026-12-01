#include "historial_de_mundo.h"

#include <utility>

HistorialDeMundo::HistorialDeMundo(const DefinicionDeMundo& estado_inicial, size_t limite_maximo)
    : limite_entradas(limite_maximo),
      estado_respaldo(estado_inicial),
      pila_deshacer(),
      pila_rehacer() {
}

void HistorialDeMundo::registrar(const DefinicionDeMundo& mundo_actual) {
    if (pila_deshacer.size() >= limite_entradas) {
        pila_deshacer.pop_front();
    }
    pila_deshacer.push_back(std::move(estado_respaldo));
    pila_rehacer.clear();
    estado_respaldo = mundo_actual;
}

void HistorialDeMundo::reiniciar(const DefinicionDeMundo& mundo_actual) {
    pila_deshacer.clear();
    pila_rehacer.clear();
    estado_respaldo = mundo_actual;
}

bool HistorialDeMundo::deshacer(DefinicionDeMundo& mundo_actual) {
    if (pila_deshacer.empty()) {
        return false;
    }
    pila_rehacer.push_back(std::move(mundo_actual));
    mundo_actual = std::move(pila_deshacer.back());
    pila_deshacer.pop_back();
    estado_respaldo = mundo_actual;
    return true;
}

bool HistorialDeMundo::rehacer(DefinicionDeMundo& mundo_actual) {
    if (pila_rehacer.empty()) {
        return false;
    }
    pila_deshacer.push_back(std::move(mundo_actual));
    mundo_actual = std::move(pila_rehacer.back());
    pila_rehacer.pop_back();
    estado_respaldo = mundo_actual;
    return true;
}

bool HistorialDeMundo::puede_deshacer() const {
    return !pila_deshacer.empty();
}

bool HistorialDeMundo::puede_rehacer() const {
    return !pila_rehacer.empty();
}
