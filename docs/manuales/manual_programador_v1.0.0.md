---
title: "Manual del Programador - Piedra, Papel o Tijera v1.0.0"
author: "Mateo Roberts - E.E.S.T. N.° 1 Eduardo Ader - LPR 5.° año"
---

# 1. Visión general

Programa en C++11 de un solo archivo (`src/main.cpp`). Usa `struct` para modelar una
partida y `<fstream>` para persistirla en `data/historial_partidas.txt` (CSV).

# 2. Compilación

```bash
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o src/piedrapapelotijera.exe
```

Argumento opcional: una semilla numérica (`piedrapapelotijera.exe 42`) para repetir las
jugadas de la consola, útil para pruebas.

# 3. Estructura de datos

```cpp
struct Partida {
    int idPartida;
    string jugador;
    string eleccionJugador;
    string eleccionIA;
    string resultado;
};
```

# 4. Funciones

| Función | Responsabilidad |
|---------|-----------------|
| `nombreJugada(int)` | Convierte 1, 2 o 3 en Piedra, Papel o Tijera. |
| `resolverPartida(int, int)` | Aplica las reglas y devuelve Victoria, Derrota o Empate. |
| `leerEntero()` | Lee un entero, valida y limpia el búfer con `cin.ignore()`. |
| `siguienteId()` | Lee el archivo y devuelve el mayor ID + 1 (autoincremental entre ejecuciones). |
| `guardarEnDisco(const Partida&)` | Escribe una línea CSV con `ofstream` en modo `ios::app`. |
| `mostrarHistorial()` | Lee con `ifstream`, separa con `getline(ss, campo, ',')` y muestra el resumen. |
| `jugar()` | Flujo de una partida completa. |
| `main()` | Menú con `while` hasta elegir la opción 3. |

# 5. Formato del archivo

```
id,jugador,eleccionJugador,eleccionIA,resultado
2,Mateo,Papel,Piedra,Victoria
```

Las comas en el nombre del jugador se reemplazan por espacios para no romper el CSV.

# 6. Decisiones de diseño

- **`ios::app`:** sin esta bandera, `ofstream` trunca el archivo y se perdería el historial.
- **`cin.ignore()`:** después de `cin >> n` queda un `\n` en el búfer; sin limpiarlo,
  `getline` leería una línea vacía y se salteaba el nombre.
- **ID persistente:** se calcula leyendo el archivo, no con un contador en RAM que
  volvería a 1 en cada ejecución.
- **Validación:** se rechazan opciones fuera de rango y entradas no numéricas.

# 7. Control de versiones

Repositorio con dos remotos: `origin` (GitHub) y `gitlab` (GitLab). Cada cambio se
publica con `git push origin main` y `git push gitlab main`.
