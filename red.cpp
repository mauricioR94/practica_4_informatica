#include <iostream>
#include <climits>
#include "red.h"
#include <fstream>
#include <algorithm>


using namespace std;
//cosntructor

Red::Red(int cantidadRouters) {
    for (int i = 0; i < cantidadRouters; i++) {
        routers.push_back(new Router(i)); //new Router crea dinamicamente un objeto Router
    }   //routers es un vector que guarda punteros a routers.
}       //push_back agrega al final del vector routers el puntero al nuevo router creado

Red::~Red() {
    for (Router* r : routers) {
        delete r;
    }
}
Router* Red::obtenerRouter(int id) {
    for (Router* router : routers) {
        if (router->idRouter == id) {
            return router;
        }
    }

    return nullptr;
}

bool Red::existeRouter(int id) {
    return obtenerRouter(id) != nullptr;
}

int Red::cantidadRouters() {
    return routers.size();
}

//buscamos el primer id disponible para crear un router
int Red::obtenerNuevoId() {
    int id = 0;
    bool existe = true;

    while (existe) {
        existe = false;

        for (Router* r : routers) {
            if (r->idRouter == id) {
                existe = true;
                id++;
                break;
            }
        }
    }

    return id;
}

void Red::conectarRouters(int id1, int id2, int costo) {
    Router* r1 = obtenerRouter(id1);
    Router* r2 = obtenerRouter(id2);

    if (r1 == nullptr || r2 == nullptr) {
        cout << "Error: router no encontrado." << endl;
        return;
    }

    r1->nuevoVecino(r2, costo);
    r2->nuevoVecino(r1, costo);

    actualizarTodasLasTablas();

    //------ USAMOS PARA CAMBIAR LOS ID POR LETRAS A,B,C,D,E-----

    cout << "Conexion creada entre "
         << char('A' + id1) << " y " << char('A' + id2)
         << " con costo " << costo << endl;
}
//buscamos si el objeto router existe y si existe actualizamos el valor
//si no exixte lo agregamos al final del vector vecinos
void Red::actualizarConexion(int id1, int id2, int nuevoCosto) {
    Router* r1 = obtenerRouter(id1);
    Router* r2 = obtenerRouter(id2);

    if (r1 == nullptr || r2 == nullptr) {
        cout << "Error: router no encontrado." << endl;
        return;
    }

    r1->nuevoVecino(r2, nuevoCosto);
    r2->nuevoVecino(r1, nuevoCosto);

    actualizarTodasLasTablas();

    cout << "Conexion actualizada entre "
         << char('A' + id1) << " y " << char('A' + id2)
         << " con costo " << nuevoCosto << endl;
}

void Red::calcularCaminosDesde(int idFuente) {
    Router* fuente = obtenerRouter(idFuente);

    if (fuente == nullptr) {
        cout << "Error: router fuente no encontrado." << endl;
        return;
    }

    reiniciarRed();
    dijkstra(fuente);
}

void Red::imprimirCaminoHasta(int idDestino) {
    Router* destino = obtenerRouter(idDestino);

    if (destino == nullptr) {
        cout << "Error: router destino no encontrado." << endl;
        return;
    }

    if (destino->distancia == INT_MAX) {
        cout << "No existe camino hacia el router "
             << char('A' + destino->idRouter) << endl;
        return;
    }

    imprimirCamino(destino);
    cout << "Costo total: " << destino->distancia << endl;
}

void Red::imprimirDistancias() {
    cout << "Distancias desde la fuente:" << endl;

    for (Router* r : routers) {
        cout << "Router " << char('A' + r->idRouter) << ": ";

        if (r->distancia == INT_MAX) {
            cout << "infinito";
        } else {
            cout << r->distancia;
        }

        cout << endl;
    }
}

void Red::imprimirTopologia() {
    cout << "Topologia de la red:" << endl;

    for (Router* r : routers) {
        cout << "Router " << char('A' + r->idRouter) << " conectado con: ";

        if (r->vecinos.empty()) {
            cout << "ningun vecino";
        }

        for (auto& vecino : r->vecinos) {
            cout << char('A' + vecino.first->idRouter)
            << "(" << vecino.second << ") ";
        }

        cout << endl;
    }
}

void Red::imprimirTablasCostos() {
    cout << "Tablas de costos de la red:" << endl;

    for (Router* router : routers) {
        cout << "Router " << char('A' + router->idRouter) << ":" << endl;

        for (auto& entrada : router->tablaCostos) {
            cout << "  Destino "
                 << char('A' + entrada.first->idRouter)
                 << " -> costo ";

            if (entrada.second == INT_MAX) {
                cout << "infinito";
            } else {
                cout << entrada.second;
            }

            cout << endl;
        }

        cout << endl;
    }
}

void Red::eliminarConexion(int id1, int id2) {


    Router* r1 = obtenerRouter(id1);
    Router* r2 = obtenerRouter(id2);

    if (r1 == nullptr || r2 == nullptr) {
        cout << "Error: router no encontrado." << endl;
        return;
    }
    // eliminacion bidireccional

    r1->eliminarVecino(r2);
    r2->eliminarVecino(r1);

    actualizarTodasLasTablas();

    cout << "Conexion eliminada entre "
         << char('A' + id1) << " y " << char('A' + id2) << endl;
}


// toma las distancias mínimas que quedaron almacenadas temporalmente
//en cada router después de ejecutar Dijkstra

void Red::guardarTablaCostos(int idFuente) {
    Router* fuente = obtenerRouter(idFuente);// devuelve un ptr al router que tiene ese id

    if (fuente == nullptr) {
        cout << "Error: router fuente no encontrado." << endl;
        return;
    }

    fuente->tablaCostos.clear(); //limpiamos la tabala de costos del router origen +

    for (Router* destino : routers) {
        fuente->tablaCostos.push_back({destino, destino->distancia});
    }
}


void Red::actualizarTodasLasTablas() {
    for (Router* origen : routers) {
        calcularCaminosDesde(origen->idRouter);
        guardarTablaCostos(origen->idRouter);
    }
}


void Red::agregarRouter() {
    //int nuevoId = routers.size();
    int nuevoId = obtenerNuevoId();
    Router* nuevo = new Router(nuevoId);
    routers.push_back(nuevo);

    cout << "Router agregado: " << char('A' + nuevoId) << endl;

    actualizarTodasLasTablas();
}

void Red::eliminarRouter(int id) {
    Router* routerEliminar = obtenerRouter(id);

    if (routerEliminar == nullptr) {
        cout << "Error: router no encontrado." << endl;
        return;
    }
    //Luego elimina ese router de las listas de vecinos de todos los demás
    for (Router* r : routers) {
        if (r != routerEliminar) {
            r->eliminarVecino(routerEliminar);
        }
    }
    //eliminamos de vector routers
    for (auto it = routers.begin(); it != routers.end(); ++it) {
        if (*it == routerEliminar) {
            routers.erase(it);
            break;
        }
    }

    delete routerEliminar;

    cout << "Router " << char('A' + id) << " eliminado correctamente." << endl;
    // actualizamos las tablas
    actualizarTodasLasTablas();
}


void Red::agregarRouterConId(int id) {
    if (existeRouter(id)) {
        return;
    }

    Router* nuevo = new Router(id);
    routers.push_back(nuevo);
}
void Red::limpiarRed() {
    for (Router* r : routers) {
        delete r;
    }

    routers.clear();
}


void Red::cargarDesdeArchivo(string nombreArchivo) {
    ifstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        cout << "Error: no se pudo abrir el archivo." << endl;
        return;
    }

    limpiarRed();

    string palabra;

    archivo >> palabra;

    if (palabra != "ROUTERS") {
        cout << "Error: el archivo debe iniciar con la palabra ROUTERS." << endl;
        archivo.close();
        return;
    }

    while (archivo >> palabra && palabra != "LINKS") {
        int id = toupper(palabra[0]) - 'A';
        agregarRouterConId(id);
    }

    char l1, l2;
    int costo;

    while (archivo >> l1 >> l2 >> costo) {
        int id1 = toupper(l1) - 'A';
        int id2 = toupper(l2) - 'A';

        if (!existeRouter(id1)) {
            agregarRouterConId(id1);
        }

        if (!existeRouter(id2)) {
            agregarRouterConId(id2);
        }

        conectarRouters(id1, id2, costo);
    }

    archivo.close();

    actualizarTodasLasTablas();

    cout << "Red cargada correctamente desde el archivo." << endl;
}

vector<Router*> Red::obtenerCamino(int idOrigen, int idDestino) {
    vector<Router*> camino; // creamos un vector vacio

    Router* origen = obtenerRouter(idOrigen);
    Router* destino = obtenerRouter(idDestino);

    if (origen == nullptr || destino == nullptr) {
        cout << "Error: router origen o destino no encontrado." << endl;
        return camino;
    }
    //Aquí se ejecuta Dijkstra desde el router origen

    calcularCaminosDesde(idOrigen);

    if (destino->distancia == INT_MAX) {
        return camino;
    }

    Router* actual = destino;
    // vamos actualizando de atras hacia a delante

    while (actual != nullptr) {
        camino.push_back(actual);
        actual = actual->previo;
    }
    // como el vector quedo alrevez lo voltiamos para imprimirlo en orden
    reverse(camino.begin(), camino.end());

    return camino;
}

void Red::imprimirCaminoEntre(int idOrigen, int idDestino) {
    Router* destino = obtenerRouter(idDestino);

    if (destino == nullptr) {
        cout << "Error: router destino no encontrado." << endl;
        return;
    }

    vector<Router*> camino = obtenerCamino(idOrigen, idDestino);

    if (camino.empty()) {
        cout << "No existe camino entre "
             << char('A' + idOrigen) << " y " << char('A' + idDestino) << "." << endl;
        return;
    }

    cout << "Camino encontrado: ";

    for (int i = 0; i < camino.size(); i++) {
        cout << char('A' + camino[i]->idRouter);

        if (i < camino.size() - 1) {
            cout << " -> ";
        }
    }

    cout << endl;
    cout << "Costo total: " << destino->distancia << endl;
}
void Red::reiniciarRed() {
    for (Router* r : routers) {
        r->reinicio();
    }
}

