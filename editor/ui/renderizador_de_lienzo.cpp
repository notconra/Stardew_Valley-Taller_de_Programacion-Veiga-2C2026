#include "renderizador_de_lienzo.h"

#include <QColor>
#include <QFont>
#include <QImage>
#include <QPainter>
#include <QPen>
#include <QPoint>
#include <QPolygon>
#include <QRect>
#include <QString>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "casilla_del_mapa.h"
#include "entidad_del_mapa.h"
#include "mapa_editable.h"
#include "perimetros/generador_perimetro_caverna.h"
#include "tipo_entidad.h"
#include "tipo_herramienta_editor.h"

static constexpr int ALFA_COLOR_FONDO_ENTIDAD = 45;
static constexpr int ALFA_COLOR_TRANSLUCIDO_ENTIDAD = 95;
static constexpr int ALFA_COLOR_FONDO_ETIQUETA = 175;
static constexpr int ALFA_COLOR_FANTASMA = 110;
static constexpr int ALFA_COLOR_ARRASTRE = 130;
static constexpr int ALFA_COLOR_ESTAMPA = 120;
static constexpr int GROSOR_BORDE_SELECCIONADO = 3;
static constexpr int GROSOR_BORDE_NORMAL = 2;
static constexpr int GROSOR_BORDE_PUERTA = 2;

static constexpr int COLUMNA_PUERTA_CABANIA = 5;
static constexpr int FILA_PUERTA_CABANIA = 7;
static constexpr int COLUMNA_PUERTA_CENTRO_COMUNITARIO = 5;
static constexpr int ANCHO_PUERTA_CENTRO_COMUNITARIO = 2;
static constexpr int COLUMNA_PUERTA_MERCADO = 5;
static constexpr int ANCHO_PUERTA_MERCADO = 2;

static constexpr uint32_t MASCARA_IDENTIFICADOR_TILE = 0x1FFFFFFF;
static constexpr uint32_t MASCARA_ESPEJO_HORIZONTAL = 0x80000000;
static constexpr uint32_t MASCARA_ESPEJO_VERTICAL = 0x40000000;

RenderizadorDeLienzo::RenderizadorDeLienzo()
    : lista_tilesets_actuales(),
      sector_tilesets_cargado(SectorActual::GRANJA),
      tilesets_cargados(false),
      pixmap_cabania(QString(RUTA_SPRITE_CABANIA)),
      pixmap_caverna_entidades(QString(RUTA_SPRITE_CAVERNA)),
      pixmap_pueblo_entidades(QString(RUTA_SPRITE_PUEBLO)),
      pixmap_mercado(),
      pixmap_retrato_marnie(QString(RUTA_RETRATO_MARNIE)),
      pixmap_retrato_clint(QString(RUTA_RETRATO_CLINT)),
      pixmap_retrato_pierre(QString(RUTA_RETRATO_PIERRE)),
      pixmap_retrato_robin(QString(RUTA_RETRATO_ROBIN)),
      mapa_visual_entidades() {
    cargar_tilesets_de_sector(SectorActual::GRANJA);
    inicializar_catalogo_visual_entidades();
}

void RenderizadorDeLienzo::cargar_tilesets_de_sector(SectorActual sector) {
    if (tilesets_cargados && sector == sector_tilesets_cargado) {
        return;
    }

    lista_tilesets_actuales.clear();
    if (sector == SectorActual::MERCADO) {
        EntradaTilesetLienzo tileset_interior;
        tileset_interior.pixmap.load("Assets/Maps/townInterior.png");
        tileset_interior.primer_identificador_global = 1;
        tileset_interior.cantidad_de_columnas = 32;
        tileset_interior.ancho_tile = 16;
        tileset_interior.alto_tile = 16;
        lista_tilesets_actuales.push_back(tileset_interior);

        EntradaTilesetLienzo tileset_interior_secundario;
        tileset_interior_secundario.pixmap = tileset_interior.pixmap;
        tileset_interior_secundario.primer_identificador_global = 2177;
        tileset_interior_secundario.cantidad_de_columnas = 32;
        tileset_interior_secundario.ancho_tile = 16;
        tileset_interior_secundario.alto_tile = 16;
        lista_tilesets_actuales.push_back(tileset_interior_secundario);

        EntradaTilesetLienzo tileset_paredes_suelos;
        tileset_paredes_suelos.pixmap.load("Assets/Maps/walls_and_floors.png");
        tileset_paredes_suelos.primer_identificador_global = 4353;
        tileset_paredes_suelos.cantidad_de_columnas = 16;
        tileset_paredes_suelos.ancho_tile = 16;
        tileset_paredes_suelos.alto_tile = 16;
        lista_tilesets_actuales.push_back(tileset_paredes_suelos);
    } else {
        const DefinicionTilesetTMX& tileset_base =
            CatalogoDeTerrenos::obtener_tileset_sector(sector);
        EntradaTilesetLienzo entrada;
        entrada.pixmap.load(QString::fromStdString(tileset_base.ruta_imagen));
        entrada.primer_identificador_global = tileset_base.primer_identificador_global;
        entrada.cantidad_de_columnas = tileset_base.cantidad_de_columnas;
        entrada.ancho_tile = tileset_base.ancho_tile;
        entrada.alto_tile = tileset_base.alto_tile;
        lista_tilesets_actuales.push_back(entrada);
    }

    sector_tilesets_cargado = sector;
    tilesets_cargados = true;
}

void RenderizadorDeLienzo::inicializar_catalogo_visual_entidades() {
    if (!pixmap_pueblo_entidades.isNull()) {
        pixmap_mercado = QPixmap(160, 160);
        pixmap_mercado.fill(Qt::transparent);
        QPainter pintor_mercado(&pixmap_mercado);
        pintor_mercado.drawPixmap(0, 16, pixmap_pueblo_entidades, 5 * 16, 11 * 16, 160, 144);
        pintor_mercado.drawPixmap(0, 0, pixmap_pueblo_entidades, 25 * 16, 10 * 16, 112, 16);
        pintor_mercado.end();
    }

    mapa_visual_entidades = {
        {TipoEntidad::CABANIA, {&pixmap_cabania, QRect(16, 0, 144, 144)}},
        {TipoEntidad::CENTRO_COMUNITARIO, {&pixmap_pueblo_entidades, QRect(0, 640, 192, 160)}},
        {TipoEntidad::MERCADO, {&pixmap_mercado, QRect(0, 0, 160, 160)}},
        {TipoEntidad::ESCALERA_NIVEL, {&pixmap_caverna_entidades, QRect(208, 160, 16, 16)}},
        {TipoEntidad::SALIDA_CAVERNA, {&pixmap_caverna_entidades, QRect(48, 112, 16, 16)}},
        {TipoEntidad::PUESTO_MARNIE, {&pixmap_retrato_marnie, QRect(0, 0, 64, 64)}},
        {TipoEntidad::PUESTO_CLINT, {&pixmap_retrato_clint, QRect(0, 0, 64, 64)}},
        {TipoEntidad::PUESTO_PIERRE, {&pixmap_retrato_pierre, QRect(0, 0, 64, 64)}},
        {TipoEntidad::PUESTO_ROBIN, {&pixmap_retrato_robin, QRect(0, 0, 64, 64)}}};
}

QColor RenderizadorDeLienzo::obtener_color_entidad(TipoEntidad tipo) {
    static const std::map<TipoEntidad, QColor> COLORES_ENTIDADES = {
        {TipoEntidad::CABANIA, QColor(165, 42, 42)},
        {TipoEntidad::ENTRADA_CAVERNA, QColor(47, 79, 79)},
        {TipoEntidad::PUESTO_MARNIE, QColor(46, 139, 87)},
        {TipoEntidad::PUESTO_CLINT, QColor(112, 128, 144)},
        {TipoEntidad::PUESTO_PIERRE, QColor(218, 165, 32)},
        {TipoEntidad::PUESTO_ROBIN, QColor(205, 133, 63)},
        {TipoEntidad::CENTRO_COMUNITARIO, QColor(106, 90, 205)},
        {TipoEntidad::MERCADO, QColor(218, 165, 32)},
        {TipoEntidad::ESCALERA_NIVEL, QColor(139, 69, 19)},
        {TipoEntidad::SALIDA_CAVERNA, QColor(0, 139, 139)},
        {TipoEntidad::TRANSICION_PUEBLO, QColor(30, 144, 255)},
        {TipoEntidad::TRANSICION_GRANJA, QColor(50, 168, 82)}};

    auto iterador = COLORES_ENTIDADES.find(tipo);
    if (iterador != COLORES_ENTIDADES.end()) {
        return iterador->second;
    }
    return QColor(100, 100, 100);
}

void RenderizadorDeLienzo::dibujar_tile(
    QPainter& pintor, uint32_t valor_crudo, int columna, int fila, int tamano_casilla_px) const {
    if (valor_crudo == 0) {
        return;
    }
    uint32_t identificador_tile = valor_crudo & MASCARA_IDENTIFICADOR_TILE;
    bool espejo_horizontal = (valor_crudo & MASCARA_ESPEJO_HORIZONTAL) != 0;
    bool espejo_vertical = (valor_crudo & MASCARA_ESPEJO_VERTICAL) != 0;

    const EntradaTilesetLienzo* tileset_elegido = nullptr;
    size_t indice = 0;
    while (indice < lista_tilesets_actuales.size()) {
        const EntradaTilesetLienzo& candidato = lista_tilesets_actuales[indice];
        if (identificador_tile >= candidato.primer_identificador_global) {
            if (tileset_elegido == nullptr || candidato.primer_identificador_global >
                                                  tileset_elegido->primer_identificador_global) {
                tileset_elegido = &candidato;
            }
        }
        indice++;
    }

    if (tileset_elegido == nullptr || tileset_elegido->pixmap.isNull() ||
        tileset_elegido->cantidad_de_columnas <= 0) {
        return;
    }

    uint32_t indice_local = identificador_tile - tileset_elegido->primer_identificador_global;
    int columna_sprite = static_cast<int>(
        indice_local % static_cast<uint32_t>(tileset_elegido->cantidad_de_columnas));
    int fila_sprite = static_cast<int>(
        indice_local / static_cast<uint32_t>(tileset_elegido->cantidad_de_columnas));

    QRect rectangulo_origen(
        columna_sprite * tileset_elegido->ancho_tile,
        fila_sprite * tileset_elegido->alto_tile,
        tileset_elegido->ancho_tile,
        tileset_elegido->alto_tile);
    if (rectangulo_origen.right() >= tileset_elegido->pixmap.width() ||
        rectangulo_origen.bottom() >= tileset_elegido->pixmap.height()) {
        return;
    }

    QRect rectangulo_destino(
        columna * tamano_casilla_px,
        fila * tamano_casilla_px,
        tamano_casilla_px,
        tamano_casilla_px);

    if (!espejo_horizontal && !espejo_vertical) {
        pintor.drawPixmap(rectangulo_destino, tileset_elegido->pixmap, rectangulo_origen);
    } else {
        QImage imagen_espejada = tileset_elegido->pixmap.copy(rectangulo_origen)
                                     .toImage()
                                     .mirrored(espejo_horizontal, espejo_vertical);
        pintor.drawImage(rectangulo_destino, imagen_espejada);
    }
}

void RenderizadorDeLienzo::dibujar_capa_de_tiles(
    QPainter& pintor, const MapaEditable& mapa, TipoCapa tipo_capa, int tamano_casilla_px) const {
    int cantidad_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_filas = mapa.obtener_cantidad_de_filas();
    int fila = 0;
    while (fila < cantidad_filas) {
        int columna = 0;
        while (columna < cantidad_columnas) {
            CasillaDelMapa casilla = mapa.obtener_casilla_en_capa(tipo_capa, columna, fila);
            uint32_t id_tile = casilla.obtener_id_tile();
            if (id_tile > 0) {
                dibujar_tile(pintor, id_tile, columna, fila, tamano_casilla_px);
            }
            columna++;
        }
        fila++;
    }
}

void RenderizadorDeLienzo::dibujar_visual_entidad(
    QPainter& pintor, const MapaEditable* mapa, TipoEntidad tipo_entidad, int origen_columna,
    int origen_fila, const QRect& rectangulo_destino, int tamano_casilla_px) const {
    if (tipo_entidad == TipoEntidad::ENTRADA_CAVERNA) {
        int fila_local = 0;
        while (fila_local < 4) {
            int columna_local = 0;
            while (columna_local < 3) {
                dibujar_tile(
                    pintor,
                    CatalogoDeEstampas::obtener_tile_suelo_cueva(fila_local, columna_local),
                    origen_columna + columna_local,
                    origen_fila + fila_local,
                    tamano_casilla_px);
                dibujar_tile(
                    pintor,
                    CatalogoDeEstampas::obtener_tile_estructuras_cueva(fila_local, columna_local),
                    origen_columna + columna_local,
                    origen_fila + fila_local,
                    tamano_casilla_px);
                columna_local++;
            }
            fila_local++;
        }
        return;
    }

    if (tipo_entidad == TipoEntidad::SALIDA_CAVERNA && !pixmap_caverna_entidades.isNull()) {
        pintor.drawPixmap(rectangulo_destino, pixmap_caverna_entidades, QRect(48, 112, 16, 16));
        int altura_escalera = 0;
        if (mapa != nullptr) {
            bool continuar_subiendo = true;
            while (altura_escalera < 4 && continuar_subiendo) {
                int fila_objetivo = origen_fila - (altura_escalera + 1);
                if (!mapa->esta_dentro(origen_columna, fila_objetivo)) {
                    continuar_subiendo = false;
                } else {
                    uint32_t tile_muro = mapa->obtener_casilla_en_capa(
                                                 TipoCapa::ESTRUCTURAS,
                                                 origen_columna,
                                                 fila_objetivo)
                                             .obtener_id_tile();
                    if (GeneradorPerimetroCaverna::es_tile_muro(tile_muro)) {
                        altura_escalera++;
                    } else {
                        continuar_subiendo = false;
                    }
                }
            }
        }
        if (altura_escalera == 0) {
            altura_escalera = 3;
        }

        int paso = 1;
        while (paso <= altura_escalera) {
            QRect rectangulo_tramo(
                origen_columna * tamano_casilla_px,
                (origen_fila - paso) * tamano_casilla_px,
                tamano_casilla_px,
                tamano_casilla_px);
            QRect origen_tramo(48, 80, 16, 16);
            if (paso == altura_escalera) {
                origen_tramo = QRect(48, 64, 16, 16);
            } else if (paso % 2 == 1) {
                origen_tramo = QRect(48, 96, 16, 16);
            }
            pintor.drawPixmap(rectangulo_tramo, pixmap_caverna_entidades, origen_tramo);
            paso++;
        }
        return;
    }

    auto iterador_visual = mapa_visual_entidades.find(tipo_entidad);
    if (iterador_visual != mapa_visual_entidades.end() &&
        iterador_visual->second.pixmap != nullptr && !iterador_visual->second.pixmap->isNull()) {
        pintor.drawPixmap(
            rectangulo_destino,
            *iterador_visual->second.pixmap,
            iterador_visual->second.rectangulo_origen);
    }
}

void RenderizadorDeLienzo::dibujar_flecha_orientacion(
    QPainter& pintor, const QRect& rectangulo, Direccion orientacion, int tamano_casilla_px) const {
    QPolygon flecha;
    int centro_x = rectangulo.center().x();
    int centro_y = rectangulo.center().y();
    int radio_flecha = std::max(4, tamano_casilla_px / 5);

    if (orientacion == Direccion::ABAJO) {
        int y_borde = rectangulo.bottom() - 1;
        flecha << QPoint(centro_x - radio_flecha, y_borde - radio_flecha)
               << QPoint(centro_x + radio_flecha, y_borde - radio_flecha)
               << QPoint(centro_x, y_borde);
    } else if (orientacion == Direccion::ARRIBA) {
        int y_borde = rectangulo.top() + 1;
        flecha << QPoint(centro_x - radio_flecha, y_borde + radio_flecha)
               << QPoint(centro_x + radio_flecha, y_borde + radio_flecha)
               << QPoint(centro_x, y_borde);
    } else if (orientacion == Direccion::DERECHA) {
        int x_borde = rectangulo.right() - 1;
        flecha << QPoint(x_borde - radio_flecha, centro_y - radio_flecha)
               << QPoint(x_borde - radio_flecha, centro_y + radio_flecha)
               << QPoint(x_borde, centro_y);
    } else {
        int x_borde = rectangulo.left() + 1;
        flecha << QPoint(x_borde + radio_flecha, centro_y - radio_flecha)
               << QPoint(x_borde + radio_flecha, centro_y + radio_flecha)
               << QPoint(x_borde, centro_y);
    }

    pintor.setBrush(QColor(255, 255, 255, 230));
    pintor.setPen(QPen(Qt::black, 1));
    pintor.drawPolygon(flecha);
    pintor.setBrush(Qt::NoBrush);
}

void RenderizadorDeLienzo::dibujar_overlay_puesto_comerciante(
    QPainter& pintor, const MapaEditable& mapa, TipoEntidad tipo_entidad, int columna, int fila,
    Direccion orientacion, const QRect& rectangulo, int tamano_casilla_px, bool es_preview,
    bool estado_positivo) const {
    QColor color_base = obtener_color_entidad(tipo_entidad);

    auto iterador_visual = mapa_visual_entidades.find(tipo_entidad);
    if (iterador_visual != mapa_visual_entidades.end() &&
        iterador_visual->second.pixmap != nullptr && !iterador_visual->second.pixmap->isNull()) {
        if (es_preview) {
            pintor.save();
            pintor.setOpacity(estado_positivo ? 0.65 : 0.40);
        }
        pintor.drawPixmap(
            rectangulo,
            *iterador_visual->second.pixmap,
            iterador_visual->second.rectangulo_origen);
        if (es_preview) {
            pintor.restore();
        }
    } else if (!es_preview) {
        QColor color_translucido = color_base;
        color_translucido.setAlpha(ALFA_COLOR_TRANSLUCIDO_ENTIDAD);
        pintor.fillRect(rectangulo, color_translucido);
    }

    pintor.setBrush(Qt::NoBrush);
    if (es_preview) {
        pintor.setPen(
            QPen(estado_positivo ? QColor(0, 255, 0) : QColor(255, 0, 0), GROSOR_BORDE_NORMAL));
    } else if (estado_positivo) {
        pintor.setPen(QPen(QColor(255, 215, 0), GROSOR_BORDE_SELECCIONADO));
    } else {
        pintor.setPen(QPen(color_base, GROSOR_BORDE_NORMAL));
    }
    pintor.drawRect(rectangulo);

    dibujar_flecha_orientacion(pintor, rectangulo, orientacion, tamano_casilla_px);

    int columna_interaccion = 0;
    int fila_interaccion = 0;
    int columna_atencion = 0;
    int fila_atencion = 0;
    mapa.calcular_interaccion_puesto(
        columna,
        fila,
        orientacion,
        columna_interaccion,
        fila_interaccion,
        columna_atencion,
        fila_atencion);
    QRect rectangulo_punto_venta(
        columna_interaccion * tamano_casilla_px,
        fila_interaccion * tamano_casilla_px,
        tamano_casilla_px,
        tamano_casilla_px);
    QColor color_venta = es_preview ? (estado_positivo ? QColor(0, 255, 127) : QColor(255, 0, 0))
                                    : (estado_positivo ? QColor(0, 255, 127) : QColor(0, 206, 209));
    pintor.setBrush(Qt::NoBrush);
    pintor.setPen(QPen(color_venta, GROSOR_BORDE_NORMAL, Qt::DashLine));
    pintor.drawRect(rectangulo_punto_venta);

    if (!es_preview) {
        int alto_insignia = tamano_casilla_px > 24 ? 12 : 9;
        QRect rectangulo_insignia(
            rectangulo_punto_venta.x(),
            rectangulo_punto_venta.bottom() - alto_insignia + 1,
            rectangulo_punto_venta.width(),
            alto_insignia);
        pintor.fillRect(rectangulo_insignia, QColor(0, 0, 0, 180));
        pintor.setPen(color_venta);
        QFont fuente_venta = pintor.font();
        fuente_venta.setBold(true);
        fuente_venta.setPointSize(tamano_casilla_px > 24 ? 6 : 5);
        pintor.setFont(fuente_venta);
        pintor.drawText(rectangulo_insignia, Qt::AlignCenter, "Venta");
    }
}

void RenderizadorDeLienzo::dibujar_entidad(
    QPainter& pintor, const MapaEditable& mapa, const EntidadDelMapa& entidad,
    const QRect& rectangulo_entidad, bool es_seleccionada, int tamano_casilla_px) const {
    TipoEntidad tipo_entidad = entidad.obtener_tipo();
    int origen_columna = 0;
    int origen_fila = 0;
    entidad.consultar_origen(origen_columna, origen_fila);

    if (ConfiguracionEntidadesEditor::es_puesto_comerciante(tipo_entidad)) {
        dibujar_overlay_puesto_comerciante(
            pintor,
            mapa,
            tipo_entidad,
            origen_columna,
            origen_fila,
            entidad.obtener_orientacion(),
            rectangulo_entidad,
            tamano_casilla_px,
            false,
            es_seleccionada);
        return;
    }

    bool es_entidad_tile_compuesta =
        (tipo_entidad == TipoEntidad::ESCALERA_NIVEL ||
         tipo_entidad == TipoEntidad::SALIDA_CAVERNA ||
         tipo_entidad == TipoEntidad::ENTRADA_CAVERNA);
    if (es_entidad_tile_compuesta) {
        dibujar_visual_entidad(
            pintor,
            &mapa,
            tipo_entidad,
            origen_columna,
            origen_fila,
            rectangulo_entidad,
            tamano_casilla_px);
        if (es_seleccionada) {
            pintor.setBrush(Qt::NoBrush);
            pintor.setPen(QPen(QColor(255, 215, 0), GROSOR_BORDE_SELECCIONADO));
            pintor.drawRect(rectangulo_entidad);
        }
        return;
    }

    QColor color_base = obtener_color_entidad(tipo_entidad);
    QColor color_fondo = color_base;
    color_fondo.setAlpha(ALFA_COLOR_FONDO_ENTIDAD);
    pintor.fillRect(rectangulo_entidad, color_fondo);

    auto iterador_visual = mapa_visual_entidades.find(tipo_entidad);
    if (iterador_visual != mapa_visual_entidades.end() &&
        iterador_visual->second.pixmap != nullptr && !iterador_visual->second.pixmap->isNull()) {
        pintor.drawPixmap(
            rectangulo_entidad,
            *iterador_visual->second.pixmap,
            iterador_visual->second.rectangulo_origen);
    } else {
        QColor color_translucido = color_base;
        color_translucido.setAlpha(ALFA_COLOR_TRANSLUCIDO_ENTIDAD);
        pintor.fillRect(rectangulo_entidad, color_translucido);
    }

    // Indicador punteado de puerta o entrada para estructuras principales
    if (tipo_entidad == TipoEntidad::CABANIA || tipo_entidad == TipoEntidad::CENTRO_COMUNITARIO ||
        tipo_entidad == TipoEntidad::MERCADO) {
        int ancho_casillas = 0;
        int alto_casillas = 0;
        entidad.consultar_dimensiones(ancho_casillas, alto_casillas);

        int columna_puerta = origen_columna;
        int ancho_puerta = 1;
        if (tipo_entidad == TipoEntidad::CABANIA) {
            columna_puerta += COLUMNA_PUERTA_CABANIA;
        } else if (tipo_entidad == TipoEntidad::CENTRO_COMUNITARIO) {
            columna_puerta += COLUMNA_PUERTA_CENTRO_COMUNITARIO;
            ancho_puerta = ANCHO_PUERTA_CENTRO_COMUNITARIO;
        } else {
            columna_puerta += COLUMNA_PUERTA_MERCADO;
            ancho_puerta = ANCHO_PUERTA_MERCADO;
        }

        int fila_puerta = origen_fila + (tipo_entidad == TipoEntidad::CABANIA ? FILA_PUERTA_CABANIA
                                                                              : alto_casillas - 1);
        QRect rectangulo_puerta(
            columna_puerta * tamano_casilla_px,
            fila_puerta * tamano_casilla_px,
            ancho_puerta * tamano_casilla_px,
            tamano_casilla_px);
        pintor.setPen(QPen(QColor(0, 255, 127), GROSOR_BORDE_PUERTA, Qt::DashLine));
        pintor.drawRect(rectangulo_puerta);
    }

    pintor.setBrush(Qt::NoBrush);
    if (es_seleccionada) {
        pintor.setPen(QPen(QColor(255, 215, 0), GROSOR_BORDE_SELECCIONADO));
    } else {
        pintor.setPen(QPen(color_base, GROSOR_BORDE_NORMAL));
    }
    pintor.drawRect(rectangulo_entidad);

    int alto_etiqueta = tamano_casilla_px > 24 ? 16 : 12;
    QRect rectangulo_etiqueta(
        rectangulo_entidad.x(),
        rectangulo_entidad.bottom() - alto_etiqueta,
        rectangulo_entidad.width(),
        alto_etiqueta);
    pintor.fillRect(rectangulo_etiqueta, QColor(0, 0, 0, ALFA_COLOR_FONDO_ETIQUETA));
    pintor.setPen(Qt::white);
    QFont fuente = pintor.font();
    fuente.setBold(true);
    fuente.setPointSize(tamano_casilla_px > 24 ? 8 : 6);
    pintor.setFont(fuente);
    const std::string& texto_entidad = ConfiguracionEntidadesEditor::obtener_nombre(tipo_entidad);
    pintor.drawText(rectangulo_etiqueta, Qt::AlignCenter, QString::fromStdString(texto_entidad));
}

void RenderizadorDeLienzo::dibujar_grilla(
    QPainter& pintor, int cantidad_columnas, int cantidad_filas, int margen,
    int tamano_casilla_px) const {
    pintor.setPen(QColor(0, 0, 0, 45));
    int columna_linea = -margen;
    while (columna_linea <= cantidad_columnas + margen) {
        int x_posicion = columna_linea * tamano_casilla_px;
        pintor.drawLine(
            x_posicion,
            -margen * tamano_casilla_px,
            x_posicion,
            (cantidad_filas + margen) * tamano_casilla_px);
        columna_linea++;
    }
    int fila_linea = -margen;
    while (fila_linea <= cantidad_filas + margen) {
        int y_posicion = fila_linea * tamano_casilla_px;
        pintor.drawLine(
            -margen * tamano_casilla_px,
            y_posicion,
            (cantidad_columnas + margen) * tamano_casilla_px,
            y_posicion);
        fila_linea++;
    }
    if (margen > 0) {
        pintor.setPen(QPen(QColor(100, 140, 180, 110), 1, Qt::DashLine));
        pintor.drawRect(
            0,
            0,
            cantidad_columnas * tamano_casilla_px,
            cantidad_filas * tamano_casilla_px);
    }
}

void RenderizadorDeLienzo::dibujar_previsualizacion(
    QPainter& pintor, const MapaEditable& mapa, const EstadoPreviewLienzo& estado) const {
    int cantidad_columnas = mapa.obtener_cantidad_de_columnas();
    int cantidad_filas = mapa.obtener_cantidad_de_filas();
    int tamano_casilla_px = estado.tamano_casilla_px;

    bool hover_en_area_editable =
        estado.hover_activo &&
        ((estado.sector == SectorActual::CAVERNA)
             ? (estado.columna_hover >= -estado.margen_visible &&
                estado.columna_hover < cantidad_columnas + estado.margen_visible &&
                estado.fila_hover >= -estado.margen_visible &&
                estado.fila_hover < cantidad_filas + estado.margen_visible)
             : mapa.esta_dentro(estado.columna_hover, estado.fila_hover));

    if (estado.modo == ModoEditor::TERRENO && hover_en_area_editable) {
        if (estado.id_tile_actual > 0) {
            pintor.save();
            pintor.setOpacity(0.65);
            dibujar_tile(
                pintor,
                estado.id_tile_actual,
                estado.columna_hover,
                estado.fila_hover,
                tamano_casilla_px);
            pintor.restore();
        }
        QRect rectangulo_hover(
            estado.columna_hover * tamano_casilla_px,
            estado.fila_hover * tamano_casilla_px,
            tamano_casilla_px,
            tamano_casilla_px);
        pintor.setPen(QPen(QColor(255, 255, 255, 220), 2));
        pintor.drawRect(rectangulo_hover);
    } else if (estado.modo == ModoEditor::ESTAMPAR && hover_en_area_editable) {
        try {
            const DefinicionEstampa& estampa =
                CatalogoDeEstampas::obtener_estampa(estado.estampa_a_colocar);
            if (estampa.ancho_casillas <= 0 || estampa.alto_casillas <= 0) {
                return;
            }
            bool puede_colocarse = (estado.sector == SectorActual::CAVERNA &&
                                    !mapa.esta_dentro(estado.columna_hover, estado.fila_hover))
                                       ? false
                                       : mapa.estampa_puede_colocarse_en(
                                             estampa,
                                             estado.columna_hover,
                                             estado.fila_hover);
            if (estado.sector == SectorActual::CAVERNA &&
                (estado.columna_hover < 1 || estado.fila_hover < 1 ||
                 estado.columna_hover + estampa.ancho_casillas > cantidad_columnas - 1 ||
                 estado.fila_hover + estampa.alto_casillas > cantidad_filas - 1)) {
                bool tiene_obstaculo_base = false;
                size_t indice_revision = 0;
                while (indice_revision < estampa.casillas.size() && !tiene_obstaculo_base) {
                    if (estampa.casillas[indice_revision].capa == TipoCapa::ESTRUCTURAS) {
                        tiene_obstaculo_base = true;
                    } else {
                        indice_revision++;
                    }
                }
                puede_colocarse = !tiene_obstaculo_base;
            }

            pintor.save();
            pintor.setOpacity(0.70);
            for (const CasillaEstampa& casilla : estampa.casillas) {
                dibujar_tile(
                    pintor,
                    casilla.id_tile,
                    estado.columna_hover + casilla.desplazamiento_columna,
                    estado.fila_hover + casilla.desplazamiento_fila,
                    tamano_casilla_px);
            }
            pintor.restore();

            QColor color_estampa = puede_colocarse ? QColor(0, 191, 255, ALFA_COLOR_ESTAMPA)
                                                   : QColor(255, 0, 0, ALFA_COLOR_ESTAMPA);
            QPen lapiz_borde(
                puede_colocarse ? QColor(0, 191, 255) : QColor(255, 0, 0),
                GROSOR_BORDE_NORMAL,
                Qt::DashLine);
            pintor.setPen(lapiz_borde);

            std::set<std::pair<int, int>> casillas_unicas;
            for (const CasillaEstampa& casilla : estampa.casillas) {
                casillas_unicas.insert(
                    {casilla.desplazamiento_columna, casilla.desplazamiento_fila});
            }
            for (const std::pair<int, int>& desplazamiento : casillas_unicas) {
                QRect rectangulo_casilla(
                    (estado.columna_hover + desplazamiento.first) * tamano_casilla_px,
                    (estado.fila_hover + desplazamiento.second) * tamano_casilla_px,
                    tamano_casilla_px,
                    tamano_casilla_px);
                pintor.fillRect(rectangulo_casilla, color_estampa);
                pintor.drawRect(rectangulo_casilla);
            }
        } catch (const std::exception&) {
            return;
        }
    } else if (
        estado.modo == ModoEditor::BORRAR && estado.hover_activo &&
        mapa.esta_dentro(estado.columna_hover, estado.fila_hover)) {
        const EstampaUbicada* estampa_hover =
            mapa.buscar_estampa_en_casilla(estado.columna_hover, estado.fila_hover);
        if (estampa_hover != nullptr) {
            QRect rectangulo_borrar(
                estampa_hover->columna * tamano_casilla_px,
                estampa_hover->fila * tamano_casilla_px,
                estampa_hover->ancho * tamano_casilla_px,
                estampa_hover->alto * tamano_casilla_px);
            pintor.fillRect(rectangulo_borrar, QColor(255, 69, 0, 100));
            pintor.setPen(QPen(QColor(255, 69, 0), GROSOR_BORDE_NORMAL, Qt::DashLine));
            pintor.drawRect(rectangulo_borrar);
        } else {
            QRect rectangulo_hover(
                estado.columna_hover * tamano_casilla_px,
                estado.fila_hover * tamano_casilla_px,
                tamano_casilla_px,
                tamano_casilla_px);
            pintor.setPen(QPen(QColor(255, 0, 0, 220), 2));
            pintor.drawRect(rectangulo_hover);
        }
    } else if (estado.modo == ModoEditor::COLOCAR_ENTIDAD && hover_en_area_editable) {
        int ancho_defecto = 1;
        int alto_defecto = 1;
        ConfiguracionEntidadesEditor::consultar_dimensiones_por_defecto(
            estado.entidad_a_colocar,
            ancho_defecto,
            alto_defecto);
        int columna_fantasma = estado.columna_hover;
        int fila_fantasma = estado.fila_hover;
        if (MapaEditable::es_transicion_de_borde(estado.entidad_a_colocar)) {
            mapa.ajustar_posicion_transicion_borde(
                estado.columna_hover,
                estado.fila_hover,
                columna_fantasma,
                fila_fantasma,
                ancho_defecto,
                alto_defecto);
        } else if (estado.entidad_a_colocar == TipoEntidad::ENTRADA_CAVERNA) {
            fila_fantasma = 0;
            if (columna_fantasma < 1) {
                columna_fantasma = 1;
            } else if (columna_fantasma + ancho_defecto > cantidad_columnas - 1) {
                columna_fantasma = std::max(1, cantidad_columnas - 1 - ancho_defecto);
            }
        }
        bool ubicable = mapa.entidad_puede_ubicarse_en(
            estado.entidad_a_colocar,
            columna_fantasma,
            fila_fantasma,
            ancho_defecto,
            alto_defecto,
            0);
        QRect rectangulo_fantasma(
            columna_fantasma * tamano_casilla_px,
            fila_fantasma * tamano_casilla_px,
            ancho_defecto * tamano_casilla_px,
            alto_defecto * tamano_casilla_px);

        if (ConfiguracionEntidadesEditor::es_puesto_comerciante(estado.entidad_a_colocar)) {
            dibujar_overlay_puesto_comerciante(
                pintor,
                mapa,
                estado.entidad_a_colocar,
                columna_fantasma,
                fila_fantasma,
                estado.orientacion_entidad_a_colocar,
                rectangulo_fantasma,
                tamano_casilla_px,
                true,
                ubicable);
        } else if (
            estado.entidad_a_colocar == TipoEntidad::ESCALERA_NIVEL ||
            estado.entidad_a_colocar == TipoEntidad::SALIDA_CAVERNA) {
            pintor.save();
            pintor.setOpacity(ubicable ? 0.80 : 0.45);
            dibujar_visual_entidad(
                pintor,
                &mapa,
                estado.entidad_a_colocar,
                columna_fantasma,
                fila_fantasma,
                rectangulo_fantasma,
                tamano_casilla_px);
            pintor.restore();
            pintor.setBrush(Qt::NoBrush);
            pintor.setPen(
                QPen(ubicable ? QColor(0, 255, 0) : QColor(255, 0, 0), GROSOR_BORDE_NORMAL));
            pintor.drawRect(rectangulo_fantasma);
        } else {
            QColor color_fantasma = ubicable ? QColor(0, 255, 0, ALFA_COLOR_FANTASMA)
                                             : QColor(255, 0, 0, ALFA_COLOR_FANTASMA);
            pintor.fillRect(rectangulo_fantasma, color_fantasma);
            pintor.setPen(
                QPen(ubicable ? QColor(0, 255, 0) : QColor(255, 0, 0), GROSOR_BORDE_NORMAL));
            pintor.drawRect(rectangulo_fantasma);
        }
    } else if (
        estado.modo == ModoEditor::SELECCIONAR_MOVER && estado.arrastrando_entidad &&
        estado.identificador_entidad_seleccionada >= 0) {
        uint32_t id_seleccionada = static_cast<uint32_t>(estado.identificador_entidad_seleccionada);
        const std::vector<EntidadDelMapa>& entidades = mapa.listar_todas_las_entidades();
        const EntidadDelMapa* entidad_ptr = nullptr;
        for (const EntidadDelMapa& entidad : entidades) {
            if (entidad.obtener_identificador() == id_seleccionada) {
                entidad_ptr = &entidad;
                break;
            }
        }
        if (entidad_ptr == nullptr) {
            return;
        }

        int ancho_ent = 0;
        int alto_ent = 0;
        entidad_ptr->consultar_dimensiones(ancho_ent, alto_ent);
        TipoEntidad tipo_ent = entidad_ptr->obtener_tipo();
        bool es_puesto = ConfiguracionEntidadesEditor::es_puesto_comerciante(tipo_ent);

        int columna_arrastre_mostrada = estado.columna_arrastre_actual;
        int fila_arrastre_mostrada = estado.fila_arrastre_actual;
        if (MapaEditable::es_transicion_de_borde(tipo_ent)) {
            mapa.ajustar_posicion_transicion_borde(
                estado.columna_arrastre_actual,
                estado.fila_arrastre_actual,
                columna_arrastre_mostrada,
                fila_arrastre_mostrada,
                ancho_ent,
                alto_ent);
        } else if (tipo_ent == TipoEntidad::ENTRADA_CAVERNA) {
            fila_arrastre_mostrada = 0;
            if (columna_arrastre_mostrada < 1) {
                columna_arrastre_mostrada = 1;
            } else if (columna_arrastre_mostrada + ancho_ent > cantidad_columnas - 1) {
                columna_arrastre_mostrada = std::max(1, cantidad_columnas - 1 - ancho_ent);
            }
        }

        bool ubicable = mapa.entidad_puede_ubicarse_en(
            tipo_ent,
            columna_arrastre_mostrada,
            fila_arrastre_mostrada,
            ancho_ent,
            alto_ent,
            id_seleccionada);
        if (!ubicable && es_puesto) {
            const EntidadDelMapa* otro =
                mapa.buscar_entidad_en_casilla(columna_arrastre_mostrada, fila_arrastre_mostrada);
            if (otro != nullptr && otro->obtener_identificador() != id_seleccionada &&
                ConfiguracionEntidadesEditor::es_puesto_comerciante(otro->obtener_tipo())) {
                ubicable = true;
            }
        }

        QRect rectangulo_arrastre(
            columna_arrastre_mostrada * tamano_casilla_px,
            fila_arrastre_mostrada * tamano_casilla_px,
            ancho_ent * tamano_casilla_px,
            alto_ent * tamano_casilla_px);

        if (es_puesto) {
            dibujar_overlay_puesto_comerciante(
                pintor,
                mapa,
                tipo_ent,
                columna_arrastre_mostrada,
                fila_arrastre_mostrada,
                entidad_ptr->obtener_orientacion(),
                rectangulo_arrastre,
                tamano_casilla_px,
                true,
                ubicable);
        } else if (
            tipo_ent == TipoEntidad::ESCALERA_NIVEL || tipo_ent == TipoEntidad::SALIDA_CAVERNA) {
            pintor.save();
            pintor.setOpacity(ubicable ? 0.80 : 0.45);
            dibujar_visual_entidad(
                pintor,
                &mapa,
                tipo_ent,
                columna_arrastre_mostrada,
                fila_arrastre_mostrada,
                rectangulo_arrastre,
                tamano_casilla_px);
            pintor.restore();
            pintor.setPen(
                QPen(ubicable ? QColor(0, 255, 0) : QColor(255, 0, 0), GROSOR_BORDE_NORMAL));
            pintor.drawRect(rectangulo_arrastre);
        } else {
            QColor color_arrastre = ubicable ? QColor(0, 255, 0, ALFA_COLOR_ARRASTRE)
                                             : QColor(255, 0, 0, ALFA_COLOR_ARRASTRE);
            pintor.fillRect(rectangulo_arrastre, color_arrastre);
            pintor.setPen(
                QPen(ubicable ? QColor(0, 255, 0) : QColor(255, 0, 0), GROSOR_BORDE_NORMAL));
            pintor.drawRect(rectangulo_arrastre);
        }
    }
}

void RenderizadorDeLienzo::renderizar(
    QPainter& pintor, const QRect& rectangulo_widget, const MapaEditable* mapa,
    const EstadoPreviewLienzo& estado) const {
    pintor.setRenderHint(QPainter::Antialiasing, false);

    if (mapa == nullptr) {
        pintor.fillRect(rectangulo_widget, QColor(30, 30, 30));
        pintor.setPen(Qt::white);
        pintor.drawText(rectangulo_widget, Qt::AlignCenter, "Sin mapa cargado");
        return;
    }

    int cantidad_columnas = mapa->obtener_cantidad_de_columnas();
    int cantidad_filas = mapa->obtener_cantidad_de_filas();
    int tamano_casilla_px = estado.tamano_casilla_px;
    int margen = estado.margen_visible;

    pintor.fillRect(rectangulo_widget, QColor(25, 25, 25));

    pintor.save();
    pintor.translate(margen * tamano_casilla_px, margen * tamano_casilla_px);

    dibujar_capa_de_tiles(pintor, *mapa, TipoCapa::SUELO, tamano_casilla_px);
    dibujar_capa_de_tiles(pintor, *mapa, TipoCapa::ESTRUCTURAS, tamano_casilla_px);

    const std::vector<EntidadDelMapa>& entidades = mapa->listar_todas_las_entidades();
    for (const EntidadDelMapa& entidad : entidades) {
        int origen_columna = 0;
        int origen_fila = 0;
        int ancho_casillas = 0;
        int alto_casillas = 0;
        entidad.consultar_origen(origen_columna, origen_fila);
        entidad.consultar_dimensiones(ancho_casillas, alto_casillas);

        QRect rectangulo_entidad(
            origen_columna * tamano_casilla_px,
            origen_fila * tamano_casilla_px,
            ancho_casillas * tamano_casilla_px,
            alto_casillas * tamano_casilla_px);

        bool es_seleccionada =
            (estado.identificador_entidad_seleccionada >= 0 &&
             static_cast<uint32_t>(estado.identificador_entidad_seleccionada) ==
                 entidad.obtener_identificador());
        dibujar_entidad(
            pintor,
            *mapa,
            entidad,
            rectangulo_entidad,
            es_seleccionada,
            tamano_casilla_px);
    }

    dibujar_capa_de_tiles(pintor, *mapa, TipoCapa::FRENTE, tamano_casilla_px);
    dibujar_grilla(pintor, cantidad_columnas, cantidad_filas, margen, tamano_casilla_px);
    dibujar_previsualizacion(pintor, *mapa, estado);

    pintor.restore();
}
