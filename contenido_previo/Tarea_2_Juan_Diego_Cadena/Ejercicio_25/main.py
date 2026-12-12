# Juan Diego Cadena
# 329220

import json
import sys

if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")


def unir(a, b):
    if a == "∅":
        return b
    if b == "∅" or a == b:
        return a
    return "(" + a + "|" + b + ")"


def concatenar(a, b):
    if a == "∅" or b == "∅":
        return "∅"
    if a == "ε":
        return b
    if b == "ε":
        return a
    return a + b


def estrella(a):
    if a == "∅" or a == "ε":
        return "ε"
    if len(a) == 1:
        return a + "*"
    return "(" + a + ")*"


def obtener(a, b):
    return delta.get(a, {}).get(b, "∅")


nombre = sys.argv[1] if len(sys.argv) > 1 else "especificacion.json"

with open(nombre, "r", encoding="utf-8") as archivo:
    automata = json.load(archivo)

Q = automata["Q"]

inicio = "qs"
final = "qf"

while inicio in Q:
    inicio += "1"

while final in Q or final == inicio:
    final += "1"

estados = [inicio] + Q + [final]
delta = {q: {} for q in estados}

delta[inicio][automata["qinicial"]] = "ε"

for estado in automata["F"]:
    delta[estado][final] = "ε"

for estado in Q:
    for simbolo, destinos in automata["delta"].get(estado, {}).items():

        if not isinstance(destinos, list):
            destinos = [destinos]

        if simbolo == "ε" or simbolo == "e":
            simbolo = "ε"

        for destino in destinos:
            anterior = obtener(estado, destino)
            delta[estado][destino] = unir(anterior, simbolo)

gnfa = {
    "sigma": automata["sigma"],
    "Q": estados,
    "qinicial": inicio,
    "qfinal": final,
    "delta": {q: d for q, d in delta.items() if d}
}

with open("gnfa.json", "w", encoding="utf-8") as archivo:
    json.dump(gnfa, archivo, indent=4, ensure_ascii=False)

print("GNFA generado correctamente")

for eliminar in Q:

    for origen in estados:
        if origen == eliminar:
            continue

        for destino in estados:
            if destino == eliminar:
                continue

            directo = obtener(origen, destino)

            camino = concatenar(
                concatenar(
                    obtener(origen, eliminar),
                    estrella(obtener(eliminar, eliminar))
                ),
                obtener(eliminar, destino)
            )

            nuevo = unir(directo, camino)

            if nuevo != "∅":
                delta[origen][destino] = nuevo

    delta.pop(eliminar)

    for estado in delta:
        delta[estado].pop(eliminar, None)

    estados.remove(eliminar)

resultado = obtener(inicio, final)

with open("regex.txt", "w", encoding="utf-8") as archivo:
    archivo.write(resultado)

print("Expresion regular generada correctamente")
print(resultado)

# Ejecutar
# python main.py especificacion.json
# python main.py afn.json
