// Sobreviviendo a la UNAL: simulador de vida universitaria
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>  // para el cls y rand()
#include <ctime>    // para time(), la semilla de rand()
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

// Reglas del juego
const int SEMANAS = 8;
const int GASTOS_SEMANA = 40;  // comida y transporte, en miles de pesos
// Lo que cambia cada actividad en {dinero, energia, estres, vida social}
const int EFECTO[5][NUM_ESTADISTICAS] = {
    {  0,  -5,  2, 0},  // Clase
    {  0,  -8,  4, 0},  // Estudiar
    { 25,  -8,  3, 0},  // Trabajar
    {-20,  -3, -8, 8},  // Salir
    {  0,  15, -3, 0}   // Dormir
};
// Cuanto sube cada nota por actividad (se divide por la dificultad)
const double SUBE_NOTA[5] = {0.06, 0.12, 0, 0, 0};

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

// Aplica cada actividad del horario a las estadisticas y a las notas
void aplicarHorario(int estadisticas[], double notas[], int dificultad[], int horario[][FRANJAS]) {
    for (int d = 0; d < DIAS; d++) {
        for (int f = 0; f < FRANJAS; f++) {
            int a = horario[d][f] - 1;  // posicion de la actividad en EFECTO
            for (int k = 0; k < NUM_ESTADISTICAS; k++) {
                estadisticas[k] += EFECTO[a][k];
            }
            for (int m = 0; m < NUM_MATERIAS; m++) {
                notas[m] += SUBE_NOTA[a] / dificultad[m];
            }
        }
    }
    estadisticas[DINERO] -= GASTOS_SEMANA;
    estadisticas[SOCIAL] -= 10;  // si no sales, pierdes amigos
    cout << "\nGastos de comida y transporte: -$" << GASTOS_SEMANA << ".000\n";
}

// Deja energia, estres y vida social entre 0 y 100, y las notas en maximo 5
void limitar(int estadisticas[], double notas[]) {
    for (int k = ENERGIA; k <= SOCIAL; k++) {
        if (estadisticas[k] > 100) {
            estadisticas[k] = 100;
        }
        if (estadisticas[k] < 0) {
            estadisticas[k] = 0;
        }
    }
    for (int m = 0; m < NUM_MATERIAS; m++) {
        if (notas[m] > 5) {
            notas[m] = 5;
        }
    }
}

// La partida se pierde si un indicador llega a cero o el estres a 100
bool perdio(int estadisticas[]) {
    return estadisticas[DINERO] <= 0 || estadisticas[ENERGIA] <= 0 ||
           estadisticas[ESTRES] >= 100 || estadisticas[SOCIAL] <= 0;
}

// Lee eventos.txt. Cada linea es: nombre,dinero,energia,estres,social,siguiente
// "siguiente" es la linea (contando desde 0) del evento que se dispara despues, o -1 si ninguno.
// Retorna cuantos eventos leyo.
const int MAX_EVENTOS = 20;
int cargarEventos(string eventos[], int efectos[][NUM_ESTADISTICAS], int siguiente[]) {
    ifstream archivo("eventos.txt");
    if (!archivo.is_open()) {
        return 0;
    }
    int n = 0;
    string linea, valor;
    while (n < MAX_EVENTOS && getline(archivo, linea)) {
        stringstream slinea(linea);
        getline(slinea, eventos[n], ',');
        for (int k = 0; k < NUM_ESTADISTICAS; k++) {
            getline(slinea, valor, ',');
            efectos[n][k] = stoi(valor);
        }
        getline(slinea, valor, ',');
        siguiente[n] = stoi(valor);
        n++;
    }
    archivo.close();
    return n;
}

// Funcion recursiva: aplica el evento e y, si dispara otro, se llama a si misma
void aplicarEvento(int e, string eventos[], int efectos[][NUM_ESTADISTICAS], int siguiente[],
                   int estadisticas[]) {
    cout << "Evento: " << eventos[e] << endl;
    for (int k = 0; k < NUM_ESTADISTICAS; k++) {
        estadisticas[k] += efectos[e][k];
    }
    if (siguiente[e] != -1) {
        aplicarEvento(siguiente[e], eventos, efectos, siguiente, estadisticas);
    }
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

// Pide el nombre y pone los valores iniciales en los arreglos
void nuevaPartida(char nombre[], int estadisticas[], string materias[], double notas[],
                  int horario[][FRANJAS]) {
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
    // Horario inicial: todo Dormir (5), para poder "repetir horario" desde la semana 1
    for (int d = 0; d < DIAS; d++) {
        for (int f = 0; f < FRANJAS; f++) {
            horario[d][f] = 5;
        }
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

// Guarda en partida.txt: nombre, semana, estadisticas, notas y horario
void guardarPartida(char nombre[], int estadisticas[], double notas[], int horario[][FRANJAS],
                    int semana) {
    ofstream archivo("partida.txt");
    archivo << nombre << "\n" << semana << "\n";
    for (int k = 0; k < NUM_ESTADISTICAS; k++) {
        archivo << estadisticas[k] << " ";
    }
    archivo << "\n";
    for (int m = 0; m < NUM_MATERIAS; m++) {
        archivo << notas[m] << " ";
    }
    archivo << "\n";
    for (int d = 0; d < DIAS; d++) {
        for (int f = 0; f < FRANJAS; f++) {
            archivo << horario[d][f] << " ";
        }
        archivo << "\n";
    }
    archivo.close();
    cout << "\nPartida guardada.\n";
}

// Lee partida.txt en el mismo orden en que se guardo.
// Retorna la semana guardada, o 0 si no hay partida.
int cargarPartida(char nombre[], int estadisticas[], double notas[], int horario[][FRANJAS]) {
    ifstream archivo("partida.txt");
    if (!archivo.is_open()) {
        return 0;
    }
    int semana;
    archivo.getline(nombre, TAM_NOMBRE);
    archivo >> semana;
    for (int k = 0; k < NUM_ESTADISTICAS; k++) {
        archivo >> estadisticas[k];
    }
    for (int m = 0; m < NUM_MATERIAS; m++) {
        archivo >> notas[m];
    }
    for (int d = 0; d < DIAS; d++) {
        for (int f = 0; f < FRANJAS; f++) {
            archivo >> horario[d][f];
        }
    }
    if (archivo.fail()) {
        semana = 0;  // el archivo esta danado o es de otra version del juego
    }
    archivo.close();
    return semana;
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

// P.A.P.A: promedio de las notas ponderado por los creditos
double calcularPAPA(double notas[], int creditos[]) {
    double suma = 0;
    int totalCreditos = 0;
    for (int m = 0; m < NUM_MATERIAS; m++) {
        suma += notas[m] * creditos[m];
        totalCreditos += creditos[m];
    }
    return suma / totalCreditos;
}

// Muestra el P.A.P.A y el titulo segun el desempeno
void mostrarResultado(int estadisticas[], double notas[], int creditos[]) {
    double papa = calcularPAPA(notas, creditos);
    cout << "\nP.A.P.A: " << papa << endl;
    cout << "Título: ";
    if (perdio(estadisticas)) {
        cout << "Canceló el semestre\n";
    } else if (papa >= 4.0) {
        cout << "Tremenda pepa\n";
    } else if (papa >= 3.0) {
        cout << "Raspando\n";
    } else {
        cout << "Bajo rendimiento académico\n";
    }
}

// Menu de cada semana. Se repite hasta la semana 8 o hasta perder
void jugarPartida(char nombre[], int estadisticas[], string materias[], int creditos[],
                  int dificultad[], double notas[], int horario[][FRANJAS], string eventos[],
                  int efectos[][NUM_ESTADISTICAS], int siguiente[], int numEventos, int semana) {
    char opcion;
    string resto;
    while (semana <= SEMANAS && !perdio(estadisticas)) {
        system("cls");
        imprimirLinea();
        cout << "      SEMANA " << semana << " DE " << SEMANAS << endl;
        imprimirLinea();
        cout << "1. Armar horario nuevo y jugar la semana\n";
        cout << "2. Repetir el horario anterior y jugar la semana\n";
        cout << "3. Ver estado\n";
        cout << "4. Guardar y volver al menú\n";
        cout << "Seleccione una opción: ";
        cin >> opcion;
        getline(cin, resto);

        switch (opcion) {
            case '1':
                armarHorario(horario);
                // sin break: sigue con el case '2' y juega la semana
            case '2':
                mostrarHorario(horario);
                aplicarHorario(estadisticas, notas, dificultad, horario);
                aplicarEvento(rand() % numEventos, eventos, efectos, siguiente, estadisticas);
                limitar(estadisticas, notas);
                mostrarEstadisticas(nombre, estadisticas, materias, notas);
                semana++;
                pausar();
                break;
            case '3':
                mostrarEstadisticas(nombre, estadisticas, materias, notas);
                pausar();
                break;
            case '4':
                guardarPartida(nombre, estadisticas, notas, horario, semana);
                pausar();
                return;
            default:
                cout << "Opcion inválida. Escriba solo el numero de la opción.\n";
                pausar();
        }
    }

    system("cls");
    imprimirLinea();
    cout << "      FIN DEL SEMESTRE\n";
    imprimirLinea();
    if (perdio(estadisticas)) {
        cout << "No aguantaste el semestre.\n";
    } else {
        cout << "¡Sobreviviste a la UNAL!\n";
    }
    mostrarEstadisticas(nombre, estadisticas, materias, notas);
    mostrarResultado(estadisticas, notas, creditos);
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

    // Datos de los eventos aleatorios
    srand(time(0));  // para que rand() de numeros distintos en cada partida
    string eventos[MAX_EVENTOS];
    int efectos[MAX_EVENTOS][NUM_ESTADISTICAS];
    int siguiente[MAX_EVENTOS];
    int numEventos = cargarEventos(eventos, efectos, siguiente);
    if (numEventos == 0) {
        cout << "No se encontró el archivo eventos.txt\n";
        return 0;
    }

    // Horario: horario[dia][franja] guarda el numero de la actividad
    int horario[DIAS][FRANJAS];
    int semana;  // semana en la que va la partida cargada

    char opcion;
    string resto;
    do {
        mostrarMenu();
        cin >> opcion;
        getline(cin, resto);  // se come el Enter que dejo cin >>

        switch (opcion) {
            case '1':
                nuevaPartida(nombre, estadisticas, materias, notas, horario);
                pausar();
                jugarPartida(nombre, estadisticas, materias, creditos, dificultad, notas, horario,
                             eventos, efectos, siguiente, numEventos, 1);
                break;
            case '2':
                semana = cargarPartida(nombre, estadisticas, notas, horario);
                if (semana == 0) {
                    cout << "\nNo hay ninguna partida guardada.\n";
                    pausar();
                } else {
                    jugarPartida(nombre, estadisticas, materias, creditos, dificultad, notas, horario,
                                 eventos, efectos, siguiente, numEventos, semana);
                }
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
