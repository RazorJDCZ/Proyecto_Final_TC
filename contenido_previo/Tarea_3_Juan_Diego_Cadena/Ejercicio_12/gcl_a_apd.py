# Juan Diego Cadena, 329220
import json
import sys


def leer_gramatica(ruta):
    with open(ruta, "r", encoding="utf-8") as archivo:
        gramatica = json.load(archivo)
    claves = {"sigma", "V", "inicial", "reglas"}
    if not isinstance(gramatica, dict) or not claves.issubset(gramatica):
        raise ValueError("El archivo no tiene el formato de una gramática")
    if gramatica["inicial"] not in gramatica["V"]:
        raise ValueError("La variable inicial no pertenece a V")
    simbolos = set(gramatica["sigma"]) | set(gramatica["V"])
    for variable in gramatica["V"]:
        if variable not in gramatica["reglas"]:
            raise ValueError(f"Faltan las reglas de {variable}")
        for regla in gramatica["reglas"][variable]:
            if not isinstance(regla, list) or any(simbolo not in simbolos for simbolo in regla):
                raise ValueError(f"La regla de {variable} contiene símbolos inválidos")
    return gramatica


def agregar_sin_repetir(lista, simbolo):
    if simbolo not in lista:
        lista.append(simbolo)


def construir_apd(gramatica):
    gamma = ["$"]
    for simbolo in gramatica["V"] + gramatica["sigma"]:
        agregar_sin_repetir(gamma, simbolo)
    delta = [
        {
            "desde": "qinicio",
            "lee": "ε",
            "pop": "ε",
            "push": [gramatica["inicial"], "$"],
            "hacia": "qbucle",
        }
    ]
    for variable in gramatica["V"]:
        for regla in gramatica["reglas"][variable]:
            delta.append(
                {
                    "desde": "qbucle",
                    "lee": "ε",
                    "pop": variable,
                    "push": list(regla),
                    "hacia": "qbucle",
                }
            )
    for terminal in gramatica["sigma"]:
        delta.append(
            {
                "desde": "qbucle",
                "lee": terminal,
                "pop": terminal,
                "push": [],
                "hacia": "qbucle",
            }
        )
    delta.append(
        {
            "desde": "qbucle",
            "lee": "ε",
            "pop": "$",
            "push": [],
            "hacia": "qacepta",
        }
    )
    return {
        "sigma": list(gramatica["sigma"]),
        "gamma": gamma,
        "Q": ["qinicio", "qbucle", "qacepta"],
        "qinicial": "qinicio",
        "F": ["qacepta"],
        "inicial_gcl": gramatica["inicial"],
        "delta": delta,
    }


def guardar_apd(apd, ruta):
    with open(ruta, "w", encoding="utf-8") as archivo:
        json.dump(apd, archivo, ensure_ascii=False, indent=2)
        archivo.write("\n")


def main():
    if len(sys.argv) != 3:
        print("Uso: python gcl_a_apd.py fnc.json apd.json")
        return 1
    try:
        gramatica = leer_gramatica(sys.argv[1])
        apd = construir_apd(gramatica)
        guardar_apd(apd, sys.argv[2])
        print(f"El PDA se guardó en {sys.argv[2]}")
        return 0
    except (OSError, json.JSONDecodeError, ValueError) as error:
        print(f"Error: {error}")
        return 1


if __name__ == "__main__":
    sys.exit(main())
