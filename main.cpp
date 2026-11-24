// Sobreviviendo a la UNAL - Menu interactivo
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

void mostrarMenu() {
    cout << "\n==================================\n";
    cout << "      SOBREVIVIENDO A LA UNAL\n";
    cout << "==================================\n";
    cout << "1. Nueva partida\n";
    cout << "2. Continuar partida\n";
    cout << "3. Instrucciones\n";
    cout << "4. Salir\n";
    cout << "Seleccione una opcion: ";
}

   //todavia no se crea el juego por completo
void nuevaPartida() {
    cout << "\n[Nueva partida] En construccion...\n";
}

//Para poner iguales y separar las lineas del menu
void imprimirLinea() {
    for (int i = 0; i < 50; i++) {
        cout << '=';
    }
    cout << endl;
}

    //para no escribir presione para continuar todas las veces
void pausar() {
    string linea;
    cout << "\nPresione Enter para continuar...";
    getline(cin, linea);   // se come el Enter que dejo cin >>
    getline(cin, linea);   // este si espera al usuario
}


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
    cout << endl;
    imprimirLinea();
    cout << "              INSTRUCCIONES\n";
    imprimirLinea();
    cout << "Eres un estudiante de primer semestre de la UNAL.\n";
    cout << "Tu meta es llegar a la semana 8 sin quebrar, sin colapsar\n";
    cout << "de estres y aprobando tus materias.\n\n";
    cout << "Cada semana armas tu horario y cada dia eliges que hacer:\n";
    cout << "  - Estudiar:   sube las notas, gasta energia.\n";
    cout << "  - Ir a clase: sube las notas un poco.\n";
    cout << "  - Trabajar:   da dinero, quita tiempo y energia.\n";
    cout << "  - Salir:      baja el estres, cuesta dinero.\n";
    cout << "  - Dormir:     recupera energia.\n\n";
    cout << "Cuidado con los eventos aleatorios: parciales, paros,\n";
    cout << "gripas, becas y el temido fin de mes sin plata.\n\n";
    cout << "La partida termina al final del semestre, o antes si\n";
    cout << "tu dinero, energia o vida social llegan a cero, o si\n";
    cout << "el estres llega a 100.\n";
    cout << "Al final veras tu P.A.P.A y tu titulo de desempeno.\n";
    imprimirLinea();
    pausar();
}



int main() {
    char opcion;
    do {
        mostrarMenu();
        cin >> opcion;

        switch (opcion) {
            case '1':
                nuevaPartida();
                break;
            case '2':
                continuarPartida();
                break;
            case '3':
                mostrarInstrucciones();
                break;
            case '4':
                cout << "\nGracias por jugar Sobreviviendo a la UNAL. Hasta pronto!\n";
                break;
            default:
                cout << "Opcion invalida. Escriba solo el numero de la opcion.\n";
        }
    } while (opcion != '4');

    return 0;
}
