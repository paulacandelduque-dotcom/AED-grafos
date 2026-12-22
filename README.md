# Rutas aéreas mínimas

Proyecto universitario de la asignatura de Algoritmos y Estructuras de Datos I. Representa aeropuertos y vuelos como un grafo dirigido y busca una ruta entre dos aeropuertos.

## Qué hace

- Descarga y prepara los datos de aeropuertos y rutas de OpenFlights.
- Representa cada aeropuerto como un vértice y cada vuelo como una arista dirigida.
- **Busca la ruta con el menor número de vuelos mediante BFS.**
- **Busca la ruta de menor distancia mediante Dijkstra.**
- Calcula las distancias mediante las coordenadas geográficas de los aeropuertos.
- Permite consultar los códigos IATA, las ciudades y los países en una tabla HTML.
- Muestra la ruta encontrada en la terminal y la guarda en `data/ruta.txt`.
- Genera un mapa HTML interactivo de la ruta mediante Folium.

## Opciones del programa

1. Ruta con el menor número de vuelos posibles.
2. Ruta con la menor distancia geográfica total.
3. Mostrar la tabla de códigos IATA, ciudades y países.
4. Salir del programa.

La opción 2 minimiza la suma de las distancias geográficas de los vuelos. No tiene en cuenta precios, duraciones ni horarios.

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

El comando prepara los datos, compila el programa y lo ejecuta. Tras ello, eliges la opcíón que se desee. Por ejemplo, elige la opción `1` e introduce los códigos IATA de origen y destino:

```text
1
MAD
JFK
```

Después de encontrar una ruta (mediante el uso de la opción `1` o `2`), genera el mapa con:

```bash
.venv/bin/python visualizarMapa.py
```

Si el entorno virtual está activado, también puedes ejecutar `python visualizarMapa.py`. 
El programa crea `rutaVisual.html` en la carpeta raíz del proyecto. El mapa debería abrirse directamente en el navegador. Si esto no ocurre, abrelo manualmente. El mapa base necesita conexión a Internet.

Nota: si no se tiene previamente abierto una pestaña de Firefox, Chrome, o el navegador que uses, puede ser que el programa se pille al ejecutar la opción 3. Para solucionarlo, tan solo cierre el navegador, o tenlo previamente abierto.

## Datos generados

`src/preparardatos.py` descarga `airports.dat` y `routes.dat` de OpenFlights si no están ya en `data/`, y genera:

| Archivo | Contenido |
| --- | --- |
| `data/lista_iatas.txt` | Códigos IATA en el mismo orden que los vértices del grafo. |
| `data/grafo.txt` | Número de aeropuertos y vuelos, seguido de las aristas del grafo. |
| `data/coordenadas.csv` | Código IATA, latitud y longitud de cada aeropuerto. |
| `data/iata.html` | Tabla con códigos IATA, ciudades y países. |
| `data/ruta.txt` | Códigos IATA de la última ruta encontrada. |
| `rutaVisual.html` | Mapa HTML de la última ruta encontrada. |