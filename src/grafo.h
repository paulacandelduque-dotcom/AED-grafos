#ifndef GRAFO_H
#define GRAFO_H

#include <string>
#include <vector>

using namespace std;

struct Aeropuerto {
    string iata;
    double latitud;
    double longitud;
};

struct RutaConDistancia {
    vector<int> aeropuertos;
    double distanciaKm;
};

class Grafo {
private:
    int numeroAeropuertos;
    vector<Aeropuerto> aeropuertos;
    vector<vector<int>> adyacencias;

public:
    Grafo() { numeroAeropuertos = 0; }
    bool cargar(const string& ficheroIatas, const string& ficheroGrafo, const string& ficheroCoordenadas);
    int buscarIndice(string& codigo);
    string obtenerIata(int indice) { return aeropuertos[indice].iata; }
    vector<int> buscarRutaMinima(int origen, int destino);
    double distanciaEntre(int origen, int destino);
    RutaConDistancia buscarRutaMenorDistancia(int origen, int destino);
};

#endif