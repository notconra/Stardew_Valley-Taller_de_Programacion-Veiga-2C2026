#ifndef LIENZO_DE_EDICION_H
#define LIENZO_DE_EDICION_H

#include <QEvent>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QPoint>
#include <QWidget>
#include <cstdint>
#include <map>
#include <optional>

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
    class GuardExpansionCaverna {
    private:
        MapaEditable* mapa;
        bool expandido;
        int agregar_izquierda;
        int agregar_arriba;
        std::optional<MapaEditable> respaldo;
        bool confirmado;

    public:
        GuardExpansionCaverna(
            MapaEditable* mapa_objetivo, bool fue_expandido, int columnas_izquierda,
            int filas_arriba, std::optional<MapaEditable> mapa_respaldo);
        ~GuardExpansionCaverna();

        GuardExpansionCaverna(const GuardExpansionCaverna&) = delete;
        GuardExpansionCaverna& operator=(const GuardExpansionCaverna&) = delete;

        bool fue_expandido() const;
        int columnas_agregadas_izquierda() const;
        int filas_agregadas_arriba() const;
        void confirmar();
    };

    static constexpr int MARGEN_INFINITO_CAVERNA = 6;
    static constexpr int PASO_EXPANSION_CAVERNA = 4;
    static constexpr int TAMANO_CASILLA_DEFECTO_PX = 28;
    static constexpr int TAMANO_CASILLA_MIN_PX = 12;
    static constexpr int TAMANO_CASILLA_MAX_PX = 64;
    static constexpr int TAMANO_LIENZO_VACIO_PX = 400;
    static constexpr int FILA_FIN_PARED_NORTE_MERCADO = 3;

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
    int desplazamiento_arrastre_columna;
    int desplazamiento_arrastre_fila;

    bool cursor_activo;
    int columna_cursor;
    int fila_cursor;
    bool mouse_presionado;
    bool trazo_terreno_activo;

    void obtener_coordenadas_desde_posicion(const QPoint& posicion, int& columna, int& fila) const;
    int obtener_margen_visible() const;
    bool esta_en_area_editable(int columna, int fila) const;
    bool calcular_expansion_caverna(
        int columna, int fila, int ancho, int alto, int& agregar_izquierda, int& agregar_arriba,
        int& agregar_derecha, int& agregar_abajo) const;
    GuardExpansionCaverna preparar_expansion_caverna(
        int& columna, int& fila, int ancho, int alto, bool guardar_respaldo);
    void confirmar_expansion_caverna(GuardExpansionCaverna& expansion);
    void ajustar_posicion_entrada_caverna(int ancho, int& columna, int& fila) const;
    void notificar_cambio_en_mapa();

    void borrar_en_casilla(int columna, int fila);
    bool casilla_es_perimetro_protegido(int columna, int fila) const;
    void pintar_casilla_en_posicion(int columna, int fila);
    void colocar_estampa_en(int columna, int fila);
    void colocar_entidad_en(int columna, int fila);
    void seleccionar_entidad_en(int columna, int fila);
    void finalizar_arrastre_entidad();
    void rotar_puesto_seleccionado();

    static uint8_t obtener_propiedades_suelo_por_defecto(SectorActual sector, bool para_estampa);
    static const std::map<Direccion, Direccion>& obtener_siguiente_orientacion();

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
