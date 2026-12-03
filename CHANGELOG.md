# Changelog

Formato basado en [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/).

## [1.0.0] - 2026-12-03

### Agregado
- Juego Piedra, Papel o Tijera contra la consola (`src/main.cpp`).
- `struct Partida` con `idPartida`, `jugador`, `eleccionJugador`, `eleccionIA`, `resultado`.
- Persistencia en `data/historial_partidas.txt` (CSV) con `ofstream` + `ios::app`.
- Lectura del historial con `ifstream` + `getline` y resumen de victorias, derrotas y empates.
- ID autoincremental que continúa entre ejecuciones.
- Validación de entradas y control del búfer con `cin.ignore()`.
- Estructura completa del repositorio, informe APA v7 y manuales de usuario y del programador.
- Publicación en dos remotos (GitHub y GitLab, Dual-Push).
