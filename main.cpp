// Sobreviviendo a la UNAL: simulador de vida universitaria
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>  // para el cls
#include <locale.h> //para las ñ's
using namespace std;


void imprimirLinea() {
    for (int i = 0; i < 50; i++) {
        cout << '=';
    }
    cout << endl;
}


void mostrarMenu() {
    system("cls");  // borra la pantalla para que solo quede el menu
    imprimirLinea();
    cout << "      SOBREVIVIENDO A LA UNAL\n";
    imprimirLinea();
    cout << "1. Nueva partida\n";
    cout << "2. Continuar partida\n";
    cout << "3. Instrucciones\n";
    cout << "4. Salir\n";
    cout << "Seleccione una opción: ";
}

// Posiciones del arreglo estadisticas[]
const int DINERO = 0;   // en miles de pesos
const int ENERGIA = 1;  // 0 a 100
const int ESTRES = 2;   // 0 a 100
const int SOCIAL = 3;   // 0 a 100
const int NUM_ESTADISTICAS = 4;
const int NUM_MATERIAS = 4;
const int TAM_NOMBRE = 50;

// Datos del horario
const int DIAS = 7;
const int FRANJAS = 4;  // mañana, mediodía, tarde y noche
const string NOMBRES_DIAS[DIAS] = {"Lunes", "Martes", "Miércoles", "Jueves",
                                   "Viernes", "Sábado", "Domingo"};
const string ACTIVIDADES[5] = {"Clase", "Estudiar", "Trabajar", "Salir", "Dormir"};

// Pide las 4 actividades de cada dia y las guarda en la matriz
void armarHorario(int horario[][FRANJAS]) {
    string linea;
    bool valido;
    cout << "\nActividades: 1.Clase 2.Estudiar 3.Trabajar 4.Salir 5.Dormir\n";
    cout << "Escribe 4 números por día (mañana, mediodía, tarde, noche). Ej: 1125\n";
    for (int d = 0; d < DIAS; d++) {
        do {
            cout << NOMBRES_DIAS[d] << ": ";
            getline(cin, linea);
            valido = (linea.size() == FRANJAS);
            for (int f = 0; f < FRANJAS && valido; f++) {
                if (linea[f] < '1' || linea[f] > '5') {
                    valido = false;
                }
            }
            if (!valido) {
                cout << "Escribe exactamente 4 números del 1 al 5.\n";
            }
        } while (!valido);

        for (int f = 0; f < FRANJAS; f++) {
            horario[d][f] = linea[f] - '0';  // convierte el caracter a numero
        }
    }
}

// Muestra la matriz con el nombre de cada actividad
void mostrarHorario(int horario[][FRANJAS]) {
    cout << "\nHorario de la semana:\n";
    for (int d = 0; d < DIAS; d++) {
        cout << NOMBRES_DIAS[d] << ": ";
        for (int f = 0; f < FRANJAS; f++) {
            cout << ACTIVIDADES[horario[d][f] - 1];
            if (f < FRANJAS - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

// Lee materias.txt. Cada linea es: nombre,creditos,dificultad
bool cargarMaterias(string materias[], int creditos[], int dificultad[]) {
    ifstream archivo("materias.txt");
    if (!archivo.is_open()) {
        return false;
    }
    string linea, creditosStr, dificultadStr;
    for (int i = 0; i < NUM_MATERIAS; i++) {
        getline(archivo, linea);
        stringstream slinea(linea);
        getline(slinea, materias[i], ',');
        getline(slinea, creditosStr, ',');
        getline(slinea, dificultadStr, ',');
        creditos[i] = stoi(creditosStr);
        dificultad[i] = stoi(dificultadStr);
    }
    archivo.close();
    return true;
}

void mostrarEstadisticas(char nombre[], int estadisticas[], string materias[], double notas[]) {
    cout << "\nEstudiante: " << nombre << endl;
    cout << "Dinero:      $" << estadisticas[DINERO] << ".000\n";
    cout << "Energía:     " << estadisticas[ENERGIA] << " / 100\n";
    cout << "Estrés:      " << estadisticas[ESTRES] << " / 100\n";
    cout << "Vida social: " << estadisticas[SOCIAL] << " / 100\n";
    for (int i = 0; i < NUM_MATERIAS; i++) {
        cout << materias[i] << ": " << notas[i] << endl;
    }
}

   //todavia no se crea el juego por completo
// Pide el nombre y pone los valores iniciales en los arreglos
void nuevaPartida(char nombre[], int estadisticas[], string materias[], double notas[]) {
    string texto;
    cout << "\n¿Cómo te llamas? ";
    getline(cin, texto);

    // Copia el texto al arreglo de caracteres, sin pasarse del tamano
    int largo = texto.size();
    int i = 0;
    while (i < largo && i < TAM_NOMBRE - 1) {
        nombre[i] = texto[i];
        i++;
    }
    nombre[i] = '\0';

    estadisticas[DINERO] = 300;
    estadisticas[ENERGIA] = 100;
    estadisticas[ESTRES] = 20;
    estadisticas[SOCIAL] = 50;
    for (int j = 0; j < NUM_MATERIAS; j++) {
        notas[j] = 0.0;
    }

    mostrarEstadisticas(nombre, estadisticas, materias, notas);
}

//Para poner iguales y separar las lineas del menu


    //para no escribir presione para continuar todas las veces
void pausar() {
    string linea;
    cout << "\nPresione Enter para continuar...";
    getline(cin, linea);   // espera a que el usuario presione Enter
}

//Un intento de cargar partida
void continuarPartida() {
    ifstream archivo("partida.txt");
    if (archivo.is_open()) {
        cout << "\n[Continuar] Cargando partida...\n";
        archivo.close();
    } else {
        cout << "\nNo hay ninguna partida guardada.\n";
    }
}


     //una guia basica para que el jugador entienda el juego
void mostrarInstrucciones() {
	system("cls");
    cout << endl;
    imprimirLinea();
    cout << "              INSTRUCCIONES\n";
    imprimirLinea();
    cout << "Eres un estudiante de primer semestre de la UNAL.\n";
    cout << "Tu meta es llegar a la semana 8 sin quebrar, sin colapsar\n";
    cout << "de estrés y aprobando tus materias.\n\n";
    cout << "Cada semana armas tu horario y cada día eliges que hacer:\n";
    cout << "  - Estudiar:   sube las notas, gasta energía.\n";
    cout << "  - Ir a clase: sube las notas un poco.\n";
    cout << "  - Trabajar:   da dinero, quita tiempo y energía.\n";
    cout << "  - Salir:      baja el estrés, cuesta dinero.\n";
    cout << "  - Dormir:     recupera energía.\n\n";
    cout << "Cuidado con los eventos aleatorios: parciales, paros,\n";
    cout << "gripas, becas y el temido fin de mes sin plata.\n\n";
    cout << "La partida termina al final del semestre, o antes si\n";
    cout << "tu dinero, energía o vida social llegan a cero, o si\n";
    cout << "el estrés llega a 100.\n";
    cout << "Al final verás tu P.A.P.A y tu título de desempeño.\n";
    imprimirLinea();
    pausar();
}



int main() {
	setlocale(LC_ALL, "Spanish"); //letras en español
    // Datos del usuario y sus estadisticas
    char nombre[TAM_NOMBRE];
    int estadisticas[NUM_ESTADISTICAS];
    double notas[NUM_MATERIAS];

    // Datos de las materias
    string materias[NUM_MATERIAS];
    int creditos[NUM_MATERIAS];
    int dificultad[NUM_MATERIAS];
    if (!cargarMaterias(materias, creditos, dificultad)) {
        cout << "No se encontró el archivo materias.txt\n";
        return 0;
    }

    // Horario: horario[dia][franja] guarda el numero de la actividad
    int horario[DIAS][FRANJAS];

    char opcion;
    string resto;
    do {
        mostrarMenu();
        cin >> opcion;
        getline(cin, resto);  // se come el Enter que dejo cin >>

        switch (opcion) {
            case '1':
                nuevaPartida(nombre, estadisticas, materias, notas);
                armarHorario(horario);
                mostrarHorario(horario);
                pausar();
                break;
            case '2':
                continuarPartida();
                pausar();
                break;
            case '3':
                mostrarInstrucciones();
                break;
            case '4':
                cout << "\nGracias por jugar Sobreviviendo a la UNAL. Hasta pronto!\n";
                break;
            default:
                cout << "Opcion inválida. Escriba solo el numero de la opción.\n";
                pausar();
        }
    } while (opcion != '4');

    return 0;
}
