#include "grafo.h"

#include <algorithm> // ???
#include <cmath>
#include <fstream> // ???
#include <queue>
#include <sstream> // ???

using namespace std;

double Grafo::distanciaEntre(int origen, int destino) {
    const double radianesPorGrado = M_PI / 180.0;
    const double radioTierraKm = 6371.0;

    const double lat1 = aeropuertos[origen].latitud * radianesPorGrado;
    const double lon1 = aeropuertos[origen].longitud * radianesPorGrado;
    const double lat2 = aeropuertos[destino].latitud * radianesPorGrado;
    const double lon2 = aeropuertos[destino].longitud * radianesPorGrado;

    double cosenoAngulo = sin(lat1) * sin(lat2) + cos(lat1) * cos(lat2) * cos(lon2 - lon1);
    cosenoAngulo = max(-1.0, min(1.0, cosenoAngulo));
    return radioTierraKm* acos(cosenoAngulo);
}

bool Grafo::cargar(const string& ficheroIatas, const string& ficheroGrafo, const string& ficheroCoordenadas) {
    ifstream entradaIatas(ficheroIatas);
    if (!entradaIatas.is_open()) {
        return false;
    }

    aeropuertos.clear();
    
    string codigo;
    while (entradaIatas >> codigo) {
        aeropuertos.push_back({codigo, 0.0, 0.0});
    }
    entradaIatas.close();

    ifstream entradaGrafo(ficheroGrafo);
    if (!entradaGrafo.is_open()) {
        return false;
    }

    int numeroAristas;
    entradaGrafo >> numeroAeropuertos >> numeroAristas;

    adyacencias.clear();
    adyacencias.resize(numeroAeropuertos);

    for (int i = 0; i < numeroAristas; i++) {
        int origen;
        int destino;
        entradaGrafo >> origen >> destino;

        if (origen >= 0 && origen < numeroAeropuertos &&
            destino >= 0 && destino < numeroAeropuertos) {
            adyacencias[origen].push_back(destino);
        }
    }
    entradaGrafo.close();

    if (static_cast<int>(aeropuertos.size()) != numeroAeropuertos) {
        return false;
    }

    ifstream entradaCoordenadas(ficheroCoordenadas);
    if (!entradaCoordenadas.is_open()) {
        return false;
    }

    string linea;
    getline(entradaCoordenadas, linea);  // Saltar cabecera
    int indice = 0;
    while (getline(entradaCoordenadas, linea)) {
        if (indice >= numeroAeropuertos) {
            return false;
        }

        istringstream fila(linea);
        string codigo;
        char separador;
        if (!getline(fila, codigo, ',') || codigo != aeropuertos[indice].iata ||
            !(fila >> aeropuertos[indice].latitud >> separador >>
              aeropuertos[indice].longitud) ||
            separador != ',') {
            return false;
        }
        indice++;
    }

    return indice == numeroAeropuertos;
}

int Grafo::buscarIndice(const string& codigo) {
    for (int i = 0; i < numeroAeropuertos; i++) {
        if (aeropuertos[i].iata == codigo) {
            return i;
        }
    }
    return -1;
}

vector<int> Grafo::buscarRutaMinima(int origen, int destino) {
    vector<bool> visitado(numeroAeropuertos, false);
    vector<int> predecesor(numeroAeropuertos, -1);
    queue<int> cola;

    visitado[origen] = true;
    cola.push(origen);

    bool encontrado = false;

    while (!cola.empty()) {
        int actual = cola.front();
        cola.pop();

        if (actual == destino) {
            encontrado = true;
            break;
        }

        for (int vecino : adyacencias[actual]) {
            if (!visitado[vecino]) {
                visitado[vecino] = true;
                predecesor[vecino] = actual;
                cola.push(vecino);
            }
        }
    }

    vector<int> ruta;
    if (!encontrado) {
        return ruta;
    }

    int nodo = destino;
    while (nodo != -1) {
        ruta.push_back(nodo);
        nodo = predecesor[nodo];
    }
    reverse(ruta.begin(), ruta.end());

    return ruta;
}

RutaConDistancia Grafo::buscarRutaMenorDistancia(int origen, int destino) {
    vector<double> distancias(numeroAeropuertos, -1.0);
    vector<int> predecesor(numeroAeropuertos, -1);
    vector<bool> visitado(numeroAeropuertos, false);

    distancias[origen] = 0.0;

    for (int i = 0; i < numeroAeropuertos; i++) {
        int actual = -1;

        for (int aeropuerto = 0; aeropuerto < numeroAeropuertos; aeropuerto++) {
            if (!visitado[aeropuerto] && distancias[aeropuerto] >= 0 &&
                (actual == -1 || distancias[aeropuerto] < distancias[actual])) {
                actual = aeropuerto;
            }
        }

        if (actual == -1) break;

        visitado[actual] = true;
        if (actual == destino) break;

        for (int vecino : adyacencias[actual]) {
            const double distanciaNueva = distancias[actual] + distanciaEntre(actual, vecino);
            if (!visitado[vecino] && (distancias[vecino] < 0 || distanciaNueva < distancias[vecino])) {
                distancias[vecino] = distanciaNueva;
                predecesor[vecino] = actual;
            }
        }
    }

    if (distancias[destino] < 0) return {{}, 0.0};

    vector<int> ruta;
    for (int aeropuerto = destino; aeropuerto != -1; aeropuerto = predecesor[aeropuerto])
        ruta.push_back(aeropuerto);

    reverse(ruta.begin(), ruta.end());
    return {ruta, distancias[destino]};
}