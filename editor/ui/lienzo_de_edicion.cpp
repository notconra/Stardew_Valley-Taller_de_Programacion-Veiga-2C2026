#include "lienzo_de_edicion.h"

#include <QEvent>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QPainter>
#include <QPoint>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <exception>
#include <optional>
#include <utility>

#include "capa_del_mapa.h"
#include "casilla_del_mapa.h"
#include "entidad_del_mapa.h"
#include "mapa_editable.h"
#include "propiedad_de_casilla.h"
#include "tipo_entidad.h"
#include "tipo_herramienta_editor.h"

static constexpr int MARGEN_INFINITO_CAVERNA = 6;
static constexpr int PASO_EXPANSION_CAVERNA = 4;

LienzoDeEdicion::LienzoDeEdicion(QWidget* padre)
    : QWidget(padre),
      mapa_actual(nullptr),
      sector_actual(SectorActual::GRANJA),
      tamano_casilla_px(28),
      modo_actual(ModoEditor::TERRENO),
      id_tile_actual(CatalogoDeTerrenos::obtener_tile_base(SectorActual::GRANJA)),
      propiedades_actuales(
          PropiedadDeCasilla::CULTIVABLE | PropiedadDeCasilla::DECORABLE |
          PropiedadDeCasilla::ADMITE_HIERBA),
      entidad_a_colocar(TipoEntidad::CABANIA),
      estampa_a_colocar(TipoEstampa::ESTANQUE_NATURAL),
      orientacion_entidad_a_colocar(Direccion::ABAJO),
      renderizador(),
      identificador_entidad_seleccionada(-1),
      arrastrando_entidad(false),
      columna_arrastre_actual(0),
      fila_arrastre_actual(0),
      offset_arrastre_columna(0),
      offset_arrastre_fila(0),
      hover_activo(false),
      columna_hover(0),
      fila_hover(0),
      mouse_presionado(false),
      trazo_terreno_activo(false) {
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    actualizar_tamano_del_lienzo();
}

void LienzoDeEdicion::establecer_mapa(MapaEditable* mapa, SectorActual sector) {
    mapa_actual = mapa;
    sector_actual = sector;
    renderizador.cargar_tilesets_de_sector(sector);
    identificador_entidad_seleccionada = -1;
    arrastrando_entidad = false;
    hover_activo = false;
    actualizar_tamano_del_lienzo();
    update();
    emit entidad_seleccionada_cambio(-1);
}

void LienzoDeEdicion::establecer_tamano_casilla(int nuevo_tamano) {
    if (nuevo_tamano < 12) {
        nuevo_tamano = 12;
    } else if (nuevo_tamano > 64) {
        nuevo_tamano = 64;
    }
    tamano_casilla_px = nuevo_tamano;
    actualizar_tamano_del_lienzo();
    update();
}

int LienzoDeEdicion::obtener_tamano_casilla() const {
    return tamano_casilla_px;
}

void LienzoDeEdicion::establecer_modo(ModoEditor nuevo_modo) {
    modo_actual = nuevo_modo;
    if (modo_actual != ModoEditor::SELECCIONAR_MOVER) {
        identificador_entidad_seleccionada = -1;
        arrastrando_entidad = false;
        emit entidad_seleccionada_cambio(-1);
    }
    update();
}

void LienzoDeEdicion::establecer_tile(uint32_t nuevo_id_tile, uint8_t nuevas_propiedades) {
    id_tile_actual = nuevo_id_tile;
    propiedades_actuales = nuevas_propiedades;
}

void LienzoDeEdicion::establecer_estampa_a_colocar(TipoEstampa nueva_estampa) {
    estampa_a_colocar = nueva_estampa;
    modo_actual = ModoEditor::ESTAMPAR;
    update();
}

void LienzoDeEdicion::establecer_entidad_a_colocar(TipoEntidad nueva_entidad) {
    entidad_a_colocar = nueva_entidad;
}

bool LienzoDeEdicion::eliminar_entidad_seleccionada() {
    if (mapa_actual == nullptr || identificador_entidad_seleccionada < 0) {
        return false;
    }
    uint32_t identificador = static_cast<uint32_t>(identificador_entidad_seleccionada);
    bool eliminado = mapa_actual->retirar_entidad(identificador);
    if (eliminado) {
        identificador_entidad_seleccionada = -1;
        arrastrando_entidad = false;
        update();
        emit entidad_seleccionada_cambio(-1);
        emit mapa_modificado();
    }
    return eliminado;
}

int LienzoDeEdicion::obtener_margen_visible() const {
    if (sector_actual == SectorActual::CAVERNA) {
        return MARGEN_INFINITO_CAVERNA;
    }
    return 0;
}

void LienzoDeEdicion::obtener_coordenadas_desde_posicion(
    const QPoint& posicion, int& columna, int& fila) const {
    if (tamano_casilla_px <= 0) {
        columna = 0;
        fila = 0;
        return;
    }
    int margen = obtener_margen_visible();
    columna = static_cast<int>(std::floor(static_cast<double>(posicion.x()) / tamano_casilla_px)) -
              margen;
    fila = static_cast<int>(std::floor(static_cast<double>(posicion.y()) / tamano_casilla_px)) -
           margen;
}

void LienzoDeEdicion::actualizar_tamano_del_lienzo() {
    if (mapa_actual == nullptr) {
        setFixedSize(400, 400);
        return;
    }
    int margen = obtener_margen_visible();
    int ancho_total =
        (mapa_actual->obtener_cantidad_de_columnas() + 2 * margen) * tamano_casilla_px;
    int alto_total = (mapa_actual->obtener_cantidad_de_filas() + 2 * margen) * tamano_casilla_px;
    setFixedSize(ancho_total, alto_total);
}

bool LienzoDeEdicion::calcular_expansion_caverna(
    int columna, int fila, int ancho, int alto, int& agregar_izquierda, int& agregar_arriba,
    int& agregar_derecha, int& agregar_abajo) const {
    agregar_izquierda = 0;
    agregar_arriba = 0;
    agregar_derecha = 0;
    agregar_abajo = 0;

    if (mapa_actual == nullptr || sector_actual != SectorActual::CAVERNA) {
        return false;
    }

    int cantidad_columnas = mapa_actual->obtener_cantidad_de_columnas();
    int cantidad_filas = mapa_actual->obtener_cantidad_de_filas();

    if (columna < 1) {
        agregar_izquierda = (1 - columna) + PASO_EXPANSION_CAVERNA;
    }
    if (fila < 1) {
        agregar_arriba = (1 - fila) + PASO_EXPANSION_CAVERNA;
    }
    if (columna + ancho > cantidad_columnas - 1) {
        agregar_derecha = (columna + ancho - (cantidad_columnas - 1)) + PASO_EXPANSION_CAVERNA;
    }
    if (fila + alto > cantidad_filas - 1) {
        agregar_abajo = (fila + alto - (cantidad_filas - 1)) + PASO_EXPANSION_CAVERNA;
    }

    return agregar_izquierda > 0 || agregar_arriba > 0 || agregar_derecha > 0 || agregar_abajo > 0;
}

void LienzoDeEdicion::aplicar_expansion_caverna(
    int agregar_izquierda, int agregar_arriba, int agregar_derecha, int agregar_abajo, int& columna,
    int& fila) {
    if (mapa_actual == nullptr) {
        return;
    }
    mapa_actual->expandir(
        agregar_izquierda,
        agregar_arriba,
        agregar_derecha,
        agregar_abajo,
        0,
        PropiedadDeCasilla::BLOQUEA);
    columna += agregar_izquierda;
    fila += agregar_arriba;
}

void LienzoDeEdicion::borrar_en_casilla(int columna, int fila) {
    if (mapa_actual == nullptr || !mapa_actual->esta_dentro(columna, fila)) {
        return;
    }
    EntidadDelMapa* entidad_tocada = mapa_actual->buscar_entidad_en_casilla(columna, fila);
    if (entidad_tocada != nullptr) {
        mapa_actual->retirar_entidad(entidad_tocada->obtener_identificador());
        identificador_entidad_seleccionada = -1;
        emit entidad_seleccionada_cambio(-1);
        emit mapa_modificado();
        update();
        return;
    }
    if (casilla_es_perimetro_protegido(columna, fila)) {
        return;
    }
    if (mapa_actual->buscar_estampa_en_casilla(columna, fila) != nullptr ||
        mapa_actual->casilla_pertenece_a_estanque(columna, fila)) {
        uint32_t tile_base = CatalogoDeTerrenos::obtener_tile_base(sector_actual);
        uint8_t prop_base =
            (sector_actual == SectorActual::GRANJA)
                ? (PropiedadDeCasilla::CULTIVABLE | PropiedadDeCasilla::DECORABLE |
                   PropiedadDeCasilla::ADMITE_HIERBA)
                : ((sector_actual == SectorActual::CAVERNA)
                       ? (PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL)
                       : PropiedadDeCasilla::DECORABLE);
        if (mapa_actual->retirar_estanque_en_casilla(columna, fila, tile_base, prop_base)) {
            emit mapa_modificado();
            update();
        }
        return;
    }

    uint32_t tile_destino = (sector_actual == SectorActual::CAVERNA)
                                ? 0
                                : CatalogoDeTerrenos::obtener_tile_base(sector_actual);
    uint8_t prop_destino =
        (sector_actual == SectorActual::CAVERNA)
            ? PropiedadDeCasilla::BLOQUEA
            : ((sector_actual == SectorActual::GRANJA)
                   ? (PropiedadDeCasilla::CULTIVABLE | PropiedadDeCasilla::DECORABLE |
                      PropiedadDeCasilla::ADMITE_HIERBA)
                   : PropiedadDeCasilla::DECORABLE);

    CasillaDelMapa actual_suelo =
        mapa_actual->obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila);
    CasillaDelMapa actual_estructuras =
        mapa_actual->obtener_casilla_en_capa(TipoCapa::ESTRUCTURAS, columna, fila);
    CasillaDelMapa actual_frente =
        mapa_actual->obtener_casilla_en_capa(TipoCapa::FRENTE, columna, fila);
    if (actual_suelo.obtener_id_tile() == tile_destino &&
        actual_suelo.obtener_propiedades() == prop_destino &&
        actual_estructuras.obtener_id_tile() == 0 && actual_frente.obtener_id_tile() == 0) {
        return;
    }

    mapa_actual->borrar_en_capa(TipoCapa::FRENTE, columna, fila);
    mapa_actual->borrar_en_capa(TipoCapa::ESTRUCTURAS, columna, fila);
    mapa_actual->pintar_en_capa(TipoCapa::SUELO, columna, fila, tile_destino, prop_destino);
    emit mapa_modificado();
    update();
}

bool LienzoDeEdicion::casilla_es_perimetro_protegido(int columna, int fila) const {
    if (mapa_actual == nullptr) {
        return false;
    }
    int cantidad_columnas = mapa_actual->obtener_cantidad_de_columnas();
    int cantidad_filas = mapa_actual->obtener_cantidad_de_filas();

    if (sector_actual == SectorActual::MERCADO) {
        if (fila <= 3 || fila >= cantidad_filas - 1 || columna <= 0 ||
            columna >= cantidad_columnas - 1) {
            return true;
        }
        return false;
    } else if (sector_actual == SectorActual::GRANJA) {
        if (columna == 0 || columna >= cantidad_columnas - 1 ||
            fila < MapaEditable::ALTO_VALLA_NORTE_CASILLAS || fila >= cantidad_filas - 1) {
            return true;
        }
    } else if (sector_actual == SectorActual::PUEBLO) {
        if (columna == 0 || columna >= cantidad_columnas - 1 || fila <= 1 ||
            fila >= cantidad_filas - 2) {
            return true;
        }
    }
    return false;
}

void LienzoDeEdicion::pintar_casilla_en_posicion(int columna, int fila) {
    if (mapa_actual == nullptr) {
        return;
    }
    int izq = 0;
    int arr = 0;
    int der = 0;
    int abj = 0;
    bool expandido = calcular_expansion_caverna(columna, fila, 1, 1, izq, arr, der, abj);
    if (expandido) {
        aplicar_expansion_caverna(izq, arr, der, abj, columna, fila);
        columna_hover += izq;
        fila_hover += arr;
        actualizar_tamano_del_lienzo();
        emit mapa_expandido(izq, arr);
    }

    if (!mapa_actual->esta_dentro(columna, fila)) {
        return;
    }
    if (casilla_es_perimetro_protegido(columna, fila)) {
        return;
    }
    if (mapa_actual->casilla_pertenece_a_estanque(columna, fila)) {
        return;
    }

    CasillaDelMapa casilla_actual =
        mapa_actual->obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila);
    if (!expandido && casilla_actual.obtener_id_tile() == id_tile_actual &&
        casilla_actual.obtener_propiedades() == propiedades_actuales) {
        return;
    }

    mapa_actual
        ->pintar_en_capa(TipoCapa::SUELO, columna, fila, id_tile_actual, propiedades_actuales);
    trazo_terreno_activo = true;
    emit mapa_modificado();
    update();
}

bool LienzoDeEdicion::esta_pintando_con_mouse() const {
    return mouse_presionado && modo_actual == ModoEditor::TERRENO;
}

void LienzoDeEdicion::paintEvent(QPaintEvent* evento) {
    (void)evento;
    QPainter pintor(this);
    EstadoPreviewLienzo estado;
    estado.sector = sector_actual;
    estado.tamano_casilla_px = tamano_casilla_px;
    estado.margen_visible = obtener_margen_visible();
    estado.modo = modo_actual;
    estado.id_tile_actual = id_tile_actual;
    estado.entidad_a_colocar = entidad_a_colocar;
    estado.estampa_a_colocar = estampa_a_colocar;
    estado.orientacion_entidad_a_colocar = orientacion_entidad_a_colocar;
    estado.identificador_entidad_seleccionada = identificador_entidad_seleccionada;
    estado.arrastrando_entidad = arrastrando_entidad;
    estado.columna_arrastre_actual = columna_arrastre_actual;
    estado.fila_arrastre_actual = fila_arrastre_actual;
    estado.hover_activo = hover_activo;
    estado.columna_hover = columna_hover;
    estado.fila_hover = fila_hover;

    renderizador.renderizar(pintor, rect(), mapa_actual, estado);
}

void LienzoDeEdicion::mousePressEvent(QMouseEvent* evento) {
    if (mapa_actual == nullptr) {
        return;
    }
    int columna = 0;
    int fila = 0;
    obtener_coordenadas_desde_posicion(evento->pos(), columna, fila);
    int margen = obtener_margen_visible();
    int cantidad_columnas = mapa_actual->obtener_cantidad_de_columnas();
    int cantidad_filas = mapa_actual->obtener_cantidad_de_filas();
    bool dentro_area_editable = (sector_actual == SectorActual::CAVERNA)
                                    ? (columna >= -margen && columna < cantidad_columnas + margen &&
                                       fila >= -margen && fila < cantidad_filas + margen)
                                    : mapa_actual->esta_dentro(columna, fila);
    if (!dentro_area_editable) {
        return;
    }

    if (evento->button() == Qt::LeftButton) {
        if (modo_actual == ModoEditor::TERRENO) {
            mouse_presionado = true;
            pintar_casilla_en_posicion(columna, fila);
        } else if (modo_actual == ModoEditor::ESTAMPAR) {
            try {
                const DefinicionEstampa& definicion_estampa =
                    CatalogoDeEstampas::obtener_estampa(estampa_a_colocar);
                if (definicion_estampa.tipo != TipoEstampa::NINGUNA) {
                    std::optional<MapaEditable> respaldo;
                    int izq = 0;
                    int arr = 0;
                    int der = 0;
                    int abj = 0;
                    bool necesita_expansion = calcular_expansion_caverna(
                        columna,
                        fila,
                        definicion_estampa.ancho_casillas,
                        definicion_estampa.alto_casillas,
                        izq,
                        arr,
                        der,
                        abj);
                    if (necesita_expansion) {
                        respaldo = *mapa_actual;
                        aplicar_expansion_caverna(izq, arr, der, abj, columna, fila);
                    }
                    if (mapa_actual
                            ->estampa_puede_colocarse_en(definicion_estampa, columna, fila)) {
                        mapa_actual->estampar(definicion_estampa, columna, fila);
                        if (necesita_expansion) {
                            columna_hover += izq;
                            fila_hover += arr;
                            actualizar_tamano_del_lienzo();
                            emit mapa_expandido(izq, arr);
                        }
                        emit mapa_modificado();
                        update();
                    } else if (respaldo.has_value()) {
                        *mapa_actual = std::move(*respaldo);
                    }
                }
            } catch (const std::exception&) {
                return;
            }
        } else if (modo_actual == ModoEditor::COLOCAR_ENTIDAD) {
            int ancho_defecto = 1;
            int alto_defecto = 1;
            ConfiguracionEntidadesEditor::consultar_dimensiones_por_defecto(
                entidad_a_colocar,
                ancho_defecto,
                alto_defecto);
            int columna_colocacion = columna;
            int fila_colocacion = fila;
            if (MapaEditable::es_transicion_de_borde(entidad_a_colocar)) {
                mapa_actual->ajustar_posicion_transicion_borde(
                    columna,
                    fila,
                    columna_colocacion,
                    fila_colocacion,
                    ancho_defecto,
                    alto_defecto);
            } else if (entidad_a_colocar == TipoEntidad::ENTRADA_CAVERNA) {
                fila_colocacion = 0;
                if (columna_colocacion < 1) {
                    columna_colocacion = 1;
                } else if (columna_colocacion + ancho_defecto > cantidad_columnas - 1) {
                    columna_colocacion = std::max(1, cantidad_columnas - 1 - ancho_defecto);
                }
            }

            std::optional<MapaEditable> respaldo;
            int izq = 0;
            int arr = 0;
            int der = 0;
            int abj = 0;
            bool necesita_expansion = calcular_expansion_caverna(
                columna_colocacion,
                fila_colocacion,
                ancho_defecto,
                alto_defecto,
                izq,
                arr,
                der,
                abj);
            if (necesita_expansion) {
                respaldo = *mapa_actual;
                aplicar_expansion_caverna(izq, arr, der, abj, columna_colocacion, fila_colocacion);
            }

            if (mapa_actual->entidad_puede_ubicarse_en(
                    entidad_a_colocar,
                    columna_colocacion,
                    fila_colocacion,
                    ancho_defecto,
                    alto_defecto,
                    0)) {
                uint32_t nuevo_id = mapa_actual->ubicar_entidad(
                    entidad_a_colocar,
                    columna_colocacion,
                    fila_colocacion,
                    ancho_defecto,
                    alto_defecto,
                    orientacion_entidad_a_colocar);
                identificador_entidad_seleccionada = static_cast<int>(nuevo_id);
                if (necesita_expansion) {
                    columna_hover += izq;
                    fila_hover += arr;
                    actualizar_tamano_del_lienzo();
                    emit mapa_expandido(izq, arr);
                }
                emit entidad_seleccionada_cambio(identificador_entidad_seleccionada);
                emit mapa_modificado();
                update();
            } else if (respaldo.has_value()) {
                *mapa_actual = std::move(*respaldo);
            }
        } else if (modo_actual == ModoEditor::SELECCIONAR_MOVER) {
            EntidadDelMapa* entidad_tocada = mapa_actual->buscar_entidad_en_casilla(columna, fila);
            if (entidad_tocada != nullptr) {
                int origen_col = 0;
                int origen_fila = 0;
                entidad_tocada->consultar_origen(origen_col, origen_fila);
                identificador_entidad_seleccionada =
                    static_cast<int>(entidad_tocada->obtener_identificador());
                arrastrando_entidad = true;
                offset_arrastre_columna = columna - origen_col;
                offset_arrastre_fila = fila - origen_fila;
                columna_arrastre_actual = origen_col;
                fila_arrastre_actual = origen_fila;
                emit entidad_seleccionada_cambio(identificador_entidad_seleccionada);
            } else {
                identificador_entidad_seleccionada = -1;
                arrastrando_entidad = false;
                offset_arrastre_columna = 0;
                offset_arrastre_fila = 0;
                emit entidad_seleccionada_cambio(-1);
            }
            update();
        } else if (modo_actual == ModoEditor::BORRAR) {
            borrar_en_casilla(columna, fila);
        }
    } else if (evento->button() == Qt::RightButton) {
        borrar_en_casilla(columna, fila);
    }
}

void LienzoDeEdicion::mouseMoveEvent(QMouseEvent* evento) {
    if (mapa_actual == nullptr) {
        return;
    }
    int columna = 0;
    int fila = 0;
    obtener_coordenadas_desde_posicion(evento->pos(), columna, fila);
    hover_activo = true;
    columna_hover = columna;
    fila_hover = fila;

    emit casilla_apuntada(columna, fila);

    if (mouse_presionado && modo_actual == ModoEditor::TERRENO) {
        pintar_casilla_en_posicion(columna, fila);
    } else if (arrastrando_entidad && modo_actual == ModoEditor::SELECCIONAR_MOVER) {
        columna_arrastre_actual = columna - offset_arrastre_columna;
        fila_arrastre_actual = fila - offset_arrastre_fila;
        update();
    } else {
        update();
    }
}

void LienzoDeEdicion::mouseReleaseEvent(QMouseEvent* evento) {
    if (evento->button() == Qt::LeftButton) {
        mouse_presionado = false;
        if (trazo_terreno_activo) {
            trazo_terreno_activo = false;
            emit trazo_finalizado();
        }
        if (arrastrando_entidad && identificador_entidad_seleccionada >= 0 &&
            mapa_actual != nullptr) {
            uint32_t id_seleccionada = static_cast<uint32_t>(identificador_entidad_seleccionada);
            int columna_objetivo = columna_arrastre_actual;
            int fila_objetivo = fila_arrastre_actual;
            int ancho_ent = 1;
            int alto_ent = 1;

            if (const EntidadDelMapa* entidad_ptr =
                    mapa_actual->buscar_entidad_por_identificador(id_seleccionada)) {
                entidad_ptr->consultar_dimensiones(ancho_ent, alto_ent);
                if (entidad_ptr->obtener_tipo() == TipoEntidad::ENTRADA_CAVERNA) {
                    int cantidad_columnas = mapa_actual->obtener_cantidad_de_columnas();
                    fila_objetivo = 0;
                    if (columna_objetivo < 1) {
                        columna_objetivo = 1;
                    } else if (columna_objetivo + ancho_ent > cantidad_columnas - 1) {
                        columna_objetivo = std::max(1, cantidad_columnas - 1 - ancho_ent);
                    }
                }
            }

            std::optional<MapaEditable> respaldo;
            int izq = 0;
            int arr = 0;
            int der = 0;
            int abj = 0;
            bool necesita_expansion = calcular_expansion_caverna(
                columna_objetivo,
                fila_objetivo,
                ancho_ent,
                alto_ent,
                izq,
                arr,
                der,
                abj);
            if (necesita_expansion) {
                respaldo = *mapa_actual;
                aplicar_expansion_caverna(izq, arr, der, abj, columna_objetivo, fila_objetivo);
            }

            bool deslizado =
                mapa_actual->deslizar_entidad(id_seleccionada, columna_objetivo, fila_objetivo);
            arrastrando_entidad = false;
            if (!deslizado) {
                if (respaldo.has_value()) {
                    *mapa_actual = std::move(*respaldo);
                }
                update();
                return;
            }
            if (necesita_expansion) {
                columna_hover += izq;
                fila_hover += arr;
                actualizar_tamano_del_lienzo();
                emit mapa_expandido(izq, arr);
            }
            emit mapa_modificado();
            update();
        }
    }
}

void LienzoDeEdicion::leaveEvent(QEvent* evento) {
    (void)evento;
    hover_activo = false;
    update();
}

void LienzoDeEdicion::rotar_elemento_actual() {
    if (modo_actual == ModoEditor::ESTAMPAR) {
        TipoEstampa nueva_estampa = CatalogoDeEstampas::rotar_estampa(estampa_a_colocar);
        if (nueva_estampa != estampa_a_colocar) {
            establecer_estampa_a_colocar(nueva_estampa);
            emit estampa_rotada(nueva_estampa);
            update();
        }
    } else if (modo_actual == ModoEditor::TERRENO) {
        uint32_t nuevo_id = CatalogoDeTerrenos::rotar_tile_terreno(id_tile_actual);
        if (nuevo_id != id_tile_actual) {
            establecer_tile(nuevo_id, propiedades_actuales);
            emit tile_rotado(nuevo_id);
            update();
        }
    } else if (modo_actual == ModoEditor::COLOCAR_ENTIDAD) {
        if (ConfiguracionEntidadesEditor::es_puesto_comerciante(entidad_a_colocar)) {
            if (orientacion_entidad_a_colocar == Direccion::ABAJO) {
                orientacion_entidad_a_colocar = Direccion::DERECHA;
            } else if (orientacion_entidad_a_colocar == Direccion::DERECHA) {
                orientacion_entidad_a_colocar = Direccion::ARRIBA;
            } else if (orientacion_entidad_a_colocar == Direccion::ARRIBA) {
                orientacion_entidad_a_colocar = Direccion::IZQUIERDA;
            } else {
                orientacion_entidad_a_colocar = Direccion::ABAJO;
            }
            update();
        }
    } else if (
        modo_actual == ModoEditor::SELECCIONAR_MOVER && identificador_entidad_seleccionada >= 0 &&
        mapa_actual != nullptr) {
        uint32_t id_seleccionada = static_cast<uint32_t>(identificador_entidad_seleccionada);
        EntidadDelMapa* seleccionada =
            mapa_actual->buscar_entidad_por_identificador(id_seleccionada);
        if (seleccionada != nullptr &&
            ConfiguracionEntidadesEditor::es_puesto_comerciante(seleccionada->obtener_tipo())) {
            seleccionada->rotar_orientacion();
            int origen_columna = 0;
            int origen_fila = 0;
            seleccionada->consultar_origen(origen_columna, origen_fila);
            int columna_interaccion = 0;
            int fila_interaccion = 0;
            int columna_atencion = 0;
            int fila_atencion = 0;
            mapa_actual->calcular_interaccion_puesto(
                origen_columna,
                origen_fila,
                seleccionada->obtener_orientacion(),
                columna_interaccion,
                fila_interaccion,
                columna_atencion,
                fila_atencion);
            seleccionada->configurar_punto_de_atencion(columna_atencion, fila_atencion);
            emit mapa_modificado();
            update();
        }
    }
}
