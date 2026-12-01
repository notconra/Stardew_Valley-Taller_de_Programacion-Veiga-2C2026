#include "renderizador_de_entidades.h"

#include <QFont>
#include <QPen>
#include <QPoint>
#include <QPolygon>
#include <QString>
#include <algorithm>
#include <cstdint>
#include <map>
#include <string>

#include "capa_del_mapa.h"
#include "catalogo_de_estampas.h"
#include "mapa_editable.h"
#include "perimetros/generador_perimetro_caverna.h"
#include "renderizador_de_lienzo.h"
#include "tipo_herramienta_editor.h"

RenderizadorDeEntidades::RenderizadorDeEntidades()
    : pixmap_cabania(QString(RUTA_SPRITE_CABANIA)),
      pixmap_caverna_entidades(QString(RUTA_SPRITE_CAVERNA)),
      pixmap_pueblo_entidades(QString(RUTA_SPRITE_PUEBLO)),
      pixmap_mercado(),
      mapa_visual_entidades() {
    inicializar_catalogo_visual();
}

void RenderizadorDeEntidades::inicializar_catalogo_visual() {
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
    };
}

QColor RenderizadorDeEntidades::obtener_color_entidad(TipoEntidad tipo) {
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
        {TipoEntidad::TRANSICION_GRANJA, QColor(50, 168, 82)},
    };

    auto iterador = COLORES_ENTIDADES.find(tipo);
    if (iterador != COLORES_ENTIDADES.end()) {
        return iterador->second;
    }
    return QColor(100, 100, 100);
}

void RenderizadorDeEntidades::ajustar_posicion_entidad(
    const MapaEditable& mapa, TipoEntidad tipo_entidad, int& columna, int& fila, int& ancho,
    int& alto) {
    if (MapaEditable::es_transicion_de_borde(tipo_entidad)) {
        int col_entrada = columna;
        int fila_entrada = fila;
        mapa.ajustar_posicion_transicion_borde(
            col_entrada,
            fila_entrada,
            columna,
            fila,
            ancho,
            alto);
    } else if (tipo_entidad == TipoEntidad::ENTRADA_CAVERNA) {
        fila = 0;
        int columnas = mapa.obtener_cantidad_de_columnas();
        if (columna < 1) {
            columna = 1;
        } else if (columna + ancho > columnas - 1) {
            columna = std::max(1, columnas - 1 - ancho);
        }
    }
}

void RenderizadorDeEntidades::dibujar_visual_entidad(
    QPainter& pintor, const RenderizadorDeLienzo& renderizador_tiles, const MapaEditable* mapa,
    TipoEntidad tipo_entidad, int origen_columna, int origen_fila, const QRect& rectangulo_destino,
    int tamano_casilla_px) const {
    if (tipo_entidad == TipoEntidad::ENTRADA_CAVERNA) {
        for (int fila_local = 0; fila_local < 4; ++fila_local) {
            for (int columna_local = 0; columna_local < 3; ++columna_local) {
                renderizador_tiles.dibujar_tile(
                    pintor,
                    CatalogoDeEstampas::obtener_tile_suelo_cueva(fila_local, columna_local),
                    origen_columna + columna_local,
                    origen_fila + fila_local,
                    tamano_casilla_px);
                renderizador_tiles.dibujar_tile(
                    pintor,
                    CatalogoDeEstampas::obtener_tile_estructuras_cueva(fila_local, columna_local),
                    origen_columna + columna_local,
                    origen_fila + fila_local,
                    tamano_casilla_px);
            }
        }
        return;
    }

    if (tipo_entidad == TipoEntidad::SALIDA_CAVERNA && !pixmap_caverna_entidades.isNull()) {
        pintor.drawPixmap(rectangulo_destino, pixmap_caverna_entidades, QRect(48, 112, 16, 16));
        int altura_escalera = 0;
        if (mapa != nullptr) {
            while (altura_escalera < 4) {
                int fila_objetivo = origen_fila - (altura_escalera + 1);
                if (!mapa->esta_dentro(origen_columna, fila_objetivo)) {
                    break;
                }
                uint32_t tile_muro = mapa->obtener_casilla_en_capa(
                                             TipoCapa::ESTRUCTURAS,
                                             origen_columna,
                                             fila_objetivo)
                                         .obtener_id_tile();
                if (!GeneradorPerimetroCaverna::es_tile_muro(tile_muro)) {
                    break;
                }
                altura_escalera++;
            }
        }
        if (altura_escalera == 0) {
            altura_escalera = 3;
        }

        for (int paso = 1; paso <= altura_escalera; ++paso) {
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
        }
        return;
    }

    auto iterador = mapa_visual_entidades.find(tipo_entidad);
    if (iterador != mapa_visual_entidades.end() && iterador->second.pixmap != nullptr &&
        !iterador->second.pixmap->isNull()) {
        pintor.drawPixmap(
            rectangulo_destino,
            *iterador->second.pixmap,
            iterador->second.rectangulo_origen);
    }
}

void RenderizadorDeEntidades::dibujar_flecha_orientacion(
    QPainter& pintor, const QRect& rectangulo, Direccion orientacion, int tamano_casilla_px) {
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

void RenderizadorDeEntidades::dibujar_indicador_puerta(
    QPainter& pintor, TipoEntidad tipo_entidad, int origen_columna, int origen_fila,
    int alto_casillas, int tamano_casilla_px) {
    static const std::map<TipoEntidad, IndicadorPuerta> PUERTAS_POR_ENTIDAD = {
        {TipoEntidad::CABANIA, {COLUMNA_PUERTA_CABANIA, FILA_PUERTA_CABANIA, false, 1}},
        {TipoEntidad::CENTRO_COMUNITARIO,
         {COLUMNA_PUERTA_CENTRO_COMUNITARIO, 0, true, ANCHO_PUERTA_CENTRO_COMUNITARIO}},
        {TipoEntidad::MERCADO, {COLUMNA_PUERTA_MERCADO, 0, true, ANCHO_PUERTA_MERCADO}},
    };

    auto iterador = PUERTAS_POR_ENTIDAD.find(tipo_entidad);
    if (iterador == PUERTAS_POR_ENTIDAD.end()) {
        return;
    }

    const IndicadorPuerta& puerta = iterador->second;
    int columna_puerta = origen_columna + puerta.columna_relativa;
    int fila_puerta =
        origen_fila + (puerta.usa_fila_inferior ? (alto_casillas - 1) : puerta.fila_relativa);
    QRect rectangulo_puerta(
        columna_puerta * tamano_casilla_px,
        fila_puerta * tamano_casilla_px,
        puerta.ancho * tamano_casilla_px,
        tamano_casilla_px);
    pintor.setPen(QPen(QColor(0, 255, 127), GROSOR_BORDE_PUERTA, Qt::DashLine));
    pintor.drawRect(rectangulo_puerta);
}

void RenderizadorDeEntidades::dibujar_casilla_interaccion_puesto(
    QPainter& pintor, const MapaEditable& mapa, int columna, int fila, Direccion orientacion,
    int tamano_casilla_px, const QColor& color_borde, bool mostrar_etiqueta_venta) {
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
    pintor.setBrush(Qt::NoBrush);
    pintor.setPen(QPen(color_borde, GROSOR_BORDE_NORMAL, Qt::DashLine));
    pintor.drawRect(rectangulo_punto_venta);

    if (!mostrar_etiqueta_venta) {
        return;
    }
    int alto_insignia = tamano_casilla_px > 24 ? 12 : 9;
    QRect rectangulo_insignia(
        rectangulo_punto_venta.x(),
        rectangulo_punto_venta.bottom() - alto_insignia + 1,
        rectangulo_punto_venta.width(),
        alto_insignia);
    pintor.fillRect(rectangulo_insignia, QColor(0, 0, 0, 180));
    pintor.setPen(color_borde);
    QFont fuente_venta = pintor.font();
    fuente_venta.setBold(true);
    fuente_venta.setPointSize(tamano_casilla_px > 24 ? 6 : 5);
    pintor.setFont(fuente_venta);
    pintor.drawText(rectangulo_insignia, Qt::AlignCenter, "Venta");
}

void RenderizadorDeEntidades::dibujar_puesto_colocado(
    QPainter& pintor, const MapaEditable& mapa, TipoEntidad tipo_entidad, int columna, int fila,
    Direccion orientacion, const QRect& rectangulo, int tamano_casilla_px, bool es_seleccionada) {
    QColor color_base = obtener_color_entidad(tipo_entidad);
    QColor color_translucido = color_base;
    color_translucido.setAlpha(ALFA_COLOR_TRANSLUCIDO_ENTIDAD);
    pintor.fillRect(rectangulo, color_translucido);

    pintor.setBrush(Qt::NoBrush);
    if (es_seleccionada) {
        pintor.setPen(QPen(QColor(255, 215, 0), GROSOR_BORDE_SELECCIONADO));
    } else {
        pintor.setPen(QPen(color_base, GROSOR_BORDE_NORMAL));
    }
    pintor.drawRect(rectangulo);

    dibujar_flecha_orientacion(pintor, rectangulo, orientacion, tamano_casilla_px);
    QColor color_venta = es_seleccionada ? QColor(0, 255, 127) : QColor(0, 206, 209);
    dibujar_casilla_interaccion_puesto(
        pintor,
        mapa,
        columna,
        fila,
        orientacion,
        tamano_casilla_px,
        color_venta,
        true);
}

void RenderizadorDeEntidades::dibujar_previsualizacion_puesto(
    QPainter& pintor, const MapaEditable& mapa, int columna, int fila, Direccion orientacion,
    const QRect& rectangulo, int tamano_casilla_px, bool ubicable) {
    QColor color_fondo = ubicable ? QColor(0, 255, 0, ALFA_COLOR_PREVISUALIZACION_PUESTO)
                                  : QColor(255, 0, 0, ALFA_COLOR_PREVISUALIZACION_PUESTO);
    pintor.fillRect(rectangulo, color_fondo);

    pintor.setBrush(Qt::NoBrush);
    pintor.setPen(QPen(ubicable ? QColor(0, 255, 0) : QColor(255, 0, 0), GROSOR_BORDE_NORMAL));
    pintor.drawRect(rectangulo);

    dibujar_flecha_orientacion(pintor, rectangulo, orientacion, tamano_casilla_px);
    QColor color_venta = ubicable ? QColor(0, 255, 127) : QColor(255, 0, 0);
    dibujar_casilla_interaccion_puesto(
        pintor,
        mapa,
        columna,
        fila,
        orientacion,
        tamano_casilla_px,
        color_venta,
        false);
}

void RenderizadorDeEntidades::dibujar_etiqueta_entidad(
    QPainter& pintor, TipoEntidad tipo_entidad, const QRect& rectangulo_entidad,
    int tamano_casilla_px) {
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

void RenderizadorDeEntidades::dibujar_entidad(
    QPainter& pintor, const RenderizadorDeLienzo& renderizador_tiles, const MapaEditable& mapa,
    const EntidadDelMapa& entidad, const QRect& rectangulo_entidad, bool es_seleccionada,
    int tamano_casilla_px) const {
    TipoEntidad tipo_entidad = entidad.obtener_tipo();
    int origen_columna = 0;
    int origen_fila = 0;
    entidad.consultar_origen(origen_columna, origen_fila);

    if (ConfiguracionEntidadesEditor::es_puesto_comerciante(tipo_entidad)) {
        dibujar_puesto_colocado(
            pintor,
            mapa,
            tipo_entidad,
            origen_columna,
            origen_fila,
            entidad.obtener_orientacion(),
            rectangulo_entidad,
            tamano_casilla_px,
            es_seleccionada);
        return;
    }

    if (tipo_entidad == TipoEntidad::ESCALERA_NIVEL ||
        tipo_entidad == TipoEntidad::SALIDA_CAVERNA ||
        tipo_entidad == TipoEntidad::ENTRADA_CAVERNA) {
        dibujar_visual_entidad(
            pintor,
            renderizador_tiles,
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

    int ancho_casillas = 0;
    int alto_casillas = 0;
    entidad.consultar_dimensiones(ancho_casillas, alto_casillas);
    dibujar_indicador_puerta(
        pintor,
        tipo_entidad,
        origen_columna,
        origen_fila,
        alto_casillas,
        tamano_casilla_px);

    pintor.setBrush(Qt::NoBrush);
    if (es_seleccionada) {
        pintor.setPen(QPen(QColor(255, 215, 0), GROSOR_BORDE_SELECCIONADO));
    } else {
        pintor.setPen(QPen(color_base, GROSOR_BORDE_NORMAL));
    }
    pintor.drawRect(rectangulo_entidad);
    dibujar_etiqueta_entidad(pintor, tipo_entidad, rectangulo_entidad, tamano_casilla_px);
}

void RenderizadorDeEntidades::dibujar_previsualizacion_entidad(
    QPainter& pintor, const RenderizadorDeLienzo& renderizador_tiles, const MapaEditable& mapa,
    TipoEntidad tipo_entidad, int columna, int fila, int ancho, int alto, Direccion orientacion,
    int tamano_casilla_px, bool ubicable, int alfa_relleno) const {
    QRect rectangulo(
        columna * tamano_casilla_px,
        fila * tamano_casilla_px,
        ancho * tamano_casilla_px,
        alto * tamano_casilla_px);

    if (ConfiguracionEntidadesEditor::es_puesto_comerciante(tipo_entidad)) {
        dibujar_previsualizacion_puesto(
            pintor,
            mapa,
            columna,
            fila,
            orientacion,
            rectangulo,
            tamano_casilla_px,
            ubicable);
        return;
    }

    QColor color_borde = ubicable ? QColor(0, 255, 0) : QColor(255, 0, 0);
    if (tipo_entidad == TipoEntidad::ESCALERA_NIVEL ||
        tipo_entidad == TipoEntidad::SALIDA_CAVERNA) {
        pintor.save();
        pintor.setOpacity(ubicable ? 0.80 : 0.45);
        dibujar_visual_entidad(
            pintor,
            renderizador_tiles,
            &mapa,
            tipo_entidad,
            columna,
            fila,
            rectangulo,
            tamano_casilla_px);
        pintor.restore();
        pintor.setBrush(Qt::NoBrush);
        pintor.setPen(QPen(color_borde, GROSOR_BORDE_NORMAL));
        pintor.drawRect(rectangulo);
        return;
    }

    QColor color_previo =
        ubicable ? QColor(0, 255, 0, alfa_relleno) : QColor(255, 0, 0, alfa_relleno);
    pintor.fillRect(rectangulo, color_previo);
    pintor.setPen(QPen(color_borde, GROSOR_BORDE_NORMAL));
    pintor.drawRect(rectangulo);
}
