# Juan Diego Cadena
# 329220

import json
import sys

with open(sys.argv[1], "r", encoding="utf-8") as archivo:
    afn = json.load(archivo)


def cierre_epsilon(estados):
    resultado = set(estados)
    pendientes = list(estados)

    while pendientes:
        estado = pendientes.pop()

        for siguiente in afn["delta"][estado]["ε"]:
            if siguiente not in resultado:
                resultado.add(siguiente)
                pendientes.append(siguiente)

    return resultado


def nombre_estado(estados):
    contenido = ",".join(q for q in afn["Q"] if q in estados)
    return "{" + contenido + "}"


inicial = cierre_epsilon([afn["qinicial"]])

pendientes = [inicial]
visitados = {nombre_estado(inicial)}
estados_afd = []
finales = []
transiciones = {}

i = 0

while i < len(pendientes):
    actual = pendientes[i]
    i += 1

    nombre = nombre_estado(actual)
    estados_afd.append(nombre)
    transiciones[nombre] = {}

    if any(q in afn["F"] for q in actual):
        finales.append(nombre)

    for simbolo in afn["sigma"]:
        siguientes = set()

        for q in actual:
            siguientes.update(afn["delta"][q][simbolo])

        siguientes = cierre_epsilon(siguientes)
        nuevo_nombre = nombre_estado(siguientes)

        transiciones[nombre][simbolo] = nuevo_nombre

        if nuevo_nombre not in visitados:
            visitados.add(nuevo_nombre)
            pendientes.append(siguientes)

afd = {
    "sigma": afn["sigma"],
    "Q": estados_afd,
    "qinicial": nombre_estado(inicial),
    "F": finales,
    "delta": transiciones
}

with open(sys.argv[2], "w", encoding="utf-8") as archivo:
    json.dump(afd, archivo, indent=4, ensure_ascii=False)

print("AFD generado correctamente")

# Ejecutar
# python afn_a_afd.py afn.json afd.json
