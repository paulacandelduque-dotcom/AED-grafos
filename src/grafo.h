#ifndef GRAFO_H
#define GRAFO_H

#include <string>
#include <vector>

using namespace std;

struct RutaConDistancia {
    vector<int> aeropuertos;
    double distanciaKm;
};

struct Aeropuerto {
    string iata;
    double latitud;
    double longitud;
};

class Grafo {
private:
    int numeroAeropuertos;
    vector<vector<int>> adyacencias;
    vector<Aeropuerto> aeropuertos;

public:
    Grafo() { numeroAeropuertos = 0; }
    bool cargar(const string& ficheroIatas, const string& ficheroGrafo, const string& ficheroCoordenadas);
    int buscarIndice(const string& codigo);
    vector<int> buscarRutaMinima(int origen, int destino);
    double distanciaEntre(int origen, int destino);
    RutaConDistancia buscarRutaMenorDistancia(int origen, int destino);
    string obtenerIata(int indice) { return aeropuertos[indice].iata; }
};

#endif