#include <iostream>
#include <string>
#include "grafo.h"
#include "interprete.h"

using namespace std;

int main() {
    Grafo grafo;
    if (!grafo.cargar("data/lista_iatas.txt", "data/grafo.txt", "data/coordenadas.csv")) {
        cout << "Error: no se pudieron cargar los datos del grafo" << endl;
        return 1;
    }

    Interprete interprete(grafo);
    return interprete.menu();
}
