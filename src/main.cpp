using namespace std;

int numeroAreopuertos;
vector<vector<int>> grafo;      //Lista de adyacencia para representar el grafo
vector<string> iatas;           //iatas[nodo] = codigo IATA (ej: "MAD")

// Función auxiliar para buscar el índice de un código IATA (ej: "MAD" -> 1234)
int buscarIndice(string codigo){
    for (int i = 0; i < numeroAreopuertos; i++) {
        if (iatas[i] == codigo) {
            return i;
        }
    }
    return -1;  // Código IATA no encontrado
}

// ALGORITMO BFS: Encuentra la ruta con menor numero de vuelos
vector<int> buscarRutaMinimabfs(int origen, int destino) {
    vector<bool> visitado(numeroAreopuertos, false);
    vector<int> predecesor(numeroAreopuertos, -1);  //Para reconstruir el camino
    queue<int> cola;

    visitado[origen] = true;
    cola.push(origen);

    bool encontrado = false;

    while (!cola.empty()) {
        int actual = cola.front();
        cola.pop();

        if (actual == destino) {
            encontrado = true;
            break;  // Hemos encontrado el destino
        }

        // Exploramos todos los vuelos directos que salen del aeropuerto 'actual'
        for (int i = 0; i < grafo[actual].size(); i++) {
            int vecino = grafo[actual][i];
            
            if (!visitado[vecino]) {
                visitado[vecino] = true;
                predecesor[vecino] = actual;
                cola.push(vecino);
            }
        }
    }

    // Reconstruir la ruta desde destino hasta origen usando 'predecesor'
    vector<int> ruta;
    if (!encontrado) {
        return ruta;  // Retornar un vector vacío si no hay conexion entre origen y destino
    }

    int nodo = destino;
    while (nodo != -1) {
        ruta.push_back(nodo);
        nodo = predecesor[nodo];
    }
    reverse(ruta.begin(), ruta.end());  // Invertimos la ruta para que vaya de origen a destino

    return ruta;
}

//PROGRAMA PRINCIPAL
int main() {
     // Cargar códigos IATA
    ifstream fichIatas("data/aeropuertos.txt");
    if (!fichIatas.is_open()) {
        cout << "Error: NO se puede abrir data/aeropuertos.txt" << endl;
        return 1;
    }
    string codigo;
    while (fichIatas >> codigo) {
        iatas.push_back(codigo);
    }
    fichIatas.close();
}
