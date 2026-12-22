import csv
from pathlib import Path
import folium
import webbrowser

CARPETA_DATOS = Path(__file__).resolve().parent / "data"

if __name__ == "__main__":
    archivo_coordenadas = CARPETA_DATOS / "coordenadas.csv"
    archivo_ruta = CARPETA_DATOS / "ruta.txt"

    if not archivo_coordenadas.exists():
        raise SystemExit("No existe data/coordenadas.csv. Ejecuta primero el preparador de datos.")
    if not archivo_ruta.exists():
        raise SystemExit("No existe data/ruta.txt. Busca una ruta con el programa C++ primero.")

    with archivo_coordenadas.open(encoding="utf-8", newline="") as archivo:
        lector = csv.DictReader(archivo)
        coordenadas = {
            fila["iata"]: (float(fila["latitud"]), float(fila["longitud"]))
            for fila in lector
        }

    with archivo_ruta.open(encoding="utf-8") as archivo:
        codigos_ruta = [linea.strip() for linea in archivo if linea.strip()]

    if not codigos_ruta:
        raise SystemExit("data/ruta.txt está vacía. Busca una ruta válida con el programa C++.")

    codigos_sin_coordenadas = [
        codigo for codigo in codigos_ruta if codigo not in coordenadas
    ]
    if codigos_sin_coordenadas:
        raise SystemExit(
            "Faltan coordenadas para: " + ", ".join(codigos_sin_coordenadas)
        )

    puntos = [coordenadas[codigo] for codigo in codigos_ruta]
    mapa = folium.Map(location=puntos[0], zoom_start=4, tiles="https://server.arcgisonline.com/ArcGIS/rest/services/World_Street_Map/MapServer/tile/{z}/{y}/{x}",
    attr="Tiles © Esri")

    if len(puntos) > 1:
        folium.PolyLine(puntos, color="red", weight=4).add_to(mapa)
        mapa.fit_bounds(puntos)

    for indice, codigo in enumerate(codigos_ruta):
        folium.Marker(
            location=puntos[indice],
            popup=f"{indice + 1}. {codigo}",
            tooltip=codigo,
        ).add_to(mapa)

    archivo_mapa = "rutaVisual.html"
    mapa.save(archivo_mapa)
    ruta_html = Path(archivo_mapa).resolve()
    webbrowser.open(ruta_html.as_uri())
    print(f"Mapa creado: {archivo_mapa}")
