#include "respaldo_expansion_caverna.h"

#include <optional>
#include <utility>

RespaldoExpansionCaverna::RespaldoExpansionCaverna(
    MapaEditable* mapa_objetivo, bool fue_expandido, int columnas_izquierda, int filas_arriba,
    std::optional<MapaEditable> mapa_respaldo)
    : mapa(mapa_objetivo),
      expandido(fue_expandido),
      agregar_izquierda(columnas_izquierda),
      agregar_arriba(filas_arriba),
      respaldo(std::move(mapa_respaldo)),
      confirmado(false) {
}

RespaldoExpansionCaverna::~RespaldoExpansionCaverna() {
    if (!confirmado && mapa != nullptr && respaldo.has_value()) {
        *mapa = std::move(*respaldo);
    }
}

bool RespaldoExpansionCaverna::fue_expandido() const {
    return expandido;
}

int RespaldoExpansionCaverna::columnas_agregadas_izquierda() const {
    return agregar_izquierda;
}

int RespaldoExpansionCaverna::filas_agregadas_arriba() const {
    return agregar_arriba;
}

void RespaldoExpansionCaverna::confirmar() {
    confirmado = true;
}
