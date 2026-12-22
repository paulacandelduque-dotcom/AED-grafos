# Rutas aéreas mínimas

Proyecto universitario de la asignatura de Algoritmos y Estructuras de Datos I. Representa aeropuertos y vuelos como un grafo dirigido y busca una ruta entre dos aeropuertos.

## Qué hace

- Prepara los datos de aeropuertos y rutas de OpenFlights.
- Representa cada aeropuerto como un vértice y cada vuelo como una arista dirigida.
- Busca una ruta con el menor número de vuelos mediante búsqueda en anchura (BFS).
- Busca también la ruta de menor distancia mediante Dijkstra, usando la distancia
  geográfica entre las coordenadas de cada par de aeropuertos conectados.
- Muestra la ruta en la terminal y la guarda en `data/ruta.txt`.
- Genera un mapa HTML de la ruta con Folium.

La ruta mínima en la opción 1 se refiere al **menor número de vuelos**. La opción 2 minimiza la suma de las distancias geográficas de cada vuelo; no tiene en cuenta duración, precio ni escalas.

## Requisitos

- `g++` y `make`.
- Python 3.
- Folium, necesario solo para generar el mapa.
- Conexión a Internet si hay que descargar los datos originales o cargar las teselas del mapa.

Se recomienda crear un entorno virtual e instalar Folium:

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install folium
```

## Uso (Linux)

Desde la carpeta raíz del proyecto:

```bash
make ejecutar
```

El comando prepara los datos, compila el programa y lo ejecuta. Elige la opción `1` e introduce los códigos IATA de origen y destino, por ejemplo:

```text
1
MAD
JFK
```

Después de encontrar una ruta, genera el mapa con:

```bash
.venv/bin/python visualizarMapa.py
```

Si el entorno virtual está activado, también puedes ejecutar `python visualizarMapa.py`. El programa crea `ruta.html` en la carpeta raíz del proyecto; ábrelo en un navegador. El mapa base necesita conexión a Internet.

## Datos generados

`src/preparardatos.py` descarga `airports.dat` y `routes.dat` de OpenFlights si no están ya en `data/`, y genera:

| Archivo | Contenido |
| --- | --- |
| `data/lista_iatas.txt` | Códigos IATA en el mismo orden que los vértices del grafo. |
| `data/grafo.txt` | Número de aeropuertos y vuelos, seguido de las aristas del grafo. |
| `data/coordenadas.csv` | Código IATA, latitud y longitud de cada aeropuerto. |

Al buscar una ruta, el programa escribe sus códigos IATA, uno por línea, en `data/ruta.txt`. `visualizarMapa.py` usa ese archivo y `data/coordenadas.csv` para generar el mapa.