#ifndef DIALOGO_REDIMENSIONAR_SECTOR_H
#define DIALOGO_REDIMENSIONAR_SECTOR_H

#include <QDialog>
#include <QSpinBox>
#include <QString>

#include "catalogo_de_terrenos.h"

class MapaEditable;
class QWidget;

class DialogoRedimensionarSector : public QDialog {
    Q_OBJECT

private:
    struct ReglasRedimension {
        int minimo_columnas;
        int minimo_filas;
        int maximo_columnas;
        int maximo_filas;
        int ajuste_columna_entidad;
        int ajuste_fila_entidad;
        bool usa_tamano_util_granja;
        bool ignorar_transicion_borde_este_sur;
    };

    static const ReglasRedimension& reglas_para_sector(SectorActual sector);
    static void calcular_limites(
        const MapaEditable& mapa, const ReglasRedimension& reglas, int& minimo_columnas,
        int& minimo_filas, int& maximo_columnas, int& maximo_filas);

    bool usa_tamano_util_granja;
    QSpinBox* spin_columnas;
    QSpinBox* spin_filas;

public:
    DialogoRedimensionarSector(
        const MapaEditable& mapa, const QString& nombre_sector, QWidget* padre = nullptr);

    int columnas_totales() const;
    int filas_totales() const;
};

#endif  // DIALOGO_REDIMENSIONAR_SECTOR_H
