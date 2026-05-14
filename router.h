#ifndef ROUTER_H
#define ROUTER_H

#include <vector>  // me permite usar el contenedor Vector
#include <utility>

using namespace std;

class Router {
public:
    int idRouter;
    Router* previo; // puntero al router anterior

    vector<pair<Router*, int>> vecinos; //tuplas <<ptr* router, int>>
    vector<pair<Router*, int>> tablaCostos;

    int distancia;
    bool visitado;
    // cosntructor
    Router(int id);

    //metodos

    void nuevoVecino(Router* vecino, int costo);
    void eliminarVecino(Router* vecino);
    void actualizarCosto(Router* destino, int costo);
    void imprimirTablaCostos();
    void imprimirVecinos();

    void confDistancia(int distancia);
    void reinicio();


};

void dijkstra(Router* fuente);
void imprimirCamino(Router* destino);

#endif // ROUTER_H
