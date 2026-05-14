#ifndef RED_H
#define RED_H

#include <vector>
#include <string>
#include "router.h"

using namespace std;

class Red {
private:
    vector<Router*> routers;
    vector<Router*> camino;

public:
    Red(int cantidadRouters);
    ~Red();

    Router* obtenerRouter(int id);

    void agregarRouter();
    void agregarRouterConId(int id);
    void eliminarRouter(int id);
    int cantidadRouters();
    bool existeRouter(int id);

    void conectarRouters(int id1, int id2, int costo);
    void actualizarConexion(int id1, int id2, int nuevoCosto);
    void eliminarConexion(int id1, int id2);

    void reiniciarRed();

    void calcularCaminosDesde(int idFuente);
    void imprimirCaminoHasta(int idDestino);
    void imprimirDistancias();

    void guardarTablaCostos(int idFuente);
    void actualizarTodasLasTablas();

    void imprimirTopologia();
    void imprimirTablasCostos();

    void limpiarRed();
    void cargarDesdeArchivo(string nombreArchivo);

    int obtenerNuevoId();

    vector<Router*> obtenerCamino(int idOrigen, int idDestino);
    void imprimirCaminoEntre(int idOrigen, int idDestino);

};

#endif
