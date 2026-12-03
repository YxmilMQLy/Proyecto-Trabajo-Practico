#!/usr/bin/env bash
set -euo pipefail
LOG="alerta_ram.log"
UMBRAL=85

while true; do
    read -r total usada < <(free -m | awk '/^Mem:/ {print $2, $3}')
    if [[ -z "${total:-}" || "$total" -eq 0 ]]; then
        echo "No se pudo leer RAM"; sleep 2; continue
    fi
    porcentaje=$((usada * 100 / total))
    if (( porcentaje > UMBRAL )); then
        linea=$(ps -eo pid=,comm=,rss= --sort=-rss |
          awk '$2 !~ /^(systemd|kthreadd|kworker|init|sshd|dbus-daemon)$/ {print; exit}')
        pid=$(awk '{print $1}' <<< "$linea")
        nombre=$(awk '{print $2}' <<< "$linea")
        if [[ -n "${pid:-}" && -n "${nombre:-}" ]]; then
            fecha=$(date '+%Y-%m-%d')
            hora=$(date '+%H:%M:%S')
            printf '%s %s proceso=%s PID=%s RAM=%s%%\n' \
              "$fecha" "$hora" "$nombre" "$pid" "$porcentaje" | tee -a "$LOG"
            respuesta=""
            read -r -t 5 -p "RAM alta. ¿kill -9 a $nombre (PID $pid)? [s/N]: " respuesta || true
            if [[ "$respuesta" =~ ^[sS]$ ]]; then
                if kill -0 "$pid" 2>/dev/null; then
                    kill -9 "$pid" && echo "Proceso finalizado" || echo "No se pudo finalizar"
                else
                    echo "El proceso ya no existe"
                fi
            else
                echo "No se finalizo el proceso"
            fi
        fi
    fi
    sleep 2
done
