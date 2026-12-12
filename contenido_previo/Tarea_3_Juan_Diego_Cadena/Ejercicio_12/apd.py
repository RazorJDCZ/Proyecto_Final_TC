# Juan Diego Cadena, 329220
import json
import sys
from collections import deque


def leer_apd(ruta):
    with open(ruta, "r", encoding="utf-8") as archivo:
        apd = json.load(archivo)
    claves = {"sigma", "gamma", "Q", "qinicial", "F", "inicial_gcl", "delta"}
    if not isinstance(apd, dict) or not claves.issubset(apd):
        raise ValueError("El archivo no tiene el formato de un PDA")
    if apd["qinicial"] not in apd["Q"] or any(estado not in apd["Q"] for estado in apd["F"]):
        raise ValueError("El PDA contiene estados inválidos")
    for transicion in apd["delta"]:
        requeridas = {"desde", "lee", "pop", "push", "hacia"}
        if not isinstance(transicion, dict) or not requeridas.issubset(transicion):
            raise ValueError("Hay una transición incompleta")
        if transicion["desde"] not in apd["Q"] or transicion["hacia"] not in apd["Q"]:
            raise ValueError("Hay una transición con un estado inválido")
        if not isinstance(transicion["push"], list):
            raise ValueError("El campo push debe ser una lista")
    return apd


def leer_cadenas(ruta):
    with open(ruta, "r", encoding="utf-8") as archivo:
        return archivo.read().splitlines()


def excede_poda(pila, restante, inicial_gcl):
    cantidad = sum(1 for simbolo in pila if simbolo != "$" and simbolo != inicial_gcl)
    return cantidad > restante


def simular(apd, cadena, usar_poda=True):
    transiciones = {estado: [] for estado in apd["Q"]}
    for transicion in apd["delta"]:
        transiciones[transicion["desde"]].append(transicion)
    configuracion_inicial = (apd["qinicial"], 0, ())
    cola = deque([configuracion_inicial])
    visitadas = {configuracion_inicial}
    exploradas = 0
    finales = set(apd["F"])
    while cola:
        estado, posicion, pila = cola.popleft()
        exploradas += 1
        if estado in finales and posicion == len(cadena):
            return True, exploradas
        for transicion in transiciones.get(estado, []):
            lee = transicion["lee"]
            if lee == "ε":
                nueva_posicion = posicion
            elif cadena.startswith(lee, posicion):
                nueva_posicion = posicion + len(lee)
            else:
                continue
            pop = transicion["pop"]
            if pop == "ε":
                resto_pila = pila
            elif pila and pila[0] == pop:
                resto_pila = pila[1:]
            else:
                continue
            nueva_pila = tuple(transicion["push"]) + resto_pila
            if usar_poda and excede_poda(
                nueva_pila,
                len(cadena) - nueva_posicion,
                apd["inicial_gcl"],
            ):
                continue
            nueva_configuracion = (transicion["hacia"], nueva_posicion, nueva_pila)
            if nueva_configuracion not in visitadas:
                visitadas.add(nueva_configuracion)
                cola.append(nueva_configuracion)
    return False, exploradas


def guardar_resultados(resultados, ruta):
    with open(ruta, "w", encoding="utf-8") as archivo:
        for resultado in resultados:
            archivo.write(("true" if resultado else "false") + "\n")


def main():
    if len(sys.argv) not in (4, 5):
        print("Uso: python apd.py apd.json cadenas.txt output.txt [--sin-poda]")
        return 1
    if len(sys.argv) == 5 and sys.argv[4] != "--sin-poda":
        print("La única opción disponible es --sin-poda")
        return 1
    try:
        apd = leer_apd(sys.argv[1])
        cadenas = leer_cadenas(sys.argv[2])
        usar_poda = len(sys.argv) == 4
        resultados = []
        for cadena in cadenas:
            aceptada, exploradas = simular(apd, cadena, usar_poda)
            resultados.append(aceptada)
            nombre = cadena if cadena else "(vacia)"
            print(f"Cadena {nombre}: {exploradas} configuraciones exploradas")
        guardar_resultados(resultados, sys.argv[3])
        print(f"Los resultados se guardaron en {sys.argv[3]}")
        return 0
    except (OSError, json.JSONDecodeError, ValueError) as error:
        print(f"Error: {error}")
        return 1


if __name__ == "__main__":
    sys.exit(main())
