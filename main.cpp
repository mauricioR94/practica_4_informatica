#include <iostream>
#include <limits>
#include <string>
#include "red.h"

using namespace std;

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
            int id;

            cout << "Ingrese ID del router a eliminar: ";
            cin >> id;

            red.eliminarRouter(id);
            break;
        }

        case 6: {
            int id1, id2, costo;

            cout << "Ingrese primer router: ";
            cin >> id1;

            cout << "Ingrese segundo router: ";
            cin >> id2;

            cout << "Ingrese costo del enlace: ";
            cin >> costo;

            red.conectarRouters(id1, id2, costo);
            break;
        }

        case 7: {
            int id1, id2, costo;

            cout << "Ingrese primer router: ";
            cin >> id1;

            cout << "Ingrese segundo router: ";
            cin >> id2;

            cout << "Ingrese nuevo costo: ";
            cin >> costo;

            red.actualizarConexion(id1, id2, costo);
            break;
        }

        case 8: {
            int id1, id2;

            cout << "Ingrese primer router: ";
            cin >> id1;

            cout << "Ingrese segundo router: ";
            cin >> id2;

            red.eliminarConexion(id1, id2);
            break;
        }

        case 9: {
            int origen, destino;

            cout << "Ingrese router origen: ";
            cin >> origen;

            cout << "Ingrese router destino: ";
            cin >> destino;

            red.imprimirCaminoEntre(origen, destino);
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
