// Sobreviviendo a la UNAL: simulador de vida universitaria
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>  // para el cls y rand()
#include <ctime>    // para time(), la semilla de rand()
#include <locale.h> //para las ñ's
#include <windows.h> // para SetConsoleTextAttribute (colores)
using namespace std;

// Numeros de color de la consola de Windows
const int AZUL = 9;
const int VERDE = 10;
const int CIAN = 11;
const int ROJO = 12;
const int MAGENTA = 13;
const int AMARILLO = 14;
const int BLANCO = 15;
const int GRIS = 7;  // el color normal de la consola

// Cambia el color del texto que se escriba despues
void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void imprimirLinea() {
    color(CIAN);
    for (int i = 0; i < 50; i++) {
        cout << '=';
    }
    cout << endl;
    color(GRIS);
}

    //para no escribir presione para continuar todas las veces
void pausar() {
    string linea;
    cout << "\nPresione Enter para continuar...";
    getline(cin, linea);   // espera a que el usuario presione Enter
}

// Borra la pantalla y pone un titulo entre lineas
void encabezado(string texto) {
    system("cls");
    imprimirLinea();
    color(AMARILLO);
    cout << "  " << texto << endl;
    imprimirLinea();
}

// Escribe una opcion de menu: el numero en amarillo y el texto en blanco
void escribirOpcion(char numero, string texto) {
    color(AMARILLO);
    cout << "  [" << numero << "] ";
    color(BLANCO);
    cout << texto << endl;
    color(GRIS);
}

// Escribe un mensaje de error en rojo
void escribirError(string texto) {
    color(ROJO);
    cout << texto << endl;
    color(GRIS);
}

void mostrarMenu() {
    encabezado("SOBREVIVIENDO A LA UNAL");
    escribirOpcion('1', "Nueva partida");
    escribirOpcion('2', "Continuar partida");
    escribirOpcion('3', "Instrucciones");
    escribirOpcion('4', "Salir");
    cout << "\nSeleccione una opción: ";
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
const string NOMBRES_FRANJAS[FRANJAS] = {"Mañana", "Mediodía", "Tarde", "Noche"};
const string NOMBRES_ESTADISTICAS[NUM_ESTADISTICAS] = {"Dinero", "Energía", "Estrés",
                                                        "Vida social"};
// Color de cada actividad: Clase, Estudiar, Trabajar, Salir, Dormir
const int COLOR_ACTIVIDAD[5] = {AZUL, CIAN, AMARILLO, MAGENTA, VERDE};

// Reglas del juego
const int SEMANAS = 8;
const int GASTOS_SEMANA = 35;  // comida y transporte, en miles de pesos
// Lo que cambia cada actividad en {dinero, energia, estres, vida social}
const int EFECTO[5][NUM_ESTADISTICAS] = {
    {  0,  -5,  2, 0},  // Clase
    {  0,  -8,  4, 0},  // Estudiar
    { 25,  -8,  3, 0},  // Trabajar
    {-20,  -3, -8, 8},  // Salir
    {  0,  18, -3, 0}   // Dormir
};
// Cuanto sube cada nota por actividad (se divide por la dificultad)
const double SUBE_NOTA[5] = {0.07, 0.14, 0, 0, 0};

// Escribe el texto y lo rellena con espacios hasta el ancho, para armar columnas
void escribirCelda(string texto, int ancho) {
    cout << texto;
    for (int i = texto.size(); i < ancho; i++) {
        cout << ' ';
    }
}

// Barra de 20 casillas: cada # vale 5 puntos. Ej: [##########..........] 50 / 100
// La barra sale verde si vas bien, amarilla si vas regular y roja si vas mal.
// altoEsBueno es true para energia y vida social, y false para estres (mucho estres es malo).
void mostrarBarra(int valor, bool altoEsBueno) {
    int nivel = valor;
    if (!altoEsBueno) {
        nivel = 100 - valor;
    }
    if (nivel >= 60) {
        color(VERDE);
    } else if (nivel >= 30) {
        color(AMARILLO);
    } else {
        color(ROJO);
    }
    cout << "[";
    for (int i = 0; i < 20; i++) {
        if (i < valor / 5) {
            cout << '#';
        } else {
            cout << '.';
        }
    }
    cout << "] " << valor << " / 100\n";
    color(GRIS);
}

// Escribe un cambio con su signo. Ej: "Energía -5" o "Dinero +25.000"
// En verde si el cambio es bueno y en rojo si es malo (en el estres es al reves)
void escribirCambio(int k, int cambio) {
    cout << NOMBRES_ESTADISTICAS[k] << " ";
    bool bueno = (cambio > 0);
    if (k == ESTRES) {
        bueno = (cambio < 0);
    }
    if (cambio == 0) {
        color(GRIS);
    } else if (bueno) {
        color(VERDE);
    } else {
        color(ROJO);
    }
    if (cambio > 0) {
        cout << "+";
    }
    cout << cambio;
    if (k == DINERO && cambio != 0) {
        cout << ".000";
    }
    color(GRIS);
}

// Explica que hace cada actividad, usando la matriz EFECTO
void mostrarLeyenda() {
    cout << "\nActividades:\n";
    for (int a = 0; a < 5; a++) {
        color(AMARILLO);
        cout << "  [" << a + 1 << "] ";
        color(COLOR_ACTIVIDAD[a]);
        escribirCelda(ACTIVIDADES[a], 10);
        color(GRIS);
        if (SUBE_NOTA[a] >= 0.1) {
            cout << "Notas ++   ";
        } else if (SUBE_NOTA[a] > 0) {
            cout << "Notas +    ";
        }
        for (int k = 0; k < NUM_ESTADISTICAS; k++) {
            if (EFECTO[a][k] != 0) {
                escribirCambio(k, EFECTO[a][k]);
                cout << "   ";
            }
        }
        cout << endl;
    }
}

// Muestra el horario como tabla. Los dias desde diasLlenos en adelante salen con "..."
// Encabezados en blanco, lineas en cian y cada actividad con su color
void mostrarHorario(int horario[][FRANJAS], int diasLlenos) {
    color(BLANCO);
    escribirCelda("", 11);
    for (int f = 0; f < FRANJAS; f++) {
        color(CIAN);
        cout << "| ";
        color(BLANCO);
        escribirCelda(NOMBRES_FRANJAS[f], 10);
    }
    cout << endl;
    color(CIAN);
    for (int i = 0; i < 11 + FRANJAS * 12; i++) {
        cout << '-';
    }
    cout << endl;
    for (int d = 0; d < DIAS; d++) {
        color(BLANCO);
        escribirCelda(NOMBRES_DIAS[d], 11);
        for (int f = 0; f < FRANJAS; f++) {
            color(CIAN);
            cout << "| ";
            if (d < diasLlenos) {
                color(COLOR_ACTIVIDAD[horario[d][f] - 1]);
                escribirCelda(ACTIVIDADES[horario[d][f] - 1], 10);
            } else {
                color(GRIS);
                escribirCelda("...", 10);
            }
        }
        cout << endl;
    }
    color(GRIS);
}

// Pide las 4 actividades de cada dia y las guarda en la matriz
// Va dia por dia mostrando la tabla, y al final pregunta si quedo bien
void armarHorario(int horario[][FRANJAS]) {
    string linea;
    bool valido;
    do {
        for (int d = 0; d < DIAS; d++) {
            encabezado("ARMA TU HORARIO");
            mostrarHorario(horario, d);
            mostrarLeyenda();
            cout << "\nEscribe 4 números (mañana, mediodía, tarde, noche). Ej: 1125\n";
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
                    escribirError("Escribe exactamente 4 números del 1 al 5.");
                }
            } while (!valido);

            for (int f = 0; f < FRANJAS; f++) {
                horario[d][f] = linea[f] - '0';  // convierte el caracter a numero
            }
        }
        encabezado("ARMA TU HORARIO");
        mostrarHorario(horario, DIAS);
        cout << "\n¿Así está bien? (s = sí, n = volver a armarlo): ";
        getline(cin, linea);
    } while (linea == "n" || linea == "N");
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

// Lee el archivo de eventos. Cada linea es: nombre,dinero,energia,estres,social,siguiente
// "siguiente" es la linea (contando desde 0) del evento que se dispara despues, o -1 si ninguno.
// Retorna cuantos eventos leyo.
const int MAX_EVENTOS = 20;
int cargarEventos(string eventos[], int efectos[][NUM_ESTADISTICAS], int siguiente[]) {
    ifstream archivo("eventos_facil.txt");  // archivo con los eventos aleatorios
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
// Muestra que cambio cada evento y hace una pausa antes del siguiente
void aplicarEvento(int e, string eventos[], int efectos[][NUM_ESTADISTICAS], int siguiente[],
                   int estadisticas[]) {
    color(MAGENTA);  // los eventos salen en magenta
    cout << "\n>> " << eventos[e] << endl;
    color(GRIS);
    for (int k = 0; k < NUM_ESTADISTICAS; k++) {
        estadisticas[k] += efectos[e][k];
        if (efectos[e][k] != 0) {
            cout << "   ";
            escribirCambio(k, efectos[e][k]);
            cout << endl;
        }
    }
    if (siguiente[e] != -1) {
        pausar();
        cout << "\nY por eso...\n";
        aplicarEvento(siguiente[e], eventos, efectos, siguiente, estadisticas);
    }
}

// Estadisticas con barras y notas en columnas
// Con colores: dinero en verde o rojo, barras de colores y notas aprobando/perdiendo
void mostrarEstadisticas(char nombre[], int estadisticas[], string materias[], double notas[]) {
    cout << "\nEstudiante: ";
    color(BLANCO);
    cout << nombre << endl;
    color(GRIS);
    cout << "Dinero:       ";
    if (estadisticas[DINERO] <= 80) {
        color(ROJO);
    } else {
        color(VERDE);
    }
    cout << "$" << estadisticas[DINERO] << ".000\n";
    color(GRIS);
    cout << "Energía:      ";
    mostrarBarra(estadisticas[ENERGIA], true);
    cout << "Estrés:       ";
    mostrarBarra(estadisticas[ESTRES], false);
    cout << "Vida social:  ";
    mostrarBarra(estadisticas[SOCIAL], true);
    cout << "\nNotas:\n";
    for (int i = 0; i < NUM_MATERIAS; i++) {
        cout << "  ";
        escribirCelda(materias[i], 40);
        if (notas[i] >= 3.0) {
            color(VERDE);
            cout << "Aprobando   ";
        } else {
            color(ROJO);
            cout << "Perdiendo   ";
        }
        cout << notas[i] << endl;
        color(GRIS);
    }
}

// Consejos cuando una estadistica esta en peligro
// Los consejos salen en rojo
void mostrarAlertas(int estadisticas[]) {
    color(ROJO);
    if (estadisticas[ENERGIA] <= 30) {
        cout << "\n¡Cuidado! Estás agotado: pon más Dormir en tu horario.";
    }
    if (estadisticas[ESTRES] >= 70) {
        cout << "\n¡Cuidado! Mucho estrés: sal con amigos o duerme más.";
    }
    if (estadisticas[SOCIAL] <= 30) {
        cout << "\n¡Cuidado! Te estás aislando: sal con tus amigos.";
    }
    if (estadisticas[DINERO] <= 80) {
        cout << "\n¡Cuidado! Te queda poca plata: trabaja un poco.";
    }
    cout << endl;
    color(GRIS);
}

// Pide el nombre y pone los valores iniciales en los arreglos
void nuevaPartida(char nombre[], int estadisticas[], string materias[], double notas[],
                  int horario[][FRANJAS]) {
    string texto;
    encabezado("NUEVA PARTIDA");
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

    cout << "\n¡Bienvenido a la UNAL, " << nombre << "! Así empiezas el semestre:\n";
    mostrarEstadisticas(nombre, estadisticas, materias, notas);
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
    color(VERDE);
    cout << "\nPartida guardada.\n";
    color(GRIS);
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
// Con encabezado y cada actividad en su color
void mostrarInstrucciones() {
    encabezado("INSTRUCCIONES");
    cout << "Eres un estudiante de primer semestre de la UNAL.\n";
    color(BLANCO);
    cout << "Tu meta es llegar a la semana 8 sin quebrar, sin colapsar\n";
    cout << "de estrés y aprobando tus materias.\n\n";
    color(GRIS);
    cout << "Cada semana armas tu horario y cada día eliges que hacer:\n";
    string explicacion[5] = {"sube las notas un poco.", "sube las notas, gasta energía.",
                             "da dinero, quita tiempo y energía.", "baja el estrés, cuesta dinero.",
                             "recupera energía."};
    for (int a = 0; a < 5; a++) {
        cout << "  - ";
        color(COLOR_ACTIVIDAD[a]);
        escribirCelda(ACTIVIDADES[a], 10);
        color(GRIS);
        cout << explicacion[a] << endl;
    }
    color(MAGENTA);
    cout << "\nCuidado con los eventos aleatorios: parciales, paros,\n";
    cout << "gripas, becas y el temido fin de mes sin plata.\n\n";
    color(GRIS);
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
// El titulo sale en verde, amarillo o rojo segun que tan bien te fue
void mostrarResultado(int estadisticas[], double notas[], int creditos[]) {
    double papa = calcularPAPA(notas, creditos);
    cout << "\nP.A.P.A: ";
    color(BLANCO);
    cout << papa << endl;
    color(GRIS);
    cout << "Título: ";
    if (perdio(estadisticas)) {
        color(ROJO);
        cout << "Canceló el semestre\n";
    } else if (papa >= 4.0) {
        color(VERDE);
        cout << "Tremenda pepa\n";
    } else if (papa >= 3.0) {
        color(AMARILLO);
        cout << "Raspando\n";
    } else {
        color(ROJO);
        cout << "Bajo rendimiento académico\n";
    }
    color(GRIS);
}

// Juega la semana paso a paso: horario, actividades, evento y resumen
void jugarSemana(char nombre[], int estadisticas[], string materias[], int dificultad[],
                 double notas[], int horario[][FRANJAS], string eventos[],
                 int efectos[][NUM_ESTADISTICAS], int siguiente[], int numEventos, int semana) {
    string titulo = "SEMANA " + to_string(semana) + " - ";

    // Paso 1: el horario de la semana
    encabezado(titulo + "TU HORARIO");
    mostrarHorario(horario, DIAS);
    pausar();

    // Paso 2: que hiciste y como te cambio
    encabezado(titulo + "TUS ACTIVIDADES");
    int conteo[5] = {0, 0, 0, 0, 0};
    for (int d = 0; d < DIAS; d++) {
        for (int f = 0; f < FRANJAS; f++) {
            conteo[horario[d][f] - 1]++;
        }
    }
    cout << "Esta semana hiciste:\n";
    for (int a = 0; a < 5; a++) {
        cout << "  " << conteo[a] << " x ";
        color(COLOR_ACTIVIDAD[a]);
        cout << ACTIVIDADES[a] << endl;
        color(GRIS);
    }
    int antes[NUM_ESTADISTICAS];
    for (int k = 0; k < NUM_ESTADISTICAS; k++) {
        antes[k] = estadisticas[k];
    }
    aplicarHorario(estadisticas, notas, dificultad, horario);
    limitar(estadisticas, notas);
    cout << "\nEn total:\n";
    for (int k = 0; k < NUM_ESTADISTICAS; k++) {
        cout << "  ";
        escribirCambio(k, estadisticas[k] - antes[k]);
        cout << endl;
    }
    pausar();

    // Paso 3: el evento aleatorio
    encabezado(titulo + "EVENTO DE LA SEMANA");
    aplicarEvento(rand() % numEventos, eventos, efectos, siguiente, estadisticas);
    limitar(estadisticas, notas);
    pausar();

    // Paso 4: como quedaste
    encabezado(titulo + "ASÍ TERMINAS LA SEMANA");
    mostrarEstadisticas(nombre, estadisticas, materias, notas);
    pausar();
}

// Menu de cada semana. Se repite hasta la semana 8 o hasta perder
// Muestra el estado y los avisos antes de elegir
void jugarPartida(char nombre[], int estadisticas[], string materias[], int creditos[],
                  int dificultad[], double notas[], int horario[][FRANJAS], string eventos[],
                  int efectos[][NUM_ESTADISTICAS], int siguiente[], int numEventos, int semana) {
    char opcion;
    string resto;
    while (semana <= SEMANAS && !perdio(estadisticas)) {
        encabezado("SEMANA " + to_string(semana) + " DE " + to_string(SEMANAS));
        mostrarEstadisticas(nombre, estadisticas, materias, notas);
        mostrarAlertas(estadisticas);
        cout << "\n¿Qué quieres hacer?\n";
        escribirOpcion('1', "Armar un horario nuevo");
        escribirOpcion('2', "Repetir el horario de la semana pasada");
        escribirOpcion('3', "Guardar y volver al menú");
        cout << "\nSeleccione una opción: ";
        cin >> opcion;
        getline(cin, resto);

        switch (opcion) {
            case '1':
                armarHorario(horario);
                // sin break: sigue con el case '2' y juega la semana
            case '2':
                jugarSemana(nombre, estadisticas, materias, dificultad, notas, horario,
                            eventos, efectos, siguiente, numEventos, semana);
                semana++;
                break;
            case '3':
                guardarPartida(nombre, estadisticas, notas, horario, semana);
                pausar();
                return;
            default:
                escribirError("Opcion inválida. Escriba solo el numero de la opción.");
                pausar();
        }
    }

    encabezado("FIN DEL SEMESTRE");
    color(ROJO);  // perder sale en rojo y ganar en verde
    if (estadisticas[DINERO] <= 0) {
        cout << "Te quedaste sin plata y tuviste que dejar la U.\n";
    } else if (estadisticas[ENERGIA] <= 0) {
        cout << "Te quedaste sin energía y colapsaste.\n";
    } else if (estadisticas[ESTRES] >= 100) {
        cout << "El estrés pudo contigo.\n";
    } else if (estadisticas[SOCIAL] <= 0) {
        cout << "Te quedaste solo y abandonaste el semestre.\n";
    } else {
        color(VERDE);
        cout << "¡Sobreviviste a la UNAL!\n";
    }
    color(GRIS);
    mostrarEstadisticas(nombre, estadisticas, materias, notas);
    pausar();

    encabezado("TU RESULTADO");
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
        cout << "No se encontró el archivo eventos_facil.txt\n";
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
                    escribirError("\nNo hay ninguna partida guardada.");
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
                color(AMARILLO);
                cout << "\nGracias por jugar Sobreviviendo a la UNAL. Hasta pronto!\n";
                color(GRIS);
                break;
            default:
                escribirError("Opcion inválida. Escriba solo el numero de la opción.");
                pausar();
        }
    } while (opcion != '4');

    return 0;
}
