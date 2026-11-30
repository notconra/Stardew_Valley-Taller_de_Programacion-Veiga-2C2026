#include "dialogo_redimensionar_sector.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <algorithm>
#include <map>
#include <vector>

#include "entidad_del_mapa.h"
#include "mapa_editable.h"

const DialogoRedimensionarSector::ReglasRedimension& DialogoRedimensionarSector::reglas_para_sector(
    SectorActual sector) {
    static const std::map<SectorActual, ReglasRedimension> REGLAS = {
        {SectorActual::GRANJA,
         {MapaEditable::MINIMO_ANCHO_UTIL_GRANJA,
          MapaEditable::MINIMO_ALTO_UTIL_GRANJA,
          78,
          77,
          -MapaEditable::ANCHO_VALLA_OESTE_CASILLAS,
          -MapaEditable::ALTO_VALLA_NORTE_CASILLAS,
          true,
          true}},
        {SectorActual::PUEBLO, {10, 10, 80, 80, 1, 2, false, true}},
        {SectorActual::MERCADO,
         {MapaEditable::MINIMO_COLUMNAS_MERCADO,
          MapaEditable::MINIMO_FILAS_MERCADO,
          80,
          80,
          1,
          1,
          false,
          false}},
        {SectorActual::CAVERNA, {10, 10, 80, 80, 0, 0, false, false}},
    };
    return REGLAS.at(sector);
}

void DialogoRedimensionarSector::calcular_limites(
    const MapaEditable& mapa, const ReglasRedimension& reglas, int& minimo_columnas,
    int& minimo_filas, int& maximo_columnas, int& maximo_filas) {
    int columnas_actuales = mapa.obtener_cantidad_de_columnas();
    int filas_actuales = mapa.obtener_cantidad_de_filas();
    minimo_columnas = reglas.minimo_columnas;
    minimo_filas = reglas.minimo_filas;

    const std::vector<EntidadDelMapa>& entidades = mapa.listar_todas_las_entidades();
    for (const EntidadDelMapa& entidad : entidades) {
        int col = 0;
        int fil = 0;
        int ancho = 0;
        int alto = 0;
        entidad.consultar_origen(col, fil);
        entidad.consultar_dimensiones(ancho, alto);

        bool es_borde_este = MapaEditable::es_transicion_de_borde(entidad.obtener_tipo()) &&
                             col == columnas_actuales - 1 && ancho == 1;
        bool es_borde_sur = MapaEditable::es_transicion_de_borde(entidad.obtener_tipo()) &&
                            fil == filas_actuales - 1 && alto == 1;
        int col_fin = col + ancho;
        int fila_fin = fil + alto;

        if (!reglas.ignorar_transicion_borde_este_sur || !es_borde_este) {
            minimo_columnas = std::max(minimo_columnas, col_fin + reglas.ajuste_columna_entidad);
        }
        if (!reglas.ignorar_transicion_borde_este_sur || !es_borde_sur) {
            minimo_filas = std::max(minimo_filas, fila_fin + reglas.ajuste_fila_entidad);
        }
    }

    maximo_columnas = std::max(minimo_columnas, reglas.maximo_columnas);
    maximo_filas = std::max(minimo_filas, reglas.maximo_filas);
}

DialogoRedimensionarSector::DialogoRedimensionarSector(
    const MapaEditable& mapa, const QString& nombre_sector, QWidget* padre)
    : QDialog(padre),
      usa_tamano_util_granja(reglas_para_sector(mapa.obtener_sector()).usa_tamano_util_granja),
      spin_columnas(nullptr),
      spin_filas(nullptr) {
    setWindowTitle("Redimensionar Terreno del Sector");
    setMinimumWidth(380);

    const ReglasRedimension& reglas = reglas_para_sector(mapa.obtener_sector());
    int columnas_actuales = mapa.obtener_cantidad_de_columnas();
    int filas_actuales = mapa.obtener_cantidad_de_filas();
    int ancho_util_actual = columnas_actuales;
    int alto_util_actual = filas_actuales;
    if (usa_tamano_util_granja) {
        ancho_util_actual = std::max(
            columnas_actuales - (MapaEditable::ANCHO_VALLA_OESTE_CASILLAS +
                                 MapaEditable::ANCHO_VALLA_ESTE_CASILLAS),
            MapaEditable::MINIMO_ANCHO_UTIL_GRANJA);
        alto_util_actual = std::max(
            filas_actuales -
                (MapaEditable::ALTO_VALLA_NORTE_CASILLAS + MapaEditable::ALTO_VALLA_SUR_CASILLAS),
            MapaEditable::MINIMO_ALTO_UTIL_GRANJA);
    }

    int minimo_columnas = 0;
    int minimo_filas = 0;
    int maximo_columnas = 0;
    int maximo_filas = 0;
    calcular_limites(mapa, reglas, minimo_columnas, minimo_filas, maximo_columnas, maximo_filas);

    QVBoxLayout* layout_dialogo = new QVBoxLayout(this);
    QLabel* etiqueta_info =
        new QLabel(QString("<b>Sector actual:</b> %1").arg(nombre_sector), this);
    layout_dialogo->addWidget(etiqueta_info);

    QFormLayout* layout_formulario = new QFormLayout();
    layout_dialogo->addLayout(layout_formulario);

    QHBoxLayout* layout_tamano = new QHBoxLayout();
    layout_formulario->addRow(usa_tamano_util_granja ? "Tamaño útil:" : "Tamaño:", layout_tamano);

    spin_columnas = new QSpinBox(this);
    spin_columnas->setRange(minimo_columnas, maximo_columnas);
    spin_columnas->setValue(std::clamp(ancho_util_actual, minimo_columnas, maximo_columnas));

    spin_filas = new QSpinBox(this);
    spin_filas->setRange(minimo_filas, maximo_filas);
    spin_filas->setValue(std::clamp(alto_util_actual, minimo_filas, maximo_filas));

    layout_tamano->addWidget(spin_columnas);
    layout_tamano->addWidget(new QLabel("x", this));
    layout_tamano->addWidget(spin_filas);

    if (usa_tamano_util_granja) {
        QLabel* etiqueta_total = new QLabel(this);
        auto actualizar_etiqueta_total = [this, etiqueta_total]() {
            int columnas_muros =
                MapaEditable::ANCHO_VALLA_OESTE_CASILLAS + MapaEditable::ANCHO_VALLA_ESTE_CASILLAS;
            etiqueta_total->setText(
                QString("<div style='background-color: #2D3139; padding: 8px; border-radius: 4px;'>"
                        "<b>Tamaño total con muros perimetrales:</b> %1 x %2<br>"
                        "<small style='color: #88C0D0;'>(+%3 columnas para muros laterales "
                        "este/oeste, +%4 filas para muro norte, +%5 fila para base de muro "
                        "sur)</small></div>")
                    .arg(columnas_totales())
                    .arg(filas_totales())
                    .arg(columnas_muros)
                    .arg(MapaEditable::ALTO_VALLA_NORTE_CASILLAS)
                    .arg(MapaEditable::ALTO_VALLA_SUR_CASILLAS));
        };
        connect(
            spin_columnas,
            QOverload<int>::of(&QSpinBox::valueChanged),
            this,
            actualizar_etiqueta_total);
        connect(
            spin_filas,
            QOverload<int>::of(&QSpinBox::valueChanged),
            this,
            actualizar_etiqueta_total);
        actualizar_etiqueta_total();
        layout_dialogo->addWidget(etiqueta_total);
    }

    QLabel* etiqueta_aviso = new QLabel(
        "<small style='color: #AAAAAA;'>Nota: El límite inferior garantiza que todas las "
        "estructuras obligatorias y entidades ubicadas quepan sin solaparse ni recortarse.</small>",
        this);
    etiqueta_aviso->setWordWrap(true);
    layout_dialogo->addWidget(etiqueta_aviso);

    QHBoxLayout* layout_botones = new QHBoxLayout();
    layout_dialogo->addLayout(layout_botones);
    layout_botones->addStretch();
    QPushButton* boton_cancelar = new QPushButton("Cancelar", this);
    QPushButton* boton_aceptar = new QPushButton("Aceptar", this);
    boton_aceptar->setDefault(true);
    connect(boton_cancelar, &QPushButton::clicked, this, &QDialog::reject);
    connect(boton_aceptar, &QPushButton::clicked, this, &QDialog::accept);
    layout_botones->addWidget(boton_cancelar);
    layout_botones->addWidget(boton_aceptar);
}

int DialogoRedimensionarSector::columnas_totales() const {
    int columnas = spin_columnas->value();
    if (usa_tamano_util_granja) {
        columnas +=
            MapaEditable::ANCHO_VALLA_OESTE_CASILLAS + MapaEditable::ANCHO_VALLA_ESTE_CASILLAS;
    }
    return columnas;
}

int DialogoRedimensionarSector::filas_totales() const {
    int filas = spin_filas->value();
    if (usa_tamano_util_granja) {
        filas += MapaEditable::ALTO_VALLA_NORTE_CASILLAS + MapaEditable::ALTO_VALLA_SUR_CASILLAS;
    }
    return filas;
}
