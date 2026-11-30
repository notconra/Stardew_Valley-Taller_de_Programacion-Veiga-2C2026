#!/usr/bin/env bash
# Instalador de stardew-valley-g17.
#
# Hace, en orden:
#   1. Instala las dependencias con apt (pide sudo).
#   2. Compila el servidor, el cliente, el editor y los tests.
#   3. Corre los tests. Si alguno falla, no instala nada.
#   4. Copia:
#        - los binarios a ~/.local/share/stardew-valley-g17/bin, con un lanzador por programa en
#          ~/.local/bin (stardew-valley-g17-servidor, -cliente y -editor);
#        - los assets a ~/.local/share/stardew-valley-g17/Assets;
#        - la configuración a ~/.config/stardew-valley-g17.
#
# Los programas buscan Assets/, mundos/ y partidas/ en la carpeta desde la que se ejecutan. Por eso
# cada lanzador entra a ~/.local/share/stardew-valley-g17 y ahí ejecuta el binario con el .toml de
# ~/.config/stardew-valley-g17. Los mundos del editor y las partidas guardadas quedan en esa misma
# carpeta, así que los comparten el editor, el servidor y el cliente.
#
# Uso: ./instalar.sh [--sin-dependencias] [--sin-tests] [--solo-copiar] [--pisar-configuracion]
#   --sin-dependencias     no usa apt (las dependencias ya están instaladas)
#   --sin-tests            compila e instala sin correr los tests
#   --solo-copiar          no compila ni corre los tests: copia lo que ya está en build/
#   --pisar-configuracion  reemplaza los .toml instalados (los anteriores quedan como .toml.anterior)
#
# Se ejecuta desde cualquier carpeta: siempre trabaja sobre el repositorio donde está el script.

set -euo pipefail

NOMBRE="stardew-valley-g17"
REPOSITORIO="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CARPETA_DE_COMPILACION="$REPOSITORIO/build"
CARPETA_DE_BINARIOS="$HOME/.local/bin"
CARPETA_DE_DATOS="${XDG_DATA_HOME:-$HOME/.local/share}/$NOMBRE"
CARPETA_DE_CONFIGURACION="${XDG_CONFIG_HOME:-$HOME/.config}/$NOMBRE"
HILOS="$(nproc 2>/dev/null || echo 2)"

# Programa del repositorio -> nombre del lanzador en ~/.local/bin.
PROGRAMAS=(server client editor)
LANZADORES=(servidor cliente editor)

DEPENDENCIAS=(
    build-essential cmake pkg-config git
    libsdl2-dev libsdl2-image-dev libsdl2-mixer-dev libsdl2-ttf-dev
    qt6-base-dev qt6-base-dev-tools
    libgtest-dev
)

instalar_dependencias=true
correr_tests=true
compilar=true
pisar_configuracion=false

for opcion in "$@"; do
    case "$opcion" in
        --sin-dependencias) instalar_dependencias=false ;;
        --sin-tests) correr_tests=false ;;
        --solo-copiar) instalar_dependencias=false; compilar=false; correr_tests=false ;;
        --pisar-configuracion) pisar_configuracion=true ;;
        -h | --help) sed -n '2,25p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "Opción desconocida: $opcion (ver ./instalar.sh --help)" >&2; exit 1 ;;
    esac
done

paso() {
    echo
    echo "==> $1"
}

# 1. Dependencias -----------------------------------------------------------------------------
if $instalar_dependencias; then
    paso "Instalando dependencias (pide sudo)"
    if ! command -v apt-get >/dev/null; then
        echo "No encontré apt-get. Instalá a mano: ${DEPENDENCIAS[*]}" >&2
        echo "y volvé a correr con --sin-dependencias." >&2
        exit 1
    fi
    sudo apt-get update
    sudo apt-get install -y "${DEPENDENCIAS[@]}"
fi

# 2. Compilación ------------------------------------------------------------------------------
if $compilar; then
    paso "Compilando (con $HILOS hilos)"
    cmake -S "$REPOSITORIO" -B "$CARPETA_DE_COMPILACION"
    cmake --build "$CARPETA_DE_COMPILACION" -j"$HILOS" --target "${PROGRAMAS[@]}"
fi

# 3. Tests ------------------------------------------------------------------------------------
if $correr_tests; then
    paso "Compilando y corriendo los tests"
    if ! cmake --build "$CARPETA_DE_COMPILACION" -j"$HILOS" --target tests; then
        echo "No se pudieron compilar los tests (¿está instalado libgtest-dev?)." >&2
        echo "No se instaló nada. Para instalar igual: ./instalar.sh --sin-tests" >&2
        exit 1
    fi
    if ! "$CARPETA_DE_COMPILACION/tests"; then
        echo "Fallaron los tests: no se instaló nada." >&2
        exit 1
    fi
fi

# 4. Copia ------------------------------------------------------------------------------------
paso "Copiando los programas a $CARPETA_DE_DATOS/bin"
for programa in "${PROGRAMAS[@]}"; do
    if [[ ! -x "$CARPETA_DE_COMPILACION/$programa" ]]; then
        echo "Falta $CARPETA_DE_COMPILACION/$programa: compilá antes (sin --solo-copiar)." >&2
        exit 1
    fi
done
mkdir -p "$CARPETA_DE_DATOS/bin"
for programa in "${PROGRAMAS[@]}"; do
    install -m 755 "$CARPETA_DE_COMPILACION/$programa" "$CARPETA_DE_DATOS/bin/$programa"
done

paso "Copiando los assets a $CARPETA_DE_DATOS/Assets"
# Se reemplaza la carpeta entera, así no quedan imágenes viejas que ya no están en el repositorio.
rm -rf "$CARPETA_DE_DATOS/Assets"
cp -r "$REPOSITORIO/Assets" "$CARPETA_DE_DATOS/Assets"
# Acá guardan el editor sus mundos y el servidor sus partidas. Nunca se borran al reinstalar.
mkdir -p "$CARPETA_DE_DATOS/mundos" "$CARPETA_DE_DATOS/partidas"

paso "Copiando la configuración a $CARPETA_DE_CONFIGURACION"
mkdir -p "$CARPETA_DE_CONFIGURACION"
for archivo in servidor.toml cliente.toml; do
    destino="$CARPETA_DE_CONFIGURACION/$archivo"
    if [[ -f "$destino" ]] && ! $pisar_configuracion; then
        echo "Ya existe $destino: lo dejo como está (--pisar-configuracion para reemplazarlo)."
        continue
    fi
    if [[ -f "$destino" ]]; then
        cp "$destino" "$destino.anterior"
    fi
    install -m 644 "$REPOSITORIO/config/$archivo" "$destino"
done

paso "Creando los lanzadores en $CARPETA_DE_BINARIOS"
mkdir -p "$CARPETA_DE_BINARIOS"
for indice in "${!PROGRAMAS[@]}"; do
    programa="${PROGRAMAS[$indice]}"
    lanzador="$CARPETA_DE_BINARIOS/$NOMBRE-${LANZADORES[$indice]}"
    case "$programa" in
        server) argumentos="\"$CARPETA_DE_CONFIGURACION/servidor.toml\" \"\$@\"" ;;
        client) argumentos="\"$CARPETA_DE_CONFIGURACION/cliente.toml\" \"\$@\"" ;;
        *) argumentos="\"\$@\"" ;;
    esac
    cat >"$lanzador" <<EOF
#!/usr/bin/env bash
# Generado por instalar.sh de $NOMBRE: ejecuta $programa desde su carpeta de datos.
cd "$CARPETA_DE_DATOS" || exit 1
exec "$CARPETA_DE_DATOS/bin/$programa" $argumentos
EOF
    chmod 755 "$lanzador"
    echo "  $lanzador"
done

paso "Listo"
echo "Programas instalados:"
for lanzador in "${LANZADORES[@]}"; do
    echo "  $NOMBRE-$lanzador"
done
echo "Configuración: $CARPETA_DE_CONFIGURACION"
echo "Assets, mundos y partidas: $CARPETA_DE_DATOS"
case ":$PATH:" in
    *":$CARPETA_DE_BINARIOS:"*) ;;
    *)
        echo
        echo "Ojo: $CARPETA_DE_BINARIOS no está en el PATH. Agregá esta línea a ~/.bashrc:"
        echo "  export PATH=\"\$HOME/.local/bin:\$PATH\""
        ;;
esac
