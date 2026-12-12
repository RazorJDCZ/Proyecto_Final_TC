# Ejercicio 12

Ejecutar desde la carpeta `Ejercicio_12`.

Construir el PDA:

```powershell
python gcl_a_apd.py fnc.json apd.json
```

Archivo generado:

```text
apd.json
```

Simular el PDA:

```powershell
python apd.py apd.json cadenas.txt output.txt
```

Archivo generado:

```text
output.txt
```

Prueba con la gramática del ejercicio 7:

```powershell
python gcl_a_apd.py pruebas\fnc_ejercicio_7.json pruebas\apd_ejercicio_7.json
python apd.py pruebas\apd_ejercicio_7.json pruebas\cadenas_ejercicio_7.txt pruebas\output_ejercicio_7.txt
```

Archivos generados:

```text
pruebas\apd_ejercicio_7.json
pruebas\output_ejercicio_7.txt
```

Prueba con la gramática G4 sin convertir a FNC:

```powershell
python gcl_a_apd.py pruebas\gramatica_g4.json pruebas\apd_g4_sin_fnc.json
python apd.py pruebas\apd_g4_sin_fnc.json pruebas\cadenas_g4.txt pruebas\output_g4.txt
```

Archivos generados:

```text
pruebas\apd_g4_sin_fnc.json
pruebas\output_g4.txt
```

Prueba con la gramática del ejercicio 1e:

```powershell
python gcl_a_apd.py pruebas\fnc_ejercicio_1e.json pruebas\apd_ejercicio_1e.json
python apd.py pruebas\apd_ejercicio_1e.json pruebas\cadenas_ejercicio_1e.txt pruebas\output_ejercicio_1e.txt
```

Archivos generados:

```text
pruebas\apd_ejercicio_1e.json
pruebas\output_ejercicio_1e.txt
```
