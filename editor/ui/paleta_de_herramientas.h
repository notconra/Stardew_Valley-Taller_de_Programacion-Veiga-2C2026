#ifndef PALETA_DE_HERRAMIENTAS_H
#define PALETA_DE_HERRAMIENTAS_H

#include <QButtonGroup>
#include <QGridLayout>
#include <QGroupBox>
#include <QIcon>
#include <QLayout>
#include <QPixmap>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>
#include <QWidget>
#include <cstdint>
#include <map>
#include <vector>

#include "catalogo_de_estampas.h"
#include "catalogo_de_terrenos.h"
#include "tipo_herramienta_editor.h"

class PaletaDeHerramientas : public QWidget {
    Q_OBJECT

private:
    struct InfoRotacionEstampa {
        TipoEstampa estampa_base;
        const char* etiqueta;
    };

    struct InfoRotacionTile {
        uint32_t id_tile_base;
        const char* tooltip;
    };

    static constexpr int TAMANO_BOTON_TILE_PX = 38;
    static constexpr int TAMANO_ICONO_TILE_PX = 32;
    static constexpr int COLUMNAS_GRILLA_TILES = 3;
    static constexpr int MARGEN_LAYOUT_PX = 8;
    static constexpr int ESPACIADO_LAYOUT_PX = 8;
    static constexpr int ESPACIADO_MODOS_PX = 4;
    static constexpr int ESPACIADO_TILES_PX = 4;
    static constexpr int ESPACIADO_ESTAMPAS_PX = 4;
    static constexpr uint32_t FIRST_GID_WALLS_AND_FLOORS = 4353;
    static constexpr int COLUMNAS_WALLS_AND_FLOORS = 16;
    static constexpr int TAMANO_TILE_WALLS_AND_FLOORS_PX = 16;
    static constexpr const char* RUTA_WALLS_AND_FLOORS = "Assets/Maps/walls_and_floors.png";

    QButtonGroup* grupo_modos;

    QButtonGroup* grupo_tiles;
    QGridLayout* layout_tiles;
    std::vector<QPushButton*> botones_tiles;
    std::map<uint32_t, QPushButton*> botones_por_tile_base;

    QGroupBox* caja_estampas;
    QButtonGroup* grupo_estampas;
    QVBoxLayout* layout_estampas;
    std::vector<QPushButton*> botones_estampas;
    QPushButton* boton_muro_perimetral;

    SectorActual sector_actual;
    QPixmap pixmap_tileset;
    DefinicionTilesetTMX datos_tileset;
    std::map<TipoEstampa, TipoEstampa> estampa_activa_por_base;
    std::map<uint32_t, uint32_t> tile_activo_por_base;

    QPushButton* crear_boton_modo(const QString& texto, ModoEditor modo);
    QIcon crear_icono_tile(
        const QPixmap& pixmap_origen, uint32_t id_tile, uint32_t primer_gid, int columnas,
        int ancho_tile, int alto_tile) const;
    void limpiar_botones(std::vector<QPushButton*>& botones, QButtonGroup* grupo, QLayout* layout);
    void cargar_botones_tiles(SectorActual sector);
    void cargar_botones_estampas(SectorActual sector);
    void desmarcar_grupo(QButtonGroup* grupo);

    static const std::map<SectorActual, const char*>& obtener_textos_boton_perimetro();
    static const std::map<TipoEstampa, InfoRotacionEstampa>& obtener_rotaciones_estampa();
    static const std::map<uint32_t, InfoRotacionTile>& obtener_rotaciones_tile();

public:
    explicit PaletaDeHerramientas(QWidget* padre = nullptr);

    void actualizar_sector(SectorActual sector);
    void desmarcar_todo();
    void sincronizar_rotacion_estampa(TipoEstampa estampa);
    void sincronizar_rotacion_tile(uint32_t id_tile);

signals:
    void modo_cambiado(ModoEditor modo);
    void tile_seleccionado(uint32_t id_tile, uint8_t propiedades);
    void estampa_seleccionada(TipoEstampa estampa);
    void generar_perimetro_solicitado();
};

#endif  // PALETA_DE_HERRAMIENTAS_H
