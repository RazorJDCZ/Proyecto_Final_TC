# Juan Diego Cadena, 329220
import json
import sys
from itertools import product


def leer_gramatica(ruta):
    with open(ruta, "r", encoding="utf-8") as archivo:
        gramatica = json.load(archivo)
    validar_gramatica(gramatica)
    return {
        "sigma": list(gramatica["sigma"]),
        "V": list(gramatica["V"]),
        "inicial": gramatica["inicial"],
        "reglas": {
            variable: [list(regla) for regla in gramatica["reglas"].get(variable, [])]
            for variable in gramatica["V"]
        },
    }


def validar_gramatica(gramatica):
    claves = {"sigma", "V", "inicial", "reglas"}
    if not isinstance(gramatica, dict) or not claves.issubset(gramatica):
        raise ValueError("El archivo no tiene el formato de una gramática")
    sigma = gramatica["sigma"]
    variables = gramatica["V"]
    reglas = gramatica["reglas"]
    if not isinstance(sigma, list) or not all(isinstance(x, str) and len(x) == 1 for x in sigma):
        raise ValueError("Cada terminal de sigma debe ser un carácter")
    if len(sigma) != len(set(sigma)):
        raise ValueError("sigma contiene terminales repetidos")
    if not isinstance(variables, list) or not all(isinstance(x, str) and x for x in variables):
        raise ValueError("V debe ser una lista de nombres de variables")
    if len(variables) != len(set(variables)):
        raise ValueError("V contiene variables repetidas")
    if set(sigma) & set(variables):
        raise ValueError("Un símbolo no puede ser terminal y variable a la vez")
    if gramatica["inicial"] not in variables:
        raise ValueError("La variable inicial no pertenece a V")
    if not isinstance(reglas, dict) or set(reglas) - set(variables):
        raise ValueError("Hay reglas para símbolos que no pertenecen a V")
    simbolos = set(sigma) | set(variables)
    for variable in variables:
        lista = reglas.get(variable, [])
        if not isinstance(lista, list):
            raise ValueError(f"Las reglas de {variable} deben estar en una lista")
        for regla in lista:
            if not isinstance(regla, list) or any(simbolo not in simbolos for simbolo in regla):
                raise ValueError(f"La regla de {variable} contiene símbolos inválidos")


def agregar_regla(lista, regla):
    if regla not in lista:
        lista.append(regla)


def nueva_variable(variables, letra, inicio):
    numero = inicio
    nombre = f"{letra}{numero}"
    while nombre in variables:
        numero += 1
        nombre = f"{letra}{numero}"
    variables.append(nombre)
    return nombre


def agregar_variable_inicial(gramatica):
    variables = list(gramatica["V"])
    nueva_inicial = nueva_variable(variables, "S", 0)
    variables.remove(nueva_inicial)
    variables.insert(0, nueva_inicial)
    reglas = {nueva_inicial: [[gramatica["inicial"]]]}
    for variable in gramatica["V"]:
        reglas[variable] = [list(regla) for regla in gramatica["reglas"][variable]]
    return {
        "sigma": list(gramatica["sigma"]),
        "V": variables,
        "inicial": nueva_inicial,
        "reglas": reglas,
    }


def encontrar_anulables(gramatica):
    anulables = set()
    cambio = True
    while cambio:
        cambio = False
        for variable in gramatica["V"]:
            for regla in gramatica["reglas"][variable]:
                if not regla or all(simbolo in anulables for simbolo in regla):
                    if variable not in anulables:
                        anulables.add(variable)
                        cambio = True
    return anulables


def eliminar_epsilon(gramatica):
    anulables = encontrar_anulables(gramatica)
    reglas = {variable: [] for variable in gramatica["V"]}
    for variable in gramatica["V"]:
        for regla in gramatica["reglas"][variable]:
            if not regla:
                if variable == gramatica["inicial"]:
                    agregar_regla(reglas[variable], [])
                continue
            posiciones = [i for i, simbolo in enumerate(regla) if simbolo in anulables]
            for elecciones in product([False, True], repeat=len(posiciones)):
                quitar = {posiciones[i] for i, valor in enumerate(elecciones) if valor}
                nueva_regla = [simbolo for i, simbolo in enumerate(regla) if i not in quitar]
                if nueva_regla or variable == gramatica["inicial"]:
                    agregar_regla(reglas[variable], nueva_regla)
    return {
        "sigma": list(gramatica["sigma"]),
        "V": list(gramatica["V"]),
        "inicial": gramatica["inicial"],
        "reglas": reglas,
    }


def es_unitaria(regla, variables):
    return len(regla) == 1 and regla[0] in variables


def eliminar_unitarias(gramatica):
    conjunto_variables = set(gramatica["V"])
    reglas = {variable: [] for variable in gramatica["V"]}
    for variable in gramatica["V"]:
        alcanzables = {variable}
        cambio = True
        while cambio:
            cambio = False
            for actual in list(alcanzables):
                for regla in gramatica["reglas"][actual]:
                    if es_unitaria(regla, conjunto_variables) and regla[0] not in alcanzables:
                        alcanzables.add(regla[0])
                        cambio = True
        for actual in gramatica["V"]:
            if actual in alcanzables:
                for regla in gramatica["reglas"][actual]:
                    if not es_unitaria(regla, conjunto_variables):
                        agregar_regla(reglas[variable], list(regla))
    return {
        "sigma": list(gramatica["sigma"]),
        "V": list(gramatica["V"]),
        "inicial": gramatica["inicial"],
        "reglas": reglas,
    }


def convertir_reglas_a_fnc(gramatica):
    variables_originales = list(gramatica["V"])
    variables = list(variables_originales)
    reglas = {variable: [] for variable in variables}
    variables_terminales = {}
    for variable in variables_originales:
        for regla in gramatica["reglas"][variable]:
            if len(regla) <= 1:
                agregar_regla(reglas[variable], list(regla))
                continue
            reemplazada = []
            for simbolo in regla:
                if simbolo in gramatica["sigma"]:
                    if simbolo not in variables_terminales:
                        nueva = nueva_variable(variables, "U", 0)
                        variables_terminales[simbolo] = nueva
                        reglas[nueva] = [[simbolo]]
                    reemplazada.append(variables_terminales[simbolo])
                else:
                    reemplazada.append(simbolo)
            izquierda = variable
            for i in range(len(reemplazada) - 2):
                nueva = nueva_variable(variables, "A", 1)
                reglas[nueva] = []
                agregar_regla(reglas[izquierda], [reemplazada[i], nueva])
                izquierda = nueva
            agregar_regla(reglas[izquierda], reemplazada[-2:])
    return {
        "sigma": list(gramatica["sigma"]),
        "V": variables,
        "inicial": gramatica["inicial"],
        "reglas": reglas,
    }


def verificar_fnc(gramatica):
    variables = set(gramatica["V"])
    inicial = gramatica["inicial"]
    for variable in gramatica["V"]:
        for regla in gramatica["reglas"][variable]:
            if not regla:
                if variable != inicial:
                    return False
            elif len(regla) == 1:
                if regla[0] not in gramatica["sigma"]:
                    return False
            elif len(regla) == 2:
                if regla[0] not in variables or regla[1] not in variables:
                    return False
                if inicial in regla:
                    return False
            else:
                return False
    return True


def mostrar(titulo, gramatica):
    print(f"\n{titulo}")
    print(json.dumps(gramatica, ensure_ascii=False, indent=2))


def guardar_gramatica(gramatica, ruta):
    with open(ruta, "w", encoding="utf-8") as archivo:
        json.dump(gramatica, archivo, ensure_ascii=False, indent=2)
        archivo.write("\n")


def main():
    if len(sys.argv) != 3:
        print("Uso: python gcl_a_fnc.py gramatica.json fnc.json")
        return 1
    try:
        gramatica = leer_gramatica(sys.argv[1])
        etapa_1 = agregar_variable_inicial(gramatica)
        mostrar("Etapa 1: nueva variable inicial", etapa_1)
        etapa_2 = eliminar_epsilon(etapa_1)
        mostrar("Etapa 2: reglas epsilon eliminadas", etapa_2)
        etapa_3 = eliminar_unitarias(etapa_2)
        mostrar("Etapa 3: reglas unitarias eliminadas", etapa_3)
        etapa_4 = convertir_reglas_a_fnc(etapa_3)
        mostrar("Etapa 4: lados derechos convertidos", etapa_4)
        if not verificar_fnc(etapa_4):
            raise ValueError("El resultado no cumple la forma normal de Chomsky")
        guardar_gramatica(etapa_4, sys.argv[2])
        print(f"\nLa gramática cumple la Definición 2.8 y se guardó en {sys.argv[2]}")
        return 0
    except (OSError, json.JSONDecodeError, ValueError) as error:
        print(f"Error: {error}")
        return 1


if __name__ == "__main__":
    sys.exit(main())
