#!/usr/bin/env bash
set -euo pipefail
B="$PWD/proyecto_sis133"
sudo mkdir -p "$B"/{obj,source,css}
sudo touch "$B/obj/program1.o" "$B/obj/main.o"
sudo touch "$B/source/main.c" "$B/source/generate.c" "$B/source/loads.c"
sudo touch "$B/css/style.css"

sudo chown jos123:programacion "$B/obj"; sudo chmod 777 "$B/obj"
sudo chown jos123:desarrollo "$B/obj/program1.o"; sudo chmod 775 "$B/obj/program1.o"
sudo chown kat3:backend "$B/obj/main.o"; sudo chmod 744 "$B/obj/main.o"

sudo chown vert4:backend "$B/source"; sudo chmod 744 "$B/source"
sudo chown luck5:backend "$B/source/main.c"; sudo chmod 770 "$B/source/main.c"
sudo chown vert4:backend "$B/source/generate.c"; sudo chmod 755 "$B/source/generate.c"
sudo usermod -aG config vert4
sudo chown morX:programacion "$B/source/loads.c"; sudo chmod 665 "$B/source/loads.c"

sudo chown luck5:disenio "$B/css"; sudo chmod 757 "$B/css"
sudo chown jos123:disenio "$B/css/style.css"; sudo chmod 536 "$B/css/style.css"

find "$B" -printf '%M %u:%g %p\n' | sort
ls -lR "$B"
