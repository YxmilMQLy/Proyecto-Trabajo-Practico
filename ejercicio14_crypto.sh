#!/usr/bin/env bash
set -euo pipefail
if [[ $# -ne 2 ]]; then echo "Uso: $0 bitcoin|ethereum CANTIDAD"; exit 1; fi
moneda=$(tr '[:upper:]' '[:lower:]' <<< "$1")
cantidad="$2"
if ! [[ "$cantidad" =~ ^[0-9]+([.][0-9]+)?$ ]]; then
    echo "Cantidad numerica no valida."; exit 1
fi
case "$moneda" in
    bitcoin) id=bitcoin ;; ethereum) id=ethereum ;;
    *) echo "Use bitcoin o ethereum."; exit 1 ;;
esac
command -v curl >/dev/null || { echo "Instale curl"; exit 1; }
command -v jq >/dev/null || { echo "Instale jq: sudo apt install jq"; exit 1; }
anterior=""
verde=$'\033[32m'; rojo=$'\033[31m'; reset=$'\033[0m'
while true; do
    json=$(curl -fsS --max-time 8 "https://api.coingecko.com/api/v3/simple/price?ids=$id&vs_currencies=usd") || {
        echo "Error consultando API"; sleep 10; continue;
    }
    precio=$(jq -r --arg id "$id" '.[$id].usd // empty' <<< "$json")
    if [[ -z "$precio" || "$precio" == null ]]; then
        echo "Precio no disponible"; sleep 10; continue
    fi
    valor=$(awk -v c="$cantidad" -v p="$precio" 'BEGIN {printf "%.2f",c*p}')
    if [[ -z "$anterior" ]]; then
        echo "$moneda: USD $precio | valor: USD $valor"
    elif awk -v a="$precio" -v b="$anterior" 'BEGIN{exit !(a>b)}'; then
        printf '%sSUBE: USD %s | valor USD %s%s\n' "$verde" "$precio" "$valor" "$reset"
    elif awk -v a="$precio" -v b="$anterior" 'BEGIN{exit !(a<b)}'; then
        printf '%sBAJA: USD %s | valor USD %s%s\n' "$rojo" "$precio" "$valor" "$reset"
    else
        echo "SIN CAMBIO: USD $precio | valor USD $valor"
    fi
    anterior="$precio"
    sleep 10
done
