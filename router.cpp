#include <iostream>
#include <queue>
#include <climits>
#include <algorithm>
#include "router.h"

using namespace std;

//cosntructor
Router::Router(int id)
    : idRouter(id), previo(nullptr), distancia(INT_MAX), visitado(false) {}

void Router::nuevoVecino(Router* vecino, int costo) {
    //busca si el vecino ya existe y si existe solo actualiza el costo
    for (auto& entrada : vecinos) {
        if (entrada.first == vecino) {
            entrada.second = costo;
            actualizarCosto(vecino, costo);
            return;
        }
    }
    // si no exixte lo agrega al final
    vecinos.emplace_back(vecino, costo);
    actualizarCosto(vecino, costo);
}

// busco un vecino y si lo encuentro lo borro
void Router::eliminarVecino(Router* vecino) {
    for (auto it = vecinos.begin(); it != vecinos.end(); ++it) {
        if (it->first == vecino) {
            vecinos.erase(it);
            break;
        }
    }
    //tambien se borra al vecino de la tabla de costos
    for (auto it = tablaCostos.begin(); it != tablaCostos.end(); ++it) {
        if (it->first == vecino) {
            tablaCostos.erase(it);
            break;
        }
    }
}

void Router::imprimirVecinos() {
    cout << "Router " << char('A' + idRouter) << " conectado con: ";

    if (vecinos.empty()) {
        cout << "ningun vecino";
    }

    for (auto& vecino : vecinos) {
        cout << char('A' + vecino.first->idRouter)
        << "(" << vecino.second << ") ";
    }

    cout << endl;
}

void Router::actualizarCosto(Router* destino, int costo) {
    for (auto& entrada : tablaCostos) {
        if (entrada.first == destino) {//Si el destino ya existe en la tabla, cambia el costo.
            entrada.second = costo;
            return;
        }
    }

    tablaCostos.emplace_back(destino, costo);// si el destino no existe en la tabla lo agrega el final
}
/*
void Router::imprimirTablaCostos() {
    cout << "Tabla de costos del Router " << char('A' + idRouter) << ":" << endl;

    for (auto& entrada : tablaCostos) {
        cout << "Destino " << char('A' + entrada.first->idRouter) //char('A' + idRouter) convierte el int id por una letra
        << " | Costo " << entrada.second << endl;
    }
}
*/
void Router::confDistancia(int dist) {
    distancia = dist;
}
//Este método deja el router listo para un nuevo cálculo de caminos
void Router::reinicio() {
    distancia = INT_MAX;
    visitado = false;
    previo = nullptr;
}



void dijkstra(Router* fuente) {
    fuente->confDistancia(0); // configura la distancia en cero

    priority_queue<pair<int, Router*>> pq; // tupla con info(costo,router)
    pq.push({0, fuente});
    // este contenedor priority_queue  organiza lo elementos con una prioridad teniendo en cuenta
    // el primer elemento (COSTO,router)

    while (!pq.empty()) {
        Router* actual = pq.top().second;
        pq.pop(); // POP elimina el elemnto top de la lista

        if (actual->visitado) continue;

        actual->visitado = true;

        for (auto& vec : actual->vecinos) {
            Router* sigRouter = vec.first;
            int costoBorde = vec.second;

            int nuevaDistancia = actual->distancia + costoBorde;

            if (nuevaDistancia < sigRouter->distancia) {
                sigRouter->confDistancia(nuevaDistancia);
                sigRouter->previo = actual;
                pq.push({-nuevaDistancia, sigRouter});
            }
        }
    }
}
void imprimirCamino(Router* destino) {
    vector<Router*> camino;

    for (Router* r = destino; r != nullptr; r = r->previo) {
        camino.push_back(r);
    }

    reverse(camino.begin(), camino.end());

    cout << "Camino mas corto: ";

    for (size_t i = 0; i < camino.size(); ++i) {
        cout << char('A' + camino[i]->idRouter);

        if (i != camino.size() - 1) {
            cout << " -> ";
        }
    }

    cout << endl;
}
