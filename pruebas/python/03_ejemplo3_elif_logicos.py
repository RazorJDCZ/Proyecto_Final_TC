nota = 83
bono = 1.5
aprueba = nota >= 70 and not (nota > 100)
if nota >= 90:
    print("A")
elif nota >= 80:
    if nota + bono >= 84.5:
        print("A-")
    else:
        print("B+")
else:
    print("C")
if aprueba:
    print("aprobado")
