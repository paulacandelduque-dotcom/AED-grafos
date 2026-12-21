#include "grafo.h"

#include <algorithm>
#include <fstream>
#include <queue>

using namespace std;

bool Grafo::cargar(const string& ficheroIatas, const string& ficheroGrafo) {
    ifstream entradaIatas(ficheroIatas);
    if (!entradaIatas.is_open()) {
        return false;
    }

    iatas.clear();
    
    string codigo;
    while (entradaIatas >> codigo) {
        iatas.push_back(codigo);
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

    return static_cast<int>(iatas.size()) == numeroAeropuertos;
}

int Grafo::buscarIndice(const string& codigo) {
    for (int i = 0; i < numeroAeropuertos; i++) {
        if (iatas[i] == codigo) {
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