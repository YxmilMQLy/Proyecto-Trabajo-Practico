# PRACTICA SIS-133

Repositorio del trabajo práctico principal de SIS-133, preparado para Ubuntu.

## Integrantes
- Dilan Ryan Soto Torrejón
- Yamil Mamani Quenta
- Andrés Emanuel Rojas Huayhua

## Alcance
- Ejercicios 1–9: programas C/C++.
- Ejercicios 10–15: comandos y scripts Bash.
- Ejercicios 16–18: virtualización; no son programas fuente.

## Archivos
Los ejercicios de programación están separados por archivo. Las instrucciones de instalación, configuración, usuarios/grupos, directorios/permisos, monitoreo y virtualización se encuentran en `ejercicio10_comandos.txt`, `ejercicio11_usuarios.sh`–`ejercicio15_ram.sh` y `ejercicios16-18_virtualizacion.md`.

## Compilación
Consulta los comandos de compilación al final de cada ejercicio o en `ejercicio10_comandos.txt` para los requisitos del entorno. Para los programas con hilos usa `-pthread`; el ejercicio 9 requiere C++17.

## Precauciones
- Revisa los usuarios y grupos requeridos antes de ejecutar scripts con `sudo`.
- Haz copias de seguridad y coteja los permisos del ejercicio 12 con el enunciado original.
- El ejercicio 11 refleja los grupos principales; no están confirmadas todas las membresías secundarias.
- La imagen del ejercicio 12 está cortada; se implementan solo los elementos legibles.
- El ejercicio 15 puede terminar procesos con `kill -9`; verifica cuidadosamente el proceso antes de confirmar. No está destinado a producción.
- Los ejercicios 16–18 requieren imágenes de instalación obtenidas legalmente y considerar las licencias aplicables.
