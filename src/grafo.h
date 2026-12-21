#ifndef GRAFO_H
#define GRAFO_H

#include <string>
#include <vector>

using namespace std;

class Grafo {
private:
    int numeroAeropuertos;
    vector<vector<int>> adyacencias;
    vector<string> iatas;

public:
    Grafo() { numeroAeropuertos = 0; }
    bool cargar(const string& ficheroIatas, const string& ficheroGrafo);
    int buscarIndice(const string& codigo);
    vector<int> buscarRutaMinima(int origen, int destino);
    string obtenerIata(int indice) { return iatas[indice]; }
};

#endif