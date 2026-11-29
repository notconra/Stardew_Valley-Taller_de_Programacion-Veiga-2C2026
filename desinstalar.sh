#!/usr/bin/env bash
# Desinstala stardew-valley-g17: borra los lanzadores de ~/.local/bin, los programas y los assets.
#
# Los mundos del editor, las partidas guardadas y la configuración se conservan, salvo con --todo.
#
# Uso: ./desinstalar.sh [--todo]
#   --todo  borra también ~/.local/share/stardew-valley-g17 entera (mundos y partidas incluidos) y
#           ~/.config/stardew-valley-g17

set -euo pipefail

NOMBRE="stardew-valley-g17"
CARPETA_DE_BINARIOS="$HOME/.local/bin"
CARPETA_DE_DATOS="${XDG_DATA_HOME:-$HOME/.local/share}/$NOMBRE"
CARPETA_DE_CONFIGURACION="${XDG_CONFIG_HOME:-$HOME/.config}/$NOMBRE"
LANZADORES=(servidor cliente editor)

borrar_todo=false
for opcion in "$@"; do
    case "$opcion" in
        --todo) borrar_todo=true ;;
        -h | --help) sed -n '2,9p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "Opción desconocida: $opcion (ver ./desinstalar.sh --help)" >&2; exit 1 ;;
    esac
done

for lanzador in "${LANZADORES[@]}"; do
    rm -f "$CARPETA_DE_BINARIOS/$NOMBRE-$lanzador"
done

if $borrar_todo; then
    rm -rf "$CARPETA_DE_DATOS" "$CARPETA_DE_CONFIGURACION"
    echo "Se borró todo lo de $NOMBRE."
else
    rm -rf "$CARPETA_DE_DATOS/bin" "$CARPETA_DE_DATOS/Assets"
    echo "Se borraron los programas y los assets de $NOMBRE."
    echo "Quedan los mundos y las partidas en $CARPETA_DE_DATOS"
    echo "y la configuración en $CARPETA_DE_CONFIGURACION (--todo para borrarlos)."
fi
