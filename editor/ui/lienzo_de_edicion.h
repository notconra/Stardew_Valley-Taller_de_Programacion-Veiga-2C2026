#ifndef LIENZO_DE_EDICION_H
#define LIENZO_DE_EDICION_H

#include <QEvent>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QPoint>
#include <QWidget>
#include <cstdint>

#include "catalogo_de_estampas.h"
#include "catalogo_de_terrenos.h"
#include "direccion.h"
#include "mapa_editable.h"
#include "renderizador_de_lienzo.h"
#include "tipo_entidad.h"
#include "tipo_herramienta_editor.h"

class LienzoDeEdicion : public QWidget {
    Q_OBJECT

private:
    MapaEditable* mapa_actual;
    SectorActual sector_actual;
    int tamano_casilla_px;
    ModoEditor modo_actual;
    uint32_t id_tile_actual;
    uint8_t propiedades_actuales;
    TipoEntidad entidad_a_colocar;
    TipoEstampa estampa_a_colocar;
    Direccion orientacion_entidad_a_colocar;

    RenderizadorDeLienzo renderizador;

    int identificador_entidad_seleccionada;
    bool arrastrando_entidad;
    int columna_arrastre_actual;
    int fila_arrastre_actual;
    int offset_arrastre_columna;
    int offset_arrastre_fila;

    bool hover_activo;
    int columna_hover;
    int fila_hover;
    bool mouse_presionado;
    bool trazo_terreno_activo;

    void obtener_coordenadas_desde_posicion(const QPoint& posicion, int& columna, int& fila) const;
    int obtener_margen_visible() const;
    bool calcular_expansion_caverna(
        int columna, int fila, int ancho, int alto, int& agregar_izquierda, int& agregar_arriba,
        int& agregar_derecha, int& agregar_abajo) const;
    void aplicar_expansion_caverna(
        int agregar_izquierda, int agregar_arriba, int agregar_derecha, int agregar_abajo,
        int& columna, int& fila);
    void borrar_en_casilla(int columna, int fila);
    bool casilla_es_perimetro_protegido(int columna, int fila) const;
    void pintar_casilla_en_posicion(int columna, int fila);

protected:
    void paintEvent(QPaintEvent* evento) override;
    void mousePressEvent(QMouseEvent* evento) override;
    void mouseMoveEvent(QMouseEvent* evento) override;
    void mouseReleaseEvent(QMouseEvent* evento) override;
    void leaveEvent(QEvent* evento) override;

public:
    explicit LienzoDeEdicion(QWidget* padre = nullptr);

    void establecer_mapa(MapaEditable* mapa, SectorActual sector);
    void establecer_tamano_casilla(int nuevo_tamano);
    int obtener_tamano_casilla() const;
    void actualizar_tamano_del_lienzo();

    void establecer_modo(ModoEditor nuevo_modo);
    void establecer_tile(uint32_t nuevo_id_tile, uint8_t nuevas_propiedades);
    void establecer_estampa_a_colocar(TipoEstampa nueva_estampa);
    void establecer_entidad_a_colocar(TipoEntidad nueva_entidad);

    bool eliminar_entidad_seleccionada();
    void rotar_elemento_actual();
    bool esta_pintando_con_mouse() const;

signals:
    void casilla_apuntada(int columna, int fila);
    void mapa_modificado();
    void trazo_finalizado();
    void mapa_expandido(int columnas_agregadas_izquierda, int filas_agregadas_arriba);
    void entidad_seleccionada_cambio(int identificador_entidad);
    void estampa_rotada(TipoEstampa nueva_estampa);
    void tile_rotado(uint32_t nuevo_id_tile);
};

#endif  // LIENZO_DE_EDICION_H
