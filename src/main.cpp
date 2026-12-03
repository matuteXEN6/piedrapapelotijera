/* ====================================================================
   Materia: Laboratorio de Programación (LPR) - 5° Año
   Institución: E.E.S.T. N.° 1 "Eduardo Ader" - Vicente López
   Archivo: src/main.cpp
   Autor: Mateo Roberts
   Actividad 7 - Mini juego Piedra, Papel o Tijera con persistencia de datos
   Versión: 1.0.0
   Ejecutar SIEMPRE desde la raíz del repositorio (piedrapapelotijera/)
   ==================================================================== */
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>
using namespace std;

// Archivo de persistencia (ruta relativa a la raíz del repositorio)
const string ARCHIVO = "data/historial_partidas.txt";

// ---------------------------------------------------------------
// struct: agrupa los datos de una partida bajo una sola entidad
// ---------------------------------------------------------------
struct Partida
{
    int idPartida;           // identificador autoincremental
    string jugador;          // nombre o apodo del usuario
    string eleccionJugador;  // Piedra, Papel o Tijera
    string eleccionIA;       // jugada pseudoaleatoria de la consola
    string resultado;        // Victoria, Derrota o Empate
};

// ---------------------------------------------------------------
// Lógica del juego
// ---------------------------------------------------------------
string nombreJugada(int n)
{
    if (n == 1)
        return "Piedra";
    if (n == 2)
        return "Papel";
    return "Tijera";
}

// 1 = Piedra, 2 = Papel, 3 = Tijera
string resolverPartida(int jugador, int ia)
{
    if (jugador == ia)
        return "Empate";
    if ((jugador == 1 && ia == 3) || (jugador == 2 && ia == 1) || (jugador == 3 && ia == 2))
        return "Victoria";
    return "Derrota";
}

// ---------------------------------------------------------------
// Entrada de datos con control del búfer
// ---------------------------------------------------------------
// Devuelve el entero leído, -1 si no era un número y -2 si se terminó la entrada.
// Luego de leer, cin.ignore() descarta el '\n' que dejó la tecla Enter en el
// búfer; si no se hiciera, el getline() posterior leería una línea vacía.
int leerEntero()
{
    int n;
    if (!(cin >> n))
    {
        if (cin.eof())
            return -2;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return n;
}

// ---------------------------------------------------------------
// Persistencia en disco
// ---------------------------------------------------------------
// Busca el mayor id guardado para que el siguiente sea autoincremental
int siguienteId()
{
    ifstream archivo(ARCHIVO.c_str());
    string linea;
    int maximo = 0;
    while (getline(archivo, linea))
    {
        int id = atoi(linea.c_str()); // atoi se detiene en la primera coma
        if (id > maximo)
            maximo = id;
    }
    return maximo + 1;
}

// Escritura: ios::app agrega al final sin borrar las partidas anteriores
bool guardarEnDisco(const Partida &p)
{
    ofstream archivo(ARCHIVO.c_str(), ios::app);
    if (!archivo.is_open())
    {
        cout << "[ERROR] No se pudo abrir el archivo " << ARCHIVO << endl;
        return false;
    }
    archivo << p.idPartida << "," << p.jugador << "," << p.eleccionJugador << ","
            << p.eleccionIA << "," << p.resultado << endl;
    archivo.close();
    return true;
}

// Lectura: recorre el archivo línea por línea y separa los campos por coma (CSV)
void mostrarHistorial()
{
    ifstream archivo(ARCHIVO.c_str());
    if (!archivo.is_open())
    {
        cout << "\n[SISTEMA] Todavia no hay partidas registradas." << endl;
        return;
    }

    cout << "\n=====================================================" << endl;
    cout << "                HISTORIAL DE PARTIDAS" << endl;
    cout << "=====================================================" << endl;
    cout << left << setw(5) << "ID" << setw(16) << "Jugador" << setw(9) << "Elegiste"
         << setw(9) << "IA" << "Resultado" << endl;
    cout << "-----------------------------------------------------" << endl;

    string linea;
    int total = 0, victorias = 0, derrotas = 0, empates = 0;
    while (getline(archivo, linea))
    {
        if (linea.empty())
            continue;
        stringstream ss(linea);
        string id, jugador, mia, ia, resultado;
        getline(ss, id, ',');
        getline(ss, jugador, ',');
        getline(ss, mia, ',');
        getline(ss, ia, ',');
        getline(ss, resultado, ',');

        cout << left << setw(5) << id << setw(16) << jugador << setw(9) << mia
             << setw(9) << ia << resultado << endl;

        total++;
        if (resultado == "Victoria")
            victorias++;
        else if (resultado == "Derrota")
            derrotas++;
        else if (resultado == "Empate")
            empates++;
    }
    archivo.close();

    if (total == 0)
    {
        cout << "(el archivo esta vacio)" << endl;
        return;
    }
    cout << "-----------------------------------------------------" << endl;
    cout << "Total: " << total << " | Victorias: " << victorias
         << " | Derrotas: " << derrotas << " | Empates: " << empates << endl;
}

// ---------------------------------------------------------------
// Una partida completa
// ---------------------------------------------------------------
void jugar()
{
    Partida p;

    cout << "\nIngrese su nombre o apodo: ";
    if (!getline(cin, p.jugador))
        return;

    // La coma es el separador del CSV: se reemplaza para no romper el formato
    for (size_t i = 0; i < p.jugador.size(); i++)
        if (p.jugador[i] == ',')
            p.jugador[i] = ' ';
    if (p.jugador.empty())
        p.jugador = "Anonimo";

    int eleccion = 0;
    while (eleccion < 1 || eleccion > 3)
    {
        cout << "1) Piedra  2) Papel  3) Tijera -> Elija: ";
        eleccion = leerEntero();
        if (eleccion == -2)
            return;
        if (eleccion < 1 || eleccion > 3)
            cout << "[ERROR] Opcion no valida. Ingrese 1, 2 o 3." << endl;
    }

    int jugadaIA = rand() % 3 + 1;

    p.idPartida = siguienteId();
    p.eleccionJugador = nombreJugada(eleccion);
    p.eleccionIA = nombreJugada(jugadaIA);
    p.resultado = resolverPartida(eleccion, jugadaIA);

    cout << "\n" << p.jugador << " eligio " << p.eleccionJugador
         << " | La IA eligio " << p.eleccionIA << endl;
    cout << "[RESULTADO] " << p.resultado << endl;

    if (guardarEnDisco(p))
        cout << "[SISTEMA] Partida " << p.idPartida << " guardada en " << ARCHIVO << endl;
}

int main(int argc, char *argv[])
{
    // Semilla opcional por línea de comandos (permite repetir una partida)
    if (argc > 1)
        srand(static_cast<unsigned>(atoi(argv[1])));
    else
        srand(static_cast<unsigned>(time(0)));

    int opcion = 0;
    while (opcion != 3)
    {
        cout << "\n=====================================================" << endl;
        cout << "   PIEDRA, PAPEL O TIJERA - Mateo Roberts" << endl;
        cout << "=====================================================" << endl;
        cout << "1. Jugar una partida" << endl;
        cout << "2. Ver historial de partidas" << endl;
        cout << "3. Salir" << endl;
        cout << "Opcion: ";

        opcion = leerEntero();

        if (opcion == -2)
        {
            cout << "\n[SISTEMA] Fin de la entrada. Programa terminado." << endl;
            break;
        }

        if (opcion == 1)
            jugar();
        else if (opcion == 2)
            mostrarHistorial();
        else if (opcion == 3)
            cout << "\n[SISTEMA] Hasta la proxima!" << endl;
        else
            cout << "[ERROR] Opcion no valida. Ingrese 1, 2 o 3." << endl;
    }
    return 0;
}
