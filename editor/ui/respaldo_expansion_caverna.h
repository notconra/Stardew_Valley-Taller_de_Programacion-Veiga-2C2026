#ifndef RESPALDO_EXPANSION_CAVERNA_H
#define RESPALDO_EXPANSION_CAVERNA_H

#include <optional>

#include "mapa_editable.h"

// Guarda RAII que respalda un MapaEditable antes de expandir una caverna y lo restaura
// automáticamente al salir de ámbito salvo que se confirme la operación.
class RespaldoExpansionCaverna {
private:
    MapaEditable* mapa;
    bool expandido;
    int agregar_izquierda;
    int agregar_arriba;
    std::optional<MapaEditable> respaldo;
    bool confirmado;

public:
    RespaldoExpansionCaverna(
        MapaEditable* mapa_objetivo, bool fue_expandido, int columnas_izquierda, int filas_arriba,
        std::optional<MapaEditable> mapa_respaldo);
    ~RespaldoExpansionCaverna();

    RespaldoExpansionCaverna(const RespaldoExpansionCaverna&) = delete;
    RespaldoExpansionCaverna& operator=(const RespaldoExpansionCaverna&) = delete;

    bool fue_expandido() const;
    int columnas_agregadas_izquierda() const;
    int filas_agregadas_arriba() const;
    void confirmar();
};

#endif  // RESPALDO_EXPANSION_CAVERNA_H
