---
title: "Manual de Usuario - Piedra, Papel o Tijera v1.0.0"
author: "Mateo Roberts - E.E.S.T. N.° 1 Eduardo Ader - LPR 5.° año"
---

# 1. ¿Qué es?

Un juego de consola de Piedra, Papel o Tijera contra la computadora. Cada partida queda
guardada en el disco, así que el historial se conserva aunque cierres el programa.

# 2. Requisitos

- Windows 10/11 (PowerShell) o Linux/macOS con `g++` instalado.
- Ejecutar el programa desde la carpeta raíz `piedrapapelotijera/`.

# 3. Cómo iniciar

```powershell
g++ -std=c++11 src/main.cpp -o src/piedrapapelotijera.exe
.\src\piedrapapelotijera.exe
```

# 4. Menú principal

1. **Jugar una partida:** pide tu nombre o apodo y tu jugada (1 = Piedra, 2 = Papel,
   3 = Tijera). La consola elige al azar, muestra el resultado y lo guarda.
2. **Ver historial de partidas:** lista todas las partidas guardadas con un resumen de
   victorias, derrotas y empates.
3. **Salir:** cierra el programa. Los datos quedan guardados.

# 5. Reglas

- Piedra le gana a Tijera, Tijera le gana a Papel y Papel le gana a Piedra.
- Si ambos eligen lo mismo, es empate.

# 6. Dónde se guardan los datos

En `data/historial_partidas.txt`, un renglón por partida. No hace falta borrarlo ni
editarlo. Si lo borrás, el historial vuelve a empezar desde la partida 1.

# 7. Problemas frecuentes

- **"No se pudo abrir el archivo":** ejecutá el programa desde la raíz del repositorio y
  verificá que exista la carpeta `data/`.
- **Escribí una letra en vez de un número:** el programa avisa y vuelve a pedir la opción.
