#include "paleta_de_herramientas.h"

#include <QAbstractButton>
#include <QButtonGroup>
#include <QGridLayout>
#include <QGroupBox>
#include <QIcon>
#include <QLayout>
#include <QPixmap>
#include <QPushButton>
#include <QSize>
#include <QString>
#include <QVBoxLayout>
#include <QVariant>
#include <cstddef>
#include <cstdint>
#include <map>
#include <vector>

#include "catalogo_de_estampas.h"
#include "catalogo_de_terrenos.h"
#include "tipo_herramienta_editor.h"

const std::map<SectorActual, const char*>& PaletaDeHerramientas::obtener_textos_boton_perimetro() {
    static const std::map<SectorActual, const char*> TEXTOS_PERIMETRO = {
        {SectorActual::MERCADO, "Restaurar Paredes Perimetrales"},
        {SectorActual::CAVERNA, "Generar Muros de Mina"},
        {SectorActual::GRANJA, "Generar Muros Exteriores"},
        {SectorActual::PUEBLO, "Cerrar Perímetro con Vallas"}};
    return TEXTOS_PERIMETRO;
}

const std::map<TipoEstampa, PaletaDeHerramientas::InfoRotacionEstampa>&
PaletaDeHerramientas::obtener_rotaciones_estampa() {
    static const std::map<TipoEstampa, InfoRotacionEstampa> ROTACIONES_ESTAMPA = {
        {TipoEstampa::CAMINO_RECTO_HORIZONTAL,
         {TipoEstampa::CAMINO_RECTO_HORIZONTAL, "Camino Recto (Horizontal) [R]"}},
        {TipoEstampa::CAMINO_RECTO_VERTICAL,
         {TipoEstampa::CAMINO_RECTO_HORIZONTAL, "Camino Recto (Vertical) [R]"}},
        {TipoEstampa::CAMINO_UNION_T_NORTE,
         {TipoEstampa::CAMINO_UNION_T_NORTE, "Union T (Norte) [R]"}},
        {TipoEstampa::CAMINO_UNION_T_ESTE,
         {TipoEstampa::CAMINO_UNION_T_NORTE, "Union T (Este) [R]"}},
        {TipoEstampa::CAMINO_UNION_T_SUR, {TipoEstampa::CAMINO_UNION_T_NORTE, "Union T (Sur) [R]"}},
        {TipoEstampa::CAMINO_UNION_T_OESTE,
         {TipoEstampa::CAMINO_UNION_T_NORTE, "Union T (Oeste) [R]"}},
        {TipoEstampa::CAMINO_ESQUINA_NOROESTE,
         {TipoEstampa::CAMINO_ESQUINA_NOROESTE, "Esquina (Noroeste) [R]"}},
        {TipoEstampa::CAMINO_ESQUINA_NORESTE,
         {TipoEstampa::CAMINO_ESQUINA_NOROESTE, "Esquina (Noreste) [R]"}},
        {TipoEstampa::CAMINO_ESQUINA_SUDESTE,
         {TipoEstampa::CAMINO_ESQUINA_NOROESTE, "Esquina (Sudeste) [R]"}},
        {TipoEstampa::CAMINO_ESQUINA_SUDOESTE,
         {TipoEstampa::CAMINO_ESQUINA_NOROESTE, "Esquina (Sudoeste) [R]"}},
        {TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO,
         {TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO, "Mostrador Principal [R]"}},
        {TipoEstampa::MERCADO_MOSTRADOR_DERECHO,
         {TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO, "Mostrador Principal (Derecha) [R]"}},
        {TipoEstampa::MERCADO_PUESTO_IZQUIERDO,
         {TipoEstampa::MERCADO_PUESTO_IZQUIERDO, "Puesto de Atención [R]"}},
        {TipoEstampa::MERCADO_PUESTO_DERECHO,
         {TipoEstampa::MERCADO_PUESTO_IZQUIERDO, "Puesto de Atención (Derecha) [R]"}},
        {TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA,
         {TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA, "Estantería Comercial [R]"}},
        {TipoEstampa::MERCADO_ESTANTERIA_DERECHA,
         {TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA, "Estantería Comercial (Derecha) [R]"}},
        {TipoEstampa::CAVERNA_VIA_HORIZONTAL,
         {TipoEstampa::CAVERNA_VIA_HORIZONTAL, "Via Minera (Horizontal) [R]"}},
        {TipoEstampa::CAVERNA_VIA_VERTICAL,
         {TipoEstampa::CAVERNA_VIA_HORIZONTAL, "Via Minera (Vertical) [R]"}}};
    return ROTACIONES_ESTAMPA;
}

const std::map<uint32_t, PaletaDeHerramientas::InfoRotacionTile>&
PaletaDeHerramientas::obtener_rotaciones_tile() {
    static const std::map<uint32_t, InfoRotacionTile> ROTACIONES_TILE = {
        {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_NORTE,
         {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_NORTE, "Borde de Camino (Norte) [R]"}},
        {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_ESTE,
         {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_NORTE, "Borde de Camino (Este) [R]"}},
        {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_SUR,
         {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_NORTE, "Borde de Camino (Sur) [R]"}},
        {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_OESTE,
         {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_NORTE, "Borde de Camino (Oeste) [R]"}},
        {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NOROESTE,
         {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NOROESTE,
          "Esquina Exterior (Noroeste) [R]"}},
        {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NORESTE,
         {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NOROESTE,
          "Esquina Exterior (Noreste) [R]"}},
        {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_SUDESTE,
         {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NOROESTE,
          "Esquina Exterior (Sudeste) [R]"}},
        {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_SUDOESTE,
         {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NOROESTE,
          "Esquina Exterior (Sudoeste) [R]"}},
        {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NOROESTE,
         {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NOROESTE,
          "Esquina Interior (Noroeste) [R]"}},
        {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NORESTE,
         {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NOROESTE,
          "Esquina Interior (Noreste) [R]"}},
        {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_SUDESTE,
         {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NOROESTE,
          "Esquina Interior (Sudeste) [R]"}},
        {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_SUDOESTE,
         {CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NOROESTE,
          "Esquina Interior (Sudoeste) [R]"}}};
    return ROTACIONES_TILE;
}

PaletaDeHerramientas::PaletaDeHerramientas(QWidget* padre)
    : QWidget(padre),
      grupo_modos(nullptr),
      grupo_tiles(nullptr),
      layout_tiles(nullptr),
      botones_tiles(),
      botones_por_tile_base(),
      caja_estampas(nullptr),
      grupo_estampas(nullptr),
      layout_estampas(nullptr),
      botones_estampas(),
      boton_muro_perimetral(nullptr),
      sector_actual(SectorActual::GRANJA),
      pixmap_tileset(),
      datos_tileset(CatalogoDeTerrenos::obtener_tileset_sector(SectorActual::GRANJA)),
      estampa_activa_por_base(),
      tile_activo_por_base() {
    QVBoxLayout* layout_principal = new QVBoxLayout(this);
    layout_principal->setContentsMargins(
        MARGEN_LAYOUT_PX,
        MARGEN_LAYOUT_PX,
        MARGEN_LAYOUT_PX,
        MARGEN_LAYOUT_PX);
    layout_principal->setSpacing(ESPACIADO_LAYOUT_PX);

    // 1. Grupo de Herramientas (Mover / Borrar)
    QGroupBox* caja_modos = new QGroupBox("Herramientas", this);
    QVBoxLayout* layout_modos = new QVBoxLayout(caja_modos);
    layout_modos->setSpacing(ESPACIADO_MODOS_PX);
    grupo_modos = new QButtonGroup(this);

    layout_modos->addWidget(crear_boton_modo("Mover / Seleccionar", ModoEditor::SELECCIONAR_MOVER));
    layout_modos->addWidget(crear_boton_modo("Borrar", ModoEditor::BORRAR));
    layout_principal->addWidget(caja_modos);

    // 2. Grupo de Superficies del Sector (Tiles continuos)
    QGroupBox* caja_tiles = new QGroupBox("Superficies", this);
    layout_tiles = new QGridLayout(caja_tiles);
    layout_tiles->setContentsMargins(0, ESPACIADO_TILES_PX, 0, ESPACIADO_TILES_PX);
    layout_tiles->setSpacing(ESPACIADO_TILES_PX);

    grupo_tiles = new QButtonGroup(this);
    layout_principal->addWidget(caja_tiles);

    // 3. Grupo de Estampas y Bloques Prefabricados
    caja_estampas = new QGroupBox("Estampas", this);
    layout_estampas = new QVBoxLayout(caja_estampas);
    layout_estampas->setSpacing(ESPACIADO_ESTAMPAS_PX);

    grupo_estampas = new QButtonGroup(this);

    boton_muro_perimetral = new QPushButton("Cerrar Perímetro con Vallas", caja_estampas);
    boton_muro_perimetral->setObjectName("boton_muro_perimetral");
    connect(
        boton_muro_perimetral,
        &QPushButton::clicked,
        this,
        &PaletaDeHerramientas::generar_perimetro_solicitado);
    layout_estampas->addWidget(boton_muro_perimetral);

    layout_principal->addWidget(caja_estampas);
    layout_principal->addStretch();

    actualizar_sector(SectorActual::GRANJA);
}

QPushButton* PaletaDeHerramientas::crear_boton_modo(const QString& texto, ModoEditor modo) {
    QPushButton* boton = new QPushButton(texto, this);
    boton->setCheckable(true);
    boton->setProperty("rol", QStringLiteral("modo"));
    grupo_modos->addButton(boton, static_cast<int>(modo));
    connect(boton, &QPushButton::clicked, this, [this, modo]() {
        desmarcar_grupo(grupo_tiles);
        desmarcar_grupo(grupo_estampas);
        emit modo_cambiado(modo);
    });
    return boton;
}

QIcon PaletaDeHerramientas::crear_icono_tile(
    const QPixmap& pixmap_origen, uint32_t id_tile, uint32_t primer_gid, int columnas,
    int ancho_tile, int alto_tile) const {
    if (pixmap_origen.isNull() || columnas <= 0 || ancho_tile <= 0 || alto_tile <= 0 ||
        id_tile < primer_gid) {
        return QIcon();
    }
    uint32_t indice_local = id_tile - primer_gid;
    int columna_sprite = static_cast<int>(indice_local % static_cast<uint32_t>(columnas));
    int fila_sprite = static_cast<int>(indice_local / static_cast<uint32_t>(columnas));
    int x = columna_sprite * ancho_tile;
    int y = fila_sprite * alto_tile;
    if (x + ancho_tile > pixmap_origen.width() || y + alto_tile > pixmap_origen.height()) {
        return QIcon();
    }
    QPixmap sprite_recortado = pixmap_origen.copy(x, y, ancho_tile, alto_tile);
    return QIcon(sprite_recortado.scaled(
        TAMANO_ICONO_TILE_PX,
        TAMANO_ICONO_TILE_PX,
        Qt::KeepAspectRatio,
        Qt::FastTransformation));
}

void PaletaDeHerramientas::desmarcar_grupo(QButtonGroup* grupo) {
    if (grupo == nullptr) {
        return;
    }
    QAbstractButton* boton_marcado = grupo->checkedButton();
    if (boton_marcado == nullptr) {
        return;
    }
    bool era_exclusivo = grupo->exclusive();
    grupo->setExclusive(false);
    boton_marcado->setChecked(false);
    grupo->setExclusive(era_exclusivo);
}

void PaletaDeHerramientas::desmarcar_todo() {
    desmarcar_grupo(grupo_modos);
    desmarcar_grupo(grupo_tiles);
    desmarcar_grupo(grupo_estampas);
}

void PaletaDeHerramientas::limpiar_botones(
    std::vector<QPushButton*>& botones, QButtonGroup* grupo, QLayout* layout) {
    for (QPushButton* boton : botones) {
        grupo->removeButton(boton);
        layout->removeWidget(boton);
        boton->hide();
        boton->deleteLater();
    }
    botones.clear();
}

void PaletaDeHerramientas::cargar_botones_tiles(SectorActual sector) {
    QPixmap pixmap_paredes_suelos;
    if (sector == SectorActual::MERCADO) {
        pixmap_paredes_suelos.load(RUTA_WALLS_AND_FLOORS);
    }

    const auto& catalogo_tiles = CatalogoDeTerrenos::obtener_catalogo_por_sector(sector);
    for (size_t indice_tile = 0; indice_tile < catalogo_tiles.size(); ++indice_tile) {
        const auto& definicion = catalogo_tiles[indice_tile];
        QIcon icono_tile;
        if (definicion.identificador_tile_global >= FIRST_GID_WALLS_AND_FLOORS) {
            icono_tile = crear_icono_tile(
                pixmap_paredes_suelos,
                definicion.identificador_tile_global,
                FIRST_GID_WALLS_AND_FLOORS,
                COLUMNAS_WALLS_AND_FLOORS,
                TAMANO_TILE_WALLS_AND_FLOORS_PX,
                TAMANO_TILE_WALLS_AND_FLOORS_PX);
        } else {
            icono_tile = crear_icono_tile(
                pixmap_tileset,
                definicion.identificador_tile_global,
                datos_tileset.primer_identificador_global,
                datos_tileset.cantidad_de_columnas,
                datos_tileset.ancho_tile,
                datos_tileset.alto_tile);
        }

        QPushButton* boton = new QPushButton(this);
        boton->setFixedSize(TAMANO_BOTON_TILE_PX, TAMANO_BOTON_TILE_PX);
        boton->setCheckable(true);
        boton->setProperty("rol", QStringLiteral("tile"));
        boton->setToolTip(QString::fromStdString(definicion.nombre));
        if (!icono_tile.isNull()) {
            boton->setIcon(icono_tile);
            boton->setIconSize(QSize(TAMANO_ICONO_TILE_PX, TAMANO_ICONO_TILE_PX));
        }

        grupo_tiles->addButton(boton, static_cast<int>(indice_tile));
        int fila_grilla = static_cast<int>(indice_tile / COLUMNAS_GRILLA_TILES);
        int columna_grilla = static_cast<int>(indice_tile % COLUMNAS_GRILLA_TILES);
        layout_tiles->addWidget(boton, fila_grilla, columna_grilla);

        uint32_t id_global = definicion.identificador_tile_global;
        uint8_t propiedades = definicion.propiedades;
        botones_por_tile_base[id_global] = boton;

        connect(boton, &QPushButton::clicked, this, [this, id_global, propiedades]() {
            desmarcar_grupo(grupo_modos);
            desmarcar_grupo(grupo_estampas);
            emit modo_cambiado(ModoEditor::TERRENO);
            auto iterador = tile_activo_por_base.find(id_global);
            uint32_t id_a_emitir =
                (iterador != tile_activo_por_base.end()) ? iterador->second : id_global;
            emit tile_seleccionado(id_a_emitir, propiedades);
        });

        botones_tiles.push_back(boton);
    }

    if (!botones_tiles.empty() && !catalogo_tiles.empty()) {
        desmarcar_grupo(grupo_modos);
        desmarcar_grupo(grupo_estampas);
        botones_tiles[0]->setChecked(true);
        emit modo_cambiado(ModoEditor::TERRENO);
        emit tile_seleccionado(
            catalogo_tiles[0].identificador_tile_global,
            catalogo_tiles[0].propiedades);
    }
}

void PaletaDeHerramientas::cargar_botones_estampas(SectorActual sector) {
    const auto& textos_perimetro = obtener_textos_boton_perimetro();
    auto iterador_texto = textos_perimetro.find(sector);
    if (iterador_texto != textos_perimetro.end()) {
        boton_muro_perimetral->setText(QString::fromUtf8(iterador_texto->second));
    }

    const std::vector<DefinicionEstampa>& lista_estampas =
        CatalogoDeEstampas::listar_estampas_por_sector(sector);

    for (size_t indice_estampa = 0; indice_estampa < lista_estampas.size(); ++indice_estampa) {
        const auto& estampa = lista_estampas[indice_estampa];
        TipoEstampa tipo = estampa.tipo;
        QPushButton* boton_estampa =
            new QPushButton(QString::fromStdString(estampa.nombre), caja_estampas);
        boton_estampa->setCheckable(true);
        boton_estampa->setProperty("rol", QStringLiteral("estampa"));
        grupo_estampas->addButton(boton_estampa, static_cast<int>(tipo));
        layout_estampas->insertWidget(static_cast<int>(indice_estampa), boton_estampa);

        connect(boton_estampa, &QPushButton::clicked, this, [this, tipo]() {
            desmarcar_grupo(grupo_modos);
            desmarcar_grupo(grupo_tiles);
            emit modo_cambiado(ModoEditor::ESTAMPAR);
            auto iterador = estampa_activa_por_base.find(tipo);
            TipoEstampa estampa_a_emitir =
                (iterador != estampa_activa_por_base.end()) ? iterador->second : tipo;
            emit estampa_seleccionada(estampa_a_emitir);
        });

        botones_estampas.push_back(boton_estampa);
    }
}

void PaletaDeHerramientas::actualizar_sector(SectorActual sector) {
    limpiar_botones(botones_tiles, grupo_tiles, layout_tiles);
    limpiar_botones(botones_estampas, grupo_estampas, layout_estampas);
    botones_por_tile_base.clear();
    estampa_activa_por_base.clear();
    tile_activo_por_base.clear();

    if (pixmap_tileset.isNull() || sector != sector_actual) {
        datos_tileset = CatalogoDeTerrenos::obtener_tileset_sector(sector);
        pixmap_tileset.load(QString::fromStdString(datos_tileset.ruta_imagen));
    }
    sector_actual = sector;

    cargar_botones_tiles(sector);
    cargar_botones_estampas(sector);
}

void PaletaDeHerramientas::sincronizar_rotacion_estampa(TipoEstampa estampa) {
    const auto& rotaciones = obtener_rotaciones_estampa();
    auto iterador = rotaciones.find(estampa);
    if (iterador == rotaciones.end()) {
        return;
    }

    estampa_activa_por_base[iterador->second.estampa_base] = estampa;
    QAbstractButton* boton =
        grupo_estampas->button(static_cast<int>(iterador->second.estampa_base));
    if (boton != nullptr) {
        boton->setChecked(true);
        boton->setText(QString::fromUtf8(iterador->second.etiqueta));
    }
}

void PaletaDeHerramientas::sincronizar_rotacion_tile(uint32_t id_tile) {
    if (sector_actual != SectorActual::PUEBLO) {
        return;
    }
    const auto& rotaciones = obtener_rotaciones_tile();
    auto iterador = rotaciones.find(id_tile);
    if (iterador == rotaciones.end()) {
        return;
    }

    tile_activo_por_base[iterador->second.id_tile_base] = id_tile;
    auto iterador_boton = botones_por_tile_base.find(iterador->second.id_tile_base);
    if (iterador_boton == botones_por_tile_base.end() || iterador_boton->second == nullptr) {
        return;
    }

    QPushButton* boton_objetivo = iterador_boton->second;
    boton_objetivo->setChecked(true);
    QIcon icono = crear_icono_tile(
        pixmap_tileset,
        id_tile,
        datos_tileset.primer_identificador_global,
        datos_tileset.cantidad_de_columnas,
        datos_tileset.ancho_tile,
        datos_tileset.alto_tile);
    if (!icono.isNull()) {
        boton_objetivo->setIcon(icono);
    }
    boton_objetivo->setToolTip(QString::fromUtf8(iterador->second.tooltip));
}
