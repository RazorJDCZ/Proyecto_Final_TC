# Juan Diego Cadena, 329220

import ast
import json
from collections import deque
from pathlib import Path


carpeta = Path(__file__).parent


def leer_gramatica():
    texto = (carpeta / "gramatica.json").read_text(encoding="utf-8")

    # Tambien permite las comillas simples que aparecen en el enunciado.
    try:
        return json.loads(texto)
    except json.JSONDecodeError:
        return ast.literal_eval(texto)


def reconocer(cadena, gramatica):
    variables = gramatica["V"]
    terminales = gramatica["sigma"]
    reglas = gramatica["reglas"]
    simbolo_inicial = gramatica["inicial"]

    # Una configuracion contiene: posicion de la entrada y contenido de la pila.
    cola = deque([(0, (simbolo_inicial,))])
    visitadas = set()

    # Evita que una regla recursiva haga crecer la pila para siempre.
    regla_mas_larga = max(
        len(regla)
        for lista_de_reglas in reglas.values()
        for regla in lista_de_reglas
    )
    limite_pila = max(
        30,
        (len(cadena) + 1) * (len(variables) + 1) * (regla_mas_larga + 1),
    )

    while cola:
        posicion, pila = cola.popleft()

        if (posicion, pila) in visitadas:
            continue
        visitadas.add((posicion, pila))

        # Se acepta si se termino la cadena y tambien la pila.
        if posicion == len(cadena) and len(pila) == 0:
            return True

        if len(pila) == 0:
            continue

        tope = pila[-1]
        resto = pila[:-1]

        if tope in variables:
            # El PDA prueba cada produccion de la variable del tope.
            for produccion in reglas[tope]:
                if produccion in ("e", "epsilon", "ε", ""):
                    nueva_pila = resto
                else:
                    # Se invierte para que el primer simbolo quede en el tope.
                    nueva_pila = resto + tuple(reversed(produccion))

                if len(nueva_pila) <= limite_pila:
                    cola.append((posicion, nueva_pila))

        elif tope in terminales:
            # Un terminal se saca de la pila si coincide con la entrada.
            if posicion < len(cadena) and tope == cadena[posicion]:
                cola.append((posicion + 1, resto))

    return False


def main():
    gramatica = leer_gramatica()
    cadenas = (carpeta / "datos.txt").read_text(encoding="utf-8").splitlines()
    resultados = []

    for cadena in cadenas:
        aceptada = reconocer(cadena.strip(), gramatica)

        if aceptada:
            resultados.append("true")
        else:
            resultados.append("false")

    (carpeta / "output.txt").write_text(
        "\n".join(resultados) + "\n", encoding="utf-8"
    )
    print("Resultados guardados en output.txt")


if __name__ == "__main__":
    main()
