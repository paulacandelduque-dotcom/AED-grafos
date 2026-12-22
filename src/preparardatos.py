import urllib.request
import csv
import os
import html

os.makedirs('data', exist_ok=True)

# Descargamos archivos oficiales de OpenFlights si estos no existen en la carpeta data
if not os.path.isfile('data/airports.dat'):
    urllib.request.urlretrieve('https://raw.githubusercontent.com/jpatokal/openflights/master/data/airports.dat', 'data/airports.dat')
if not os.path.isfile('data/routes.dat'):
    urllib.request.urlretrieve('https://raw.githubusercontent.com/jpatokal/openflights/master/data/routes.dat', 'data/routes.dat')

# Leemos los aereopuertos validos y les asignamos IDs correlativos: 0, 1, 2...
id_a_numero = {}
lista_iatas = []
coordenadas = []
tabla_aeropuertos = []
contador = 0
with open('data/airports.dat', 'r', encoding='utf-8') as archivo_iatas:
    lector_aeropuertos = csv.reader(archivo_iatas)
    for fila in lector_aeropuertos:
        id_original = fila[0]
        iata = fila[4]
        if iata != '\\N' and iata not in lista_iatas:  # Filtramos aeropuertos sin IATA y duplicados
            id_a_numero[fila[0]] = contador
            lista_iatas.append(iata)
            coordenadas.append((fila[6], fila[7]))  # Latitud y longitud
            tabla_aeropuertos.append((iata, fila[2], fila[3])) # Pa el HTML que muestra los IATAs de las ciudades/países
            contador += 1

# Guardamos la lista de códigos IATA ordenada por índice
with open('data/lista_iatas.txt', 'w', encoding='utf-8') as archivo_iatas:
    for iata in lista_iatas:
        archivo_iatas.write(iata + '\n')

# Guardamos las coordenadas asociadas a cada código IATA
with open('data/coordenadas.csv', 'w', encoding='utf-8', newline='') as archivo_coordenadas:
    escritor = csv.writer(archivo_coordenadas)
    escritor.writerow(['iata', 'latitud', 'longitud'])
    for iata, (latitud, longitud) in zip(lista_iatas, coordenadas):
        escritor.writerow([iata, latitud, longitud])

# Leemos los vuelos directos (aristas únicas)
aristas = set()
with open('data/routes.dat', 'r', encoding='utf-8') as archivo_rutas:
    lector_rutas = csv.reader(archivo_rutas)
    for fila in lector_rutas:
        id_origen = fila[3]  # Asumimos que el ID del aeropuerto de origen está en la columna 4 (índice 3)
        id_destino = fila[5]  # Asumimos que el ID del aeropuerto de destino está en la columna 6 (índice 5)
        if id_origen in id_a_numero and id_destino in id_a_numero:
            u = id_a_numero[id_origen]
            v= id_a_numero[id_destino]
            if u!=v:  # Evitamos aristas de un aeropuerto a sí mismo     
                aristas.add((u, v))

# Escribimos el grafo en limpio para C++
with open('data/grafo.txt', 'w', encoding='utf-8') as archivo_grafo:
    archivo_grafo.write(f"{contador} {len(aristas)}\n")
    for u, v in aristas:
        archivo_grafo.write(f"{u} {v}\n")

# Creamos el HTML pa los IATAs
with open('data/iata.html', 'w', encoding='utf-8') as archivo:
    archivo.write("""
<!doctype html>
<html lang="es">
<head>
    <meta charset="utf-8">
    <title>Correspondencia IATA</title>
    <style>
        body { font-family: sans-serif; margin: 40px; }
        table { border-collapse: collapse; width: 100%; }
        th, td { border: 1px solid #ccc; padding: 8px; }
        th { background: #eee; }
    </style>
</head>
<body>
    <h1>Correspondencia de aeropuertos IATA</h1>
    <table>
        <thead>
            <tr>
                <th>IATA</th>
                <th>Ciudad</th>
                <th>País</th>
            </tr>
        </thead>
        <tbody>
""")

    for iata, ciudad, pais in tabla_aeropuertos:
        iata = html.escape(iata)
        ciudad = html.escape(ciudad)
        pais = html.escape(pais)
        archivo.write(
            f"<tr><td>{iata}</td><td>{ciudad}</td><td>{pais}</td></tr>\n"
        )

    archivo.write("""
        </tbody>
    </table>
</body>
</html>
""")

print(f"Grafo preparado: {contador} aeropuertos y {len(aristas)} vuelos directos.")
