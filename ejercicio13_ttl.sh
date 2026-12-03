#!/usr/bin/env bash
set -euo pipefail
if [[ $# -ne 1 ]]; then echo "Uso: $0 IP_O_HOST"; exit 1; fi
destino="$1"
salida=$(ping -c 1 -W 3 "$destino" 2>/dev/null || true)
ttl=$(grep -oE 'ttl=[0-9]+' <<< "$salida" | head -n1 | cut -d= -f2)
if [[ -z "$ttl" ]]; then
    echo "Sin respuesta ICMP: host inaccesible o ping bloqueado."; exit 2
fi
echo "TTL recibido: $ttl"
if (( ttl <= 64 )); then
    echo "Sistema probable: Linux/Unix (TTL inicial habitual 64)"
elif (( ttl <= 128 )); then
    echo "Sistema probable: Windows (TTL inicial habitual 128)"
else
    echo "Sistema probable: equipo con TTL inicial habitual 255"
fi
echo "Estimacion, no certeza: cada router reduce el TTL."
