#include <iostream>
#include <limits>
#include <string>
#include "red.h"

using namespace std;

// Convierte letra (A,B,C...) a entero interno (0,1,2...)
int letraAId(char letra) {
    return toupper(letra) - 'A';
}

// Lee un char del usuario validando que sea una letra

char leerLetra(const string& mensaje) {
    char letra;
    while (true) { // no deja salir del while hasta que sea una letra valida
        cout << mensaje;
        cin >> letra;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (isalpha(letra)) {   //verifica que es una letra
            return toupper(letra); // solo sale si es valido
        }
        cout << "Entrada invalida. Ingrese una letra (A, B, C...): " << endl;
    }
}

int main() {
    Red red(0);

    int opcion;

    do {
        cout << endl;
        cout << "========== MENU RED DE ROUTERS ==========" << endl;
        cout << "1. Cargar red desde archivo" << endl;
        cout << "2. Mostrar topologia" << endl;
        cout << "3. Mostrar tablas de costos" << endl;
        cout << "4. Agregar router" << endl;
        cout << "5. Eliminar router" << endl;
        cout << "6. Agregar enlace" << endl;
        cout << "7. Actualizar costo de enlace" << endl;
        cout << "8. Eliminar enlace" << endl;
        cout << "9. Buscar camino entre dos routers" << endl;
        cout << "0. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // limpiar buffer

        switch (opcion) {
        case 1: {
            string rutaArchivo = "C:/udea/lab-info2/Preactica_41/red.txt";
            red.cargarDesdeArchivo(rutaArchivo);
            break;
        }

        case 2:
            red.imprimirTopologia();
            break;

        case 3:
            red.actualizarTodasLasTablas();
            red.imprimirTablasCostos();
            break;

        case 4:
            red.agregarRouter();
            break;

        case 5: {
            char letra = leerLetra("Ingrese ID del router a eliminar (letra): ");
            red.eliminarRouter(letraAId(letra));
            break;
        }

        case 6: {
            int costo;
            char l1 = leerLetra("Ingrese primer router (letra): ");
            char l2 = leerLetra("Ingrese segundo router (letra): ");
            cout << "Ingrese costo del enlace: ";
            cin >> costo;
            //------descarta tantos caracteres como sean necesarios" hasta encontrar el \n-------

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            red.conectarRouters(letraAId(l1), letraAId(l2), costo);
            break;
        }

        case 7: {
            int costo;
            char l1 = leerLetra("Ingrese primer router (letra): ");
            char l2 = leerLetra("Ingrese segundo router (letra): ");
            cout << "Ingrese nuevo costo: ";
            cin >> costo;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            red.actualizarConexion(letraAId(l1), letraAId(l2), costo);
            break;
        }

        case 8: {
            char l1 = leerLetra("Ingrese primer router (letra): ");
            char l2 = leerLetra("Ingrese segundo router (letra): ");
            red.eliminarConexion(letraAId(l1), letraAId(l2));
            break;
        }

        case 9: {
            char lo = leerLetra("Ingrese router origen (letra): ");
            char ld = leerLetra("Ingrese router destino (letra): ");
            red.imprimirCaminoEntre(letraAId(lo), letraAId(ld));
            break;
        }

        case 0:
            cout << "Saliendo del programa..." << endl;
            break;

        default:
            cout << "Opcion invalida." << endl;
            break;
        }

    } while (opcion != 0);

    return 0;
}
