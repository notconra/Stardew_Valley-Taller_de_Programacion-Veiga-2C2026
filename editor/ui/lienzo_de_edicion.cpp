#include "lienzo_de_edicion.h"

#include <QEvent>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QPainter>
#include <QPoint>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <optional>
#include <utility>

#include "capa_del_mapa.h"
#include "casilla_del_mapa.h"
#include "entidad_del_mapa.h"
#include "mapa_editable.h"
#include "propiedad_de_casilla.h"
#include "tipo_entidad.h"
#include "tipo_herramienta_editor.h"

LienzoDeEdicion::GuardExpansionCaverna::GuardExpansionCaverna(
    MapaEditable* mapa_objetivo, bool fue_expandido, int columnas_izquierda, int filas_arriba,
    std::optional<MapaEditable> mapa_respaldo)
    : mapa(mapa_objetivo),
      expandido(fue_expandido),
      agregar_izquierda(columnas_izquierda),
      agregar_arriba(filas_arriba),
      respaldo(std::move(mapa_respaldo)),
      confirmado(false) {
}

LienzoDeEdicion::GuardExpansionCaverna::~GuardExpansionCaverna() {
    if (!confirmado && mapa != nullptr && respaldo.has_value()) {
        *mapa = std::move(*respaldo);
    }
}

bool LienzoDeEdicion::GuardExpansionCaverna::fue_expandido() const {
    return expandido;
}

int LienzoDeEdicion::GuardExpansionCaverna::columnas_agregadas_izquierda() const {
    return agregar_izquierda;
}

int LienzoDeEdicion::GuardExpansionCaverna::filas_agregadas_arriba() const {
    return agregar_arriba;
}

void LienzoDeEdicion::GuardExpansionCaverna::confirmar() {
    confirmado = true;
}

uint8_t LienzoDeEdicion::obtener_propiedades_suelo_por_defecto(
    SectorActual sector, bool para_estampa) {
    if (sector == SectorActual::GRANJA) {
        return PropiedadDeCasilla::CULTIVABLE | PropiedadDeCasilla::DECORABLE |
               PropiedadDeCasilla::ADMITE_HIERBA;
    }
    if (sector == SectorActual::CAVERNA) {
        return para_estampa ? (PropiedadDeCasilla::DECORABLE | PropiedadDeCasilla::ADMITE_MINERAL)
                            : PropiedadDeCasilla::BLOQUEA;
    }
    return PropiedadDeCasilla::DECORABLE;
}

const std::map<Direccion, Direccion>& LienzoDeEdicion::obtener_siguiente_orientacion() {
    static const std::map<Direccion, Direccion> SIGUIENTE_ORIENTACION = {
        {Direccion::ABAJO, Direccion::DERECHA},
        {Direccion::DERECHA, Direccion::ARRIBA},
        {Direccion::ARRIBA, Direccion::IZQUIERDA},
        {Direccion::IZQUIERDA, Direccion::ABAJO}};
    return SIGUIENTE_ORIENTACION;
}

LienzoDeEdicion::LienzoDeEdicion(QWidget* padre)
    : QWidget(padre),
      mapa_actual(nullptr),
      sector_actual(SectorActual::GRANJA),
      tamano_casilla_px(TAMANO_CASILLA_DEFECTO_PX),
      modo_actual(ModoEditor::TERRENO),
      id_tile_actual(CatalogoDeTerrenos::obtener_tile_base(SectorActual::GRANJA)),
      propiedades_actuales(obtener_propiedades_suelo_por_defecto(SectorActual::GRANJA, false)),
      entidad_a_colocar(TipoEntidad::CABANIA),
      estampa_a_colocar(TipoEstampa::ESTANQUE_NATURAL),
      orientacion_entidad_a_colocar(Direccion::ABAJO),
      renderizador(),
      identificador_entidad_seleccionada(-1),
      arrastrando_entidad(false),
      columna_arrastre_actual(0),
      fila_arrastre_actual(0),
      desplazamiento_arrastre_columna(0),
      desplazamiento_arrastre_fila(0),
      cursor_activo(false),
      columna_cursor(0),
      fila_cursor(0),
      mouse_presionado(false),
      trazo_terreno_activo(false) {
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    actualizar_tamano_del_lienzo();
}

void LienzoDeEdicion::notificar_cambio_en_mapa() {
    emit mapa_modificado();
    update();
}

void LienzoDeEdicion::establecer_mapa(MapaEditable* mapa, SectorActual sector) {
    mapa_actual = mapa;
    sector_actual = sector;
    renderizador.cargar_tilesets_de_sector(sector);
    identificador_entidad_seleccionada = -1;
    arrastrando_entidad = false;
    cursor_activo = false;
    actualizar_tamano_del_lienzo();
    update();
    emit entidad_seleccionada_cambio(-1);
}

void LienzoDeEdicion::establecer_tamano_casilla(int nuevo_tamano) {
    tamano_casilla_px = std::clamp(nuevo_tamano, TAMANO_CASILLA_MIN_PX, TAMANO_CASILLA_MAX_PX);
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
        emit entidad_seleccionada_cambio(-1);
        notificar_cambio_en_mapa();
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

bool LienzoDeEdicion::esta_en_area_editable(int columna, int fila) const {
    if (mapa_actual == nullptr) {
        return false;
    }
    if (sector_actual == SectorActual::CAVERNA) {
        int margen = obtener_margen_visible();
        return columna >= -margen &&
               columna < mapa_actual->obtener_cantidad_de_columnas() + margen && fila >= -margen &&
               fila < mapa_actual->obtener_cantidad_de_filas() + margen;
    }
    return mapa_actual->esta_dentro(columna, fila);
}

void LienzoDeEdicion::actualizar_tamano_del_lienzo() {
    if (mapa_actual == nullptr) {
        setFixedSize(TAMANO_LIENZO_VACIO_PX, TAMANO_LIENZO_VACIO_PX);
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

LienzoDeEdicion::GuardExpansionCaverna LienzoDeEdicion::preparar_expansion_caverna(
    int& columna, int& fila, int ancho, int alto, bool guardar_respaldo) {
    int agregar_izquierda = 0;
    int agregar_arriba = 0;
    int agregar_derecha = 0;
    int agregar_abajo = 0;
    bool necesita_expansion = calcular_expansion_caverna(
        columna,
        fila,
        ancho,
        alto,
        agregar_izquierda,
        agregar_arriba,
        agregar_derecha,
        agregar_abajo);
    if (!necesita_expansion || mapa_actual == nullptr) {
        return GuardExpansionCaverna(nullptr, false, 0, 0, std::nullopt);
    }

    std::optional<MapaEditable> respaldo;
    if (guardar_respaldo) {
        respaldo = *mapa_actual;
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
    return GuardExpansionCaverna(
        mapa_actual,
        true,
        agregar_izquierda,
        agregar_arriba,
        std::move(respaldo));
}

void LienzoDeEdicion::confirmar_expansion_caverna(GuardExpansionCaverna& expansion) {
    expansion.confirmar();
    if (!expansion.fue_expandido()) {
        return;
    }
    columna_cursor += expansion.columnas_agregadas_izquierda();
    fila_cursor += expansion.filas_agregadas_arriba();
    actualizar_tamano_del_lienzo();
    emit mapa_expandido(
        expansion.columnas_agregadas_izquierda(),
        expansion.filas_agregadas_arriba());
}

void LienzoDeEdicion::ajustar_posicion_entrada_caverna(int ancho, int& columna, int& fila) const {
    if (mapa_actual == nullptr) {
        return;
    }
    int cantidad_columnas = mapa_actual->obtener_cantidad_de_columnas();
    fila = 0;
    if (columna < 1) {
        columna = 1;
    } else if (columna + ancho > cantidad_columnas - 1) {
        columna = std::max(1, cantidad_columnas - 1 - ancho);
    }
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
        notificar_cambio_en_mapa();
        return;
    }
    if (casilla_es_perimetro_protegido(columna, fila)) {
        return;
    }
    if (mapa_actual->buscar_estampa_en_casilla(columna, fila) != nullptr ||
        mapa_actual->casilla_pertenece_a_estanque(columna, fila)) {
        uint32_t tile_base = CatalogoDeTerrenos::obtener_tile_base(sector_actual);
        uint8_t propiedades_base = obtener_propiedades_suelo_por_defecto(sector_actual, true);
        if (mapa_actual->retirar_estampa_en_casilla(columna, fila, tile_base, propiedades_base)) {
            notificar_cambio_en_mapa();
        }
        return;
    }

    uint32_t tile_destino = (sector_actual == SectorActual::CAVERNA)
                                ? 0
                                : CatalogoDeTerrenos::obtener_tile_base(sector_actual);
    uint8_t propiedades_destino = obtener_propiedades_suelo_por_defecto(sector_actual, false);

    CasillaDelMapa actual_suelo =
        mapa_actual->obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila);
    CasillaDelMapa actual_estructuras =
        mapa_actual->obtener_casilla_en_capa(TipoCapa::ESTRUCTURAS, columna, fila);
    CasillaDelMapa actual_frente =
        mapa_actual->obtener_casilla_en_capa(TipoCapa::FRENTE, columna, fila);
    if (actual_suelo.obtener_id_tile() == tile_destino &&
        actual_suelo.obtener_propiedades() == propiedades_destino &&
        actual_estructuras.obtener_id_tile() == 0 && actual_frente.obtener_id_tile() == 0) {
        return;
    }

    mapa_actual->borrar_en_capa(TipoCapa::FRENTE, columna, fila);
    mapa_actual->borrar_en_capa(TipoCapa::ESTRUCTURAS, columna, fila);
    mapa_actual->pintar_en_capa(TipoCapa::SUELO, columna, fila, tile_destino, propiedades_destino);
    notificar_cambio_en_mapa();
}

bool LienzoDeEdicion::casilla_es_perimetro_protegido(int columna, int fila) const {
    if (mapa_actual == nullptr) {
        return false;
    }
    int cantidad_columnas = mapa_actual->obtener_cantidad_de_columnas();
    int cantidad_filas = mapa_actual->obtener_cantidad_de_filas();

    if (sector_actual == SectorActual::MERCADO) {
        return fila <= FILA_FIN_PARED_NORTE_MERCADO || fila >= cantidad_filas - 1 || columna <= 0 ||
               columna >= cantidad_columnas - 1;
    }
    if (sector_actual == SectorActual::GRANJA) {
        return columna == 0 || columna >= cantidad_columnas - 1 ||
               fila < MapaEditable::ALTO_VALLA_NORTE_CASILLAS || fila >= cantidad_filas - 1;
    }
    if (sector_actual == SectorActual::PUEBLO) {
        return columna == 0 || columna >= cantidad_columnas - 1 || fila <= 1 ||
               fila >= cantidad_filas - 2;
    }
    return false;
}

void LienzoDeEdicion::pintar_casilla_en_posicion(int columna, int fila) {
    if (mapa_actual == nullptr) {
        return;
    }
    GuardExpansionCaverna expansion = preparar_expansion_caverna(columna, fila, 1, 1, false);
    confirmar_expansion_caverna(expansion);

    if (!mapa_actual->esta_dentro(columna, fila) || casilla_es_perimetro_protegido(columna, fila) ||
        mapa_actual->casilla_pertenece_a_estanque(columna, fila)) {
        return;
    }

    CasillaDelMapa casilla_actual =
        mapa_actual->obtener_casilla_en_capa(TipoCapa::SUELO, columna, fila);
    if (!expansion.fue_expandido() && casilla_actual.obtener_id_tile() == id_tile_actual &&
        casilla_actual.obtener_propiedades() == propiedades_actuales) {
        return;
    }

    mapa_actual
        ->pintar_en_capa(TipoCapa::SUELO, columna, fila, id_tile_actual, propiedades_actuales);
    trazo_terreno_activo = true;
    notificar_cambio_en_mapa();
}

void LienzoDeEdicion::colocar_estampa_en(int columna, int fila) {
    if (mapa_actual == nullptr) {
        return;
    }
    const DefinicionEstampa* definicion_estampa =
        CatalogoDeEstampas::buscar_estampa(estampa_a_colocar);
    if (definicion_estampa == nullptr || definicion_estampa->tipo == TipoEstampa::NINGUNA) {
        return;
    }

    GuardExpansionCaverna expansion = preparar_expansion_caverna(
        columna,
        fila,
        definicion_estampa->ancho_casillas,
        definicion_estampa->alto_casillas,
        true);

    if (!mapa_actual->estampa_puede_colocarse_en(*definicion_estampa, columna, fila)) {
        return;
    }
    mapa_actual->estampar(*definicion_estampa, columna, fila);
    confirmar_expansion_caverna(expansion);
    notificar_cambio_en_mapa();
}

void LienzoDeEdicion::colocar_entidad_en(int columna, int fila) {
    if (mapa_actual == nullptr) {
        return;
    }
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
        ajustar_posicion_entrada_caverna(ancho_defecto, columna_colocacion, fila_colocacion);
    }

    GuardExpansionCaverna expansion = preparar_expansion_caverna(
        columna_colocacion,
        fila_colocacion,
        ancho_defecto,
        alto_defecto,
        true);

    if (!mapa_actual->entidad_puede_ubicarse_en(
            entidad_a_colocar,
            columna_colocacion,
            fila_colocacion,
            ancho_defecto,
            alto_defecto,
            0)) {
        return;
    }

    uint32_t nuevo_identificador = mapa_actual->ubicar_entidad(
        entidad_a_colocar,
        columna_colocacion,
        fila_colocacion,
        ancho_defecto,
        alto_defecto,
        orientacion_entidad_a_colocar);
    identificador_entidad_seleccionada = static_cast<int>(nuevo_identificador);
    confirmar_expansion_caverna(expansion);
    emit entidad_seleccionada_cambio(identificador_entidad_seleccionada);
    notificar_cambio_en_mapa();
}

void LienzoDeEdicion::seleccionar_entidad_en(int columna, int fila) {
    if (mapa_actual == nullptr) {
        return;
    }
    EntidadDelMapa* entidad_tocada = mapa_actual->buscar_entidad_en_casilla(columna, fila);
    if (entidad_tocada != nullptr) {
        int origen_columna = 0;
        int origen_fila = 0;
        entidad_tocada->consultar_origen(origen_columna, origen_fila);
        identificador_entidad_seleccionada =
            static_cast<int>(entidad_tocada->obtener_identificador());
        arrastrando_entidad = true;
        desplazamiento_arrastre_columna = columna - origen_columna;
        desplazamiento_arrastre_fila = fila - origen_fila;
        columna_arrastre_actual = origen_columna;
        fila_arrastre_actual = origen_fila;
        emit entidad_seleccionada_cambio(identificador_entidad_seleccionada);
    } else {
        identificador_entidad_seleccionada = -1;
        arrastrando_entidad = false;
        desplazamiento_arrastre_columna = 0;
        desplazamiento_arrastre_fila = 0;
        emit entidad_seleccionada_cambio(-1);
    }
    update();
}

void LienzoDeEdicion::finalizar_arrastre_entidad() {
    if (!arrastrando_entidad || identificador_entidad_seleccionada < 0 || mapa_actual == nullptr) {
        return;
    }
    arrastrando_entidad = false;
    uint32_t id_seleccionada = static_cast<uint32_t>(identificador_entidad_seleccionada);
    int columna_objetivo = columna_arrastre_actual;
    int fila_objetivo = fila_arrastre_actual;
    int ancho_entidad = 1;
    int alto_entidad = 1;

    if (const EntidadDelMapa* entidad =
            mapa_actual->buscar_entidad_por_identificador(id_seleccionada)) {
        entidad->consultar_dimensiones(ancho_entidad, alto_entidad);
        if (entidad->obtener_tipo() == TipoEntidad::ENTRADA_CAVERNA) {
            ajustar_posicion_entrada_caverna(ancho_entidad, columna_objetivo, fila_objetivo);
        }
    }

    GuardExpansionCaverna expansion = preparar_expansion_caverna(
        columna_objetivo,
        fila_objetivo,
        ancho_entidad,
        alto_entidad,
        true);

    if (!mapa_actual->mover_entidad(id_seleccionada, columna_objetivo, fila_objetivo)) {
        update();
        return;
    }
    confirmar_expansion_caverna(expansion);
    notificar_cambio_en_mapa();
}

void LienzoDeEdicion::rotar_puesto_seleccionado() {
    if (identificador_entidad_seleccionada < 0 || mapa_actual == nullptr) {
        return;
    }
    uint32_t id_seleccionada = static_cast<uint32_t>(identificador_entidad_seleccionada);
    EntidadDelMapa* seleccionada = mapa_actual->buscar_entidad_por_identificador(id_seleccionada);
    if (seleccionada == nullptr ||
        !ConfiguracionEntidadesEditor::es_puesto_comerciante(seleccionada->obtener_tipo())) {
        return;
    }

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
    notificar_cambio_en_mapa();
}

bool LienzoDeEdicion::esta_pintando_con_mouse() const {
    return mouse_presionado && modo_actual == ModoEditor::TERRENO;
}

void LienzoDeEdicion::paintEvent(QPaintEvent* evento) {
    (void)evento;
    QPainter pintor(this);
    EstadoPrevisualizacionLienzo estado;
    estado.sector = sector_actual;
    estado.tamano_casilla_px = tamano_casilla_px;
    estado.margen_visible = obtener_margen_visible();
    estado.modo = modo_actual;
    estado.id_tile_actual = id_tile_actual;
    estado.entidad_a_colocar = entidad_a_colocar;
    estado.estampa_a_colocar = estampa_a_colocar;
    estado.orientacion_entidad_a_colocar = orientacion_entidad_a_colocar;
    estado.id_entidad_seleccionada = identificador_entidad_seleccionada;
    estado.arrastrando_entidad = arrastrando_entidad;
    estado.columna_arrastre_actual = columna_arrastre_actual;
    estado.fila_arrastre_actual = fila_arrastre_actual;
    estado.cursor_activo = cursor_activo;
    estado.columna_cursor = columna_cursor;
    estado.fila_cursor = fila_cursor;

    renderizador.renderizar(pintor, rect(), mapa_actual, estado);
}

void LienzoDeEdicion::mousePressEvent(QMouseEvent* evento) {
    if (mapa_actual == nullptr) {
        return;
    }
    int columna = 0;
    int fila = 0;
    obtener_coordenadas_desde_posicion(evento->pos(), columna, fila);
    if (!esta_en_area_editable(columna, fila)) {
        return;
    }

    if (evento->button() == Qt::RightButton) {
        borrar_en_casilla(columna, fila);
        return;
    }
    if (evento->button() != Qt::LeftButton) {
        return;
    }

    if (modo_actual == ModoEditor::TERRENO) {
        mouse_presionado = true;
        pintar_casilla_en_posicion(columna, fila);
    } else if (modo_actual == ModoEditor::ESTAMPAR) {
        colocar_estampa_en(columna, fila);
    } else if (modo_actual == ModoEditor::COLOCAR_ENTIDAD) {
        colocar_entidad_en(columna, fila);
    } else if (modo_actual == ModoEditor::SELECCIONAR_MOVER) {
        seleccionar_entidad_en(columna, fila);
    } else if (modo_actual == ModoEditor::BORRAR) {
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
    cursor_activo = true;
    columna_cursor = columna;
    fila_cursor = fila;

    emit casilla_apuntada(columna, fila);

    if (mouse_presionado && modo_actual == ModoEditor::TERRENO) {
        pintar_casilla_en_posicion(columna, fila);
    } else if (arrastrando_entidad && modo_actual == ModoEditor::SELECCIONAR_MOVER) {
        columna_arrastre_actual = columna - desplazamiento_arrastre_columna;
        fila_arrastre_actual = fila - desplazamiento_arrastre_fila;
        update();
    } else {
        update();
    }
}

void LienzoDeEdicion::mouseReleaseEvent(QMouseEvent* evento) {
    if (evento->button() != Qt::LeftButton) {
        return;
    }
    mouse_presionado = false;
    if (trazo_terreno_activo) {
        trazo_terreno_activo = false;
        emit trazo_finalizado();
    }
    finalizar_arrastre_entidad();
}

void LienzoDeEdicion::leaveEvent(QEvent* evento) {
    (void)evento;
    cursor_activo = false;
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
            const auto& transiciones = obtener_siguiente_orientacion();
            auto iterador = transiciones.find(orientacion_entidad_a_colocar);
            orientacion_entidad_a_colocar =
                (iterador != transiciones.end()) ? iterador->second : Direccion::ABAJO;
            update();
        }
    } else if (modo_actual == ModoEditor::SELECCIONAR_MOVER) {
        rotar_puesto_seleccionado();
    }
}
