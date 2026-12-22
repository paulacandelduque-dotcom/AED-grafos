#include "interprete.h"
#include <fstream>
#include <iostream>
#include <cctype>

using namespace std;

string mayusculas(string codigo) {
    for (int i = 0; i < codigo.length(); i++) {
        codigo[i] = toupper(codigo[i]);
    }

    return codigo;
}

int Interprete::menu() {
    cout << "\nOpciones disponibles (indique el numero):\n1) Ruta con el menor nº de vuelos posibles entre 2 aeropuertos.\n2) Ruta más corta (en distancia) entre 2 aeropuertos.\n3) Mostrar tabla de códigos IATA.\n4) Salir." << endl;
    int opcion;
    
    int resultado = -1;
    while(resultado == -1){
        cin >> opcion;
        resultado = ejecutarOpcion((int) opcion);
        cin.clear();
        cin.ignore(1000, '\n');
    }
    
    return resultado;
}

int Interprete::ejecutarOpcion(int opcion) {
    switch(opcion){
        case 1: return mostrarRutaMinima();
        case 2: return mostrarRutaMenorDistancia();
        case 3: return mostrarTablaIATA();
        case 4: return 0;
        default: 
            cout << "Entrada invalida. Por favor, intentelo de nuevo." << endl;
            return -1;
    }
}

int Interprete::mostrarRutaMinima() {
    ofstream archivoRuta("data/ruta.txt");
    if (!archivoRuta.is_open()) {
        cout << "Error: no se pudo crear data/ruta.txt" << endl;
        return 1;
    }

    string codigoOrigen;
    string codigoDestino;
    cout << "Aeropuerto de origen (IATA): ";
    cin >> codigoOrigen;
    cout << "Aeropuerto de destino (IATA): ";
    cin >> codigoDestino;

    codigoOrigen = mayusculas(codigoOrigen);
    codigoDestino = mayusculas(codigoDestino);

    int origen = grafo.buscarIndice(codigoOrigen);
    int destino = grafo.buscarIndice(codigoDestino);

    if (origen == -1) {
        cout << "Origen no encontrado: " << codigoOrigen << endl;
        return 1;
    }
    if (destino == -1) {
        cout << "Destino no encontrado: " << codigoDestino << endl;
        return 1;
    }

    vector<int> ruta = grafo.buscarRutaMinima(origen, destino);
    if (ruta.empty()) {
        cout << "No hay una ruta entre " << codigoOrigen << " y " << codigoDestino << endl;
        return 0;
    }

    for (int aeropuerto : ruta) {
        archivoRuta << grafo.obtenerIata(aeropuerto) << endl;
    }
    archivoRuta.close();
    if (!archivoRuta) {
        cout << "Error: no se pudo escribir data/ruta.txt" << endl;
        return 1;
    }

    cout << "Ruta: " << grafo.obtenerIata(ruta[0]);
    for (int i = 1; i < (int)ruta.size(); i++) 
        cout << " -> " << grafo.obtenerIata(ruta[i]);
    
    cout << "\nNº de vuelos: " << ruta.size() - 1 << endl;
    return 0;
}

int Interprete::mostrarRutaMenorDistancia() {
    ofstream archivoRuta("data/ruta.txt");
    if (!archivoRuta.is_open()) {
        cout << "Error: no se pudo crear data/ruta.txt" << endl;
        return 1;
    }

    string codigoOrigen;
    string codigoDestino;
    cout << "Aeropuerto de origen (IATA): ";
    cin >> codigoOrigen;
    cout << "Aeropuerto de destino (IATA): ";
    cin >> codigoDestino;

    codigoOrigen = mayusculas(codigoOrigen);
    codigoDestino = mayusculas(codigoDestino);

    int origen = grafo.buscarIndice(codigoOrigen);
    int destino = grafo.buscarIndice(codigoDestino);

    if (origen == -1) {
        cout << "Origen no encontrado: " << codigoOrigen << endl;
        return 1;
    }
    if (destino == -1) {
        cout << "Destino no encontrado: " << codigoDestino << endl;
        return 1;
    }

    RutaConDistancia resultado = grafo.buscarRutaMenorDistancia(origen, destino);
    if (resultado.aeropuertos.empty()) {
        cout << "No hay una ruta entre " << codigoOrigen << " y " << codigoDestino << endl;
        return 0;
    }

    for (int aeropuerto : resultado.aeropuertos) {
        archivoRuta << grafo.obtenerIata(aeropuerto) << endl;
    }
    archivoRuta.close();
    if (!archivoRuta) {
        cout << "Error: no se pudo escribir data/ruta.txt" << endl;
        return 1;
    }

    cout << "Ruta: " << grafo.obtenerIata(resultado.aeropuertos[0]);
    for (int i = 1; i < (int)resultado.aeropuertos.size(); i++) {
        cout << " -> " << grafo.obtenerIata(resultado.aeropuertos[i]);
    }
    cout << "\nDistancia total: " << resultado.distanciaKm << " km" << endl;
    return 0;
}

int Interprete::mostrarTablaIATA() {
    int resultado = system("xdg-open data/iata.html");

    if (resultado != 0) {
        cout << "No se pudo abrir data/iata.html" << endl;
    }

    cout << "\nOpciones disponibles (indique el numero):\n1) Ruta con el menor nº de vuelos posibles entre 2 aeropuertos.\n2) Ruta más corta (en distancia) entre 2 aeropuertos.\n3) Mostrar tabla de códigos IATA." << endl;
    return -1;
}