#!/bin/bash
# merkle.sh - Calcula el árbol de Merkle de un directorio.
#
# Cada archivo es una HOJA: su hash es sha256(contenido).
# Cada directorio es un NODO: su hash es sha256 de la lista ordenada
# "tipo nombre hash" de sus hijos. Si cambia cualquier archivo,
# cambian los hashes de todos sus directorios ancestros hasta la raíz.
#
# Uso: ./merkle.sh <directorio> [-v]
#   -v  muestra el árbol con el hash de cada nodo

VERBOSE=0

hash_texto() {
    printf '%s' "$1" | sha256sum | cut -d' ' -f1
}

# $1 = ruta, $2 = nivel de profundidad (para la sangría)
merkle() {
    local ruta="$1" nivel="$2" lista="" item nombre h

    # Recorre los hijos en orden alfabético para que el resultado sea determinista
    while IFS= read -r -d '' item; do
        nombre=$(basename "$item")
        if [ -d "$item" ]; then
            h=$(merkle "$item" $((nivel + 1)))
            lista+="D $nombre $h"$'\n'
        elif [ -f "$item" ]; then
            h=$(sha256sum "$item" | cut -d' ' -f1)
            lista+="F $nombre $h"$'\n'
            [ "$VERBOSE" -eq 1 ] && printf '%*s[F] %s  %s\n' $(( (nivel + 1) * 2 )) '' "$nombre" "${h:0:16}" >&2
        fi
    done < <(find "$ruta" -mindepth 1 -maxdepth 1 -print0 | sort -z)

    h=$(hash_texto "$lista")
    [ "$VERBOSE" -eq 1 ] && printf '%*s[D] %s/  %s\n' $((nivel * 2)) '' "$(basename "$ruta")" "${h:0:16}" >&2
    echo "$h"
}

if [ $# -lt 1 ] || [ ! -d "$1" ]; then
    echo "Uso: $0 <directorio> [-v]" >&2
    exit 1
fi
[ "$2" = "-v" ] && VERBOSE=1

raiz=$(merkle "$1" 0)
echo "Raíz de Merkle de '$1': $raiz"
