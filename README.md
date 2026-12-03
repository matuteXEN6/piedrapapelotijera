# piedrapapelotijera

Actividad 7 de Laboratorio de Programación (LPR), 5.° año 3.° A-B, E.E.S.T. N.° 1
"Eduardo Ader", Vicente López (2026): **mini juego Piedra, Papel o Tijera con persistencia
de datos en C++** (`struct` + `fstream`).

- **Autor:** Mateo Roberts
- **Docente:** York Elías Mansilla Muñoz
- **Versión:** 1.0.0

## Descripción

El usuario juega contra la consola y cada partida se guarda en disco, en formato CSV, en
`data/historial_partidas.txt`. Al cerrar y volver a abrir el programa, la opción 2 del menú
sigue mostrando las partidas anteriores porque los datos están en el disco y no en la RAM.

- `struct Partida` agrupa los datos de una partida.
- `ofstream` con `ios::app` agrega al final sin borrar lo anterior.
- `ifstream` + `getline` leen el historial separando los campos por coma.
- `cin.ignore()` limpia el búfer antes de `getline(cin, ...)`.

## Menú

| Opción | Acción |
|--------|--------|
| 1 | Jugar una partida (se guarda automáticamente) |
| 2 | Ver el historial de partidas |
| 3 | Salir |

## Compilar y ejecutar (PowerShell, desde la raíz del repo)

```powershell
g++ -std=c++11 src/main.cpp -o src/piedrapapelotijera.exe
.\src\piedrapapelotijera.exe
```

En Linux/macOS: `g++ -std=c++11 src/main.cpp -o piedrapapelotijera && ./piedrapapelotijera`.
Es importante ejecutar desde la raíz porque el archivo se guarda en `data/`.
Si el equipo no permite compilar se puede usar [OnlineGDB](https://www.onlinegdb.com/).

## Estructura del repositorio

```
piedrapapelotijera/
├── .gitattributes
├── .gitignore
├── LICENSE
├── README.md
├── CHANGELOG.md
├── docs/
│   ├── InformeEEST1_LPR2026_ACT07_G03_RobertsMateo_Informe_v1.0.0.pdf
│   └── manuales/
│       ├── manual_programador_v1.0.0.md / .pdf
│       └── manual_usuario_v1.0.0.md / .pdf
├── src/
│   └── main.cpp
├── data/
│   └── historial_partidas.txt
└── capturas/
    ├── jugada_consola.png
    ├── persistencia_reabrir.png
    └── archivo_disco.png
```

## Repositorios remotos (Dual-Push)

- GitHub: https://github.com/matuteXEN6/piedrapapelotijera
- GitLab: https://gitlab.com/maturoberts7/piedrapapelotijera

```bash
git remote add origin https://github.com/matuteXEN6/piedrapapelotijera.git
git remote add gitlab https://gitlab.com/maturoberts7/piedrapapelotijera.git
git push -u origin main --tags
git push -u gitlab main --tags
```

## Licencia

MIT. Ver [LICENSE](LICENSE).
