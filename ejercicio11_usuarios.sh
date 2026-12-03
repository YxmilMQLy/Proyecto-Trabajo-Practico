#!/usr/bin/env bash
set -euo pipefail

for g in dev design IA; do
    getent group "$g" >/dev/null || sudo groupadd "$g"
done

crear_usuario() {
    local u="$1" g="$2"
    if ! id "$u" >/dev/null 2>&1; then
        sudo useradd -m -s /bin/bash -g "$g" "$u"
    fi
}

crear_usuario juanx dev
crear_usuario maria12 dev
crear_usuario roberto design
crear_usuario jose9 design
crear_usuario arkan1 design
crear_usuario hopeX IA
crear_usuario julia20 IA
crear_usuario s4m IA
crear_usuario gr1c1a IA

for u in juanx maria12 roberto jose9 arkan1 hopeX julia20 s4m gr1c1a; do
    echo "Asignar contrasena a $u"
    sudo passwd "$u"
done

echo "=== Grupos ==="
getent group dev design IA
echo "=== Usuarios ==="
for u in juanx maria12 roberto jose9 arkan1 hopeX julia20 s4m gr1c1a; do id "$u"; done
sudo cp /etc/passwd ./passwd
sudo cp /etc/group ./group
