#include "grafo.h"

class Interprete{
    private:
        Grafo& grafo;
    public:
        Interprete(Grafo& g): grafo(g) {}
        int menu();
        int ejecutarOpcion(int opcion);
        int mostrarRutaMinima();
        int mostrarRutaMenorDistancia();
        int mostrarTablaIATA();
};

string mayusculas(string codigo);
void mensajeInicial();