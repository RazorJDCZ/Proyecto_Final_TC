# Juan Diego Cadena
# 329220


import json
import sys

if len(sys.argv) == 4:
    archivo_json = sys.argv[1]
    archivo_cadenas = sys.argv[2]
    archivo_salida = sys.argv[3]
else:
    archivo_json = "especificacion.json"
    archivo_cadenas = "cadenas.txt"
    archivo_salida = "output.txt"

with open(archivo_json, "r", encoding="utf-8") as archivo:
    dfa = json.load(archivo)

with open(archivo_cadenas, "r") as archivo:
    cadenas = archivo.read().splitlines()

with open(archivo_salida, "w") as archivo:
    for cadena in cadenas:
        estado = dfa["qinicial"]
        valido = True

        for simbolo in cadena:
            if simbolo not in dfa["sigma"]:
                valido = False
                break

            estado = dfa["delta"][estado][simbolo]

        if valido and estado in dfa["F"]:
            archivo.write("true\n")
        else:
            archivo.write("false\n")

# Ejecutar
# python ../Ejercicio_23/main.py afd.json cadenas.txt output.txt
