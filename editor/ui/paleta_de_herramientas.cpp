#include "paleta_de_herramientas.h"

#include <QAbstractButton>
#include <QButtonGroup>
#include <QGridLayout>
#include <QGroupBox>
#include <QIcon>
#include <QPixmap>
#include <QPushButton>
#include <QSize>
#include <QString>
#include <QVBoxLayout>
#include <QVariant>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "catalogo_de_estampas.h"
#include "catalogo_de_terrenos.h"
#include "tipo_herramienta_editor.h"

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

PaletaDeHerramientas::PaletaDeHerramientas(QWidget* padre)
    : QWidget(padre),
      layout_principal(nullptr),
      grupo_modos(nullptr),
      boton_modo_mover(nullptr),
      boton_modo_borrar(nullptr),
      grupo_tiles(nullptr),
      layout_tiles(nullptr),
      botones_tiles(),
      caja_estampas(nullptr),
      grupo_estampas(nullptr),
      layout_estampas(nullptr),
      botones_estampas(),
      boton_muro_perimetral(nullptr),
      sector_actual(SectorActual::GRANJA),
      pixmap_tileset(),
      datos_tileset(CatalogoDeTerrenos::obtener_tileset_sector(SectorActual::GRANJA)),
      estampa_recto_activa(TipoEstampa::CAMINO_RECTO_HORIZONTAL),
      estampa_union_t_activa(TipoEstampa::CAMINO_UNION_T_NORTE),
      estampa_esquina_activa(TipoEstampa::CAMINO_ESQUINA_NOROESTE),
      estampa_mostrador_activa(TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO),
      estampa_puesto_mercado_activa(TipoEstampa::MERCADO_PUESTO_IZQUIERDO),
      estampa_estanteria_activa(TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA),
      estampa_via_caverna_activa(TipoEstampa::CAVERNA_VIA_HORIZONTAL),
      id_tile_borde_activo(CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_NORTE),
      id_tile_esquina_exterior_activa(
          CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NOROESTE),
      id_tile_esquina_interior_activa(
          CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NOROESTE) {
    layout_principal = new QVBoxLayout(this);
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

    boton_modo_mover = crear_boton_modo("Mover / Seleccionar", ModoEditor::SELECCIONAR_MOVER);
    boton_modo_borrar = crear_boton_modo("Borrar", ModoEditor::BORRAR);

    layout_modos->addWidget(boton_modo_mover);
    layout_modos->addWidget(boton_modo_borrar);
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

void PaletaDeHerramientas::limpiar_botones_de_tiles() {
    size_t indice = 0;
    while (indice < botones_tiles.size()) {
        QPushButton* boton = botones_tiles[indice];
        grupo_tiles->removeButton(boton);
        layout_tiles->removeWidget(boton);
        boton->hide();
        boton->deleteLater();
        indice++;
    }
    botones_tiles.clear();
}

void PaletaDeHerramientas::limpiar_botones_de_estampas() {
    size_t indice = 0;
    while (indice < botones_estampas.size()) {
        QPushButton* boton = botones_estampas[indice];
        grupo_estampas->removeButton(boton);
        layout_estampas->removeWidget(boton);
        boton->hide();
        boton->deleteLater();
        indice++;
    }
    botones_estampas.clear();
}

void PaletaDeHerramientas::actualizar_sector(SectorActual sector) {
    limpiar_botones_de_tiles();
    limpiar_botones_de_estampas();

    if (pixmap_tileset.isNull() || sector != sector_actual) {
        datos_tileset = CatalogoDeTerrenos::obtener_tileset_sector(sector);
        pixmap_tileset.load(QString::fromStdString(datos_tileset.ruta_imagen));
    }
    sector_actual = sector;

    estampa_recto_activa = TipoEstampa::CAMINO_RECTO_HORIZONTAL;
    estampa_union_t_activa = TipoEstampa::CAMINO_UNION_T_NORTE;
    estampa_esquina_activa = TipoEstampa::CAMINO_ESQUINA_NOROESTE;
    estampa_mostrador_activa = TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO;
    estampa_puesto_mercado_activa = TipoEstampa::MERCADO_PUESTO_IZQUIERDO;
    estampa_estanteria_activa = TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA;
    estampa_via_caverna_activa = TipoEstampa::CAVERNA_VIA_HORIZONTAL;
    id_tile_borde_activo = CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_NORTE;
    id_tile_esquina_exterior_activa =
        CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NOROESTE;
    id_tile_esquina_interior_activa =
        CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NOROESTE;

    QPixmap pixmap_paredes_suelos;
    if (sector == SectorActual::MERCADO) {
        pixmap_paredes_suelos.load("Assets/Maps/walls_and_floors.png");
    }

    // 1. Cargar tiles de superficie
    const auto& catalogo_tiles = CatalogoDeTerrenos::obtener_catalogo_por_sector(sector);

    size_t indice_tile = 0;
    while (indice_tile < catalogo_tiles.size()) {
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
        uint8_t prop = definicion.propiedades;
        connect(boton, &QPushButton::clicked, this, [this, id_global, prop]() {
            desmarcar_grupo(grupo_modos);
            desmarcar_grupo(grupo_estampas);
            emit modo_cambiado(ModoEditor::TERRENO);
            uint32_t id_a_emitir = id_global;
            if (id_global == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_NORTE) {
                id_a_emitir = id_tile_borde_activo;
            } else if (
                id_global == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NOROESTE) {
                id_a_emitir = id_tile_esquina_exterior_activa;
            } else if (
                id_global == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NOROESTE) {
                id_a_emitir = id_tile_esquina_interior_activa;
            }
            emit tile_seleccionado(id_a_emitir, prop);
        });

        botones_tiles.push_back(boton);
        indice_tile++;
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

    // 2. Cargar estampas y bloques
    const std::vector<DefinicionEstampa>& lista_estampas =
        CatalogoDeEstampas::listar_estampas_por_sector(sector);

    if (sector == SectorActual::MERCADO) {
        boton_muro_perimetral->setText("Restaurar Paredes Perimetrales");
    } else if (sector == SectorActual::CAVERNA) {
        boton_muro_perimetral->setText("Generar Muros de Mina");
    } else if (sector == SectorActual::GRANJA) {
        boton_muro_perimetral->setText("Generar Muros Exteriores");
    } else {
        boton_muro_perimetral->setText("Cerrar Perímetro con Vallas");
    }

    size_t indice_estampa = 0;
    while (indice_estampa < lista_estampas.size()) {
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
            TipoEstampa estampa_a_emitir = tipo;
            if (tipo == TipoEstampa::CAMINO_RECTO_HORIZONTAL) {
                estampa_a_emitir = estampa_recto_activa;
            } else if (tipo == TipoEstampa::CAMINO_UNION_T_NORTE) {
                estampa_a_emitir = estampa_union_t_activa;
            } else if (tipo == TipoEstampa::CAMINO_ESQUINA_NOROESTE) {
                estampa_a_emitir = estampa_esquina_activa;
            } else if (tipo == TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO) {
                estampa_a_emitir = estampa_mostrador_activa;
            } else if (tipo == TipoEstampa::MERCADO_PUESTO_IZQUIERDO) {
                estampa_a_emitir = estampa_puesto_mercado_activa;
            } else if (tipo == TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA) {
                estampa_a_emitir = estampa_estanteria_activa;
            } else if (tipo == TipoEstampa::CAVERNA_VIA_HORIZONTAL) {
                estampa_a_emitir = estampa_via_caverna_activa;
            }
            emit estampa_seleccionada(estampa_a_emitir);
        });

        botones_estampas.push_back(boton_estampa);
        indice_estampa++;
    }
}

void PaletaDeHerramientas::sincronizar_rotacion_estampa(TipoEstampa estampa) {
    size_t indice = 0;
    while (indice < botones_estampas.size()) {
        QPushButton* boton = botones_estampas[indice];
        if (estampa == TipoEstampa::CAMINO_RECTO_HORIZONTAL ||
            estampa == TipoEstampa::CAMINO_RECTO_VERTICAL) {
            estampa_recto_activa = estampa;
            if (grupo_estampas->id(boton) ==
                static_cast<int>(TipoEstampa::CAMINO_RECTO_HORIZONTAL)) {
                boton->setChecked(true);
                QString texto = (estampa == TipoEstampa::CAMINO_RECTO_HORIZONTAL)
                                    ? "Camino Recto (Horizontal) [R]"
                                    : "Camino Recto (Vertical) [R]";
                boton->setText(texto);
            }
        } else if (
            estampa == TipoEstampa::CAMINO_UNION_T_NORTE ||
            estampa == TipoEstampa::CAMINO_UNION_T_ESTE ||
            estampa == TipoEstampa::CAMINO_UNION_T_SUR ||
            estampa == TipoEstampa::CAMINO_UNION_T_OESTE) {
            estampa_union_t_activa = estampa;
            if (grupo_estampas->id(boton) == static_cast<int>(TipoEstampa::CAMINO_UNION_T_NORTE)) {
                boton->setChecked(true);
                QString texto = "Union T (Norte) [R]";
                if (estampa == TipoEstampa::CAMINO_UNION_T_ESTE) {
                    texto = "Union T (Este) [R]";
                } else if (estampa == TipoEstampa::CAMINO_UNION_T_SUR) {
                    texto = "Union T (Sur) [R]";
                } else if (estampa == TipoEstampa::CAMINO_UNION_T_OESTE) {
                    texto = "Union T (Oeste) [R]";
                }
                boton->setText(texto);
            }
        } else if (
            estampa == TipoEstampa::CAMINO_ESQUINA_NOROESTE ||
            estampa == TipoEstampa::CAMINO_ESQUINA_NORESTE ||
            estampa == TipoEstampa::CAMINO_ESQUINA_SUDESTE ||
            estampa == TipoEstampa::CAMINO_ESQUINA_SUDOESTE) {
            estampa_esquina_activa = estampa;
            if (grupo_estampas->id(boton) ==
                static_cast<int>(TipoEstampa::CAMINO_ESQUINA_NOROESTE)) {
                boton->setChecked(true);
                QString texto = "Esquina (Noroeste) [R]";
                if (estampa == TipoEstampa::CAMINO_ESQUINA_NORESTE) {
                    texto = "Esquina (Noreste) [R]";
                } else if (estampa == TipoEstampa::CAMINO_ESQUINA_SUDESTE) {
                    texto = "Esquina (Sudeste) [R]";
                } else if (estampa == TipoEstampa::CAMINO_ESQUINA_SUDOESTE) {
                    texto = "Esquina (Sudoeste) [R]";
                }
                boton->setText(texto);
            }
        } else if (
            estampa == TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO ||
            estampa == TipoEstampa::MERCADO_MOSTRADOR_DERECHO) {
            estampa_mostrador_activa = estampa;
            if (grupo_estampas->id(boton) ==
                static_cast<int>(TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO)) {
                boton->setChecked(true);
                QString texto = (estampa == TipoEstampa::MERCADO_MOSTRADOR_IZQUIERDO)
                                    ? "Mostrador Principal [R]"
                                    : "Mostrador Principal (Derecha) [R]";
                boton->setText(texto);
            }
        } else if (
            estampa == TipoEstampa::MERCADO_PUESTO_IZQUIERDO ||
            estampa == TipoEstampa::MERCADO_PUESTO_DERECHO) {
            estampa_puesto_mercado_activa = estampa;
            if (grupo_estampas->id(boton) ==
                static_cast<int>(TipoEstampa::MERCADO_PUESTO_IZQUIERDO)) {
                boton->setChecked(true);
                QString texto = (estampa == TipoEstampa::MERCADO_PUESTO_IZQUIERDO)
                                    ? "Puesto de Atención [R]"
                                    : "Puesto de Atención (Derecha) [R]";
                boton->setText(texto);
            }
        } else if (
            estampa == TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA ||
            estampa == TipoEstampa::MERCADO_ESTANTERIA_DERECHA) {
            estampa_estanteria_activa = estampa;
            if (grupo_estampas->id(boton) ==
                static_cast<int>(TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA)) {
                boton->setChecked(true);
                QString texto = (estampa == TipoEstampa::MERCADO_ESTANTERIA_IZQUIERDA)
                                    ? "Estantería Comercial [R]"
                                    : "Estantería Comercial (Derecha) [R]";
                boton->setText(texto);
            }
        } else if (
            estampa == TipoEstampa::CAVERNA_VIA_HORIZONTAL ||
            estampa == TipoEstampa::CAVERNA_VIA_VERTICAL) {
            estampa_via_caverna_activa = estampa;
            if (grupo_estampas->id(boton) ==
                static_cast<int>(TipoEstampa::CAVERNA_VIA_HORIZONTAL)) {
                boton->setChecked(true);
                QString texto = (estampa == TipoEstampa::CAVERNA_VIA_HORIZONTAL)
                                    ? "Via Minera (Horizontal) [R]"
                                    : "Via Minera (Vertical) [R]";
                boton->setText(texto);
            }
        }
        indice++;
    }
}

void PaletaDeHerramientas::sincronizar_rotacion_tile(uint32_t id_tile) {
    if (sector_actual != SectorActual::PUEBLO) {
        return;
    }

    QPushButton* boton_objetivo = nullptr;
    QString tooltip;

    if (id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_NORTE ||
        id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_ESTE ||
        id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_SUR ||
        id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_OESTE) {
        id_tile_borde_activo = id_tile;
        if (botones_tiles.size() >= 3) {
            boton_objetivo = botones_tiles[2];
            QString direccion_borde = "Norte";
            if (id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_ESTE) {
                direccion_borde = "Este";
            } else if (id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_SUR) {
                direccion_borde = "Sur";
            } else if (id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_BORDE_OESTE) {
                direccion_borde = "Oeste";
            }
            tooltip = "Borde de Camino (" + direccion_borde + ") [R]";
        }
    } else if (
        id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NOROESTE ||
        id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NORESTE ||
        id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_SUDESTE ||
        id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_SUDOESTE) {
        id_tile_esquina_exterior_activa = id_tile;
        if (botones_tiles.size() >= 4) {
            boton_objetivo = botones_tiles[3];
            QString orientacion = "Noroeste";
            if (id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_NORESTE) {
                orientacion = "Noreste";
            } else if (id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_SUDESTE) {
                orientacion = "Sudeste";
            } else if (
                id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_EXTERIOR_SUDOESTE) {
                orientacion = "Sudoeste";
            }
            tooltip = "Esquina Exterior (" + orientacion + ") [R]";
        }
    } else if (
        id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NOROESTE ||
        id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NORESTE ||
        id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_SUDESTE ||
        id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_SUDOESTE) {
        id_tile_esquina_interior_activa = id_tile;
        if (botones_tiles.size() >= 5) {
            boton_objetivo = botones_tiles[4];
            QString orientacion = "Noroeste";
            if (id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_NORESTE) {
                orientacion = "Noreste";
            } else if (id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_SUDESTE) {
                orientacion = "Sudeste";
            } else if (
                id_tile == CatalogoDeEstampas::TILE_PUEBLO_CAMINO_ESQUINA_INTERIOR_SUDOESTE) {
                orientacion = "Sudoeste";
            }
            tooltip = "Esquina Interior (" + orientacion + ") [R]";
        }
    }

    if (boton_objetivo == nullptr) {
        return;
    }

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
    boton_objetivo->setToolTip(tooltip);
}
