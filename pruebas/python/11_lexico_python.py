# Comentarios, líneas en blanco y bloques de una línea

x = 3   # comentario al final

if x > 2: print('tres o más')
if x > 5:
    pass
else:
		# este comentario tiene otra sangría y no cuenta
    print('sin "pass"')
while x > 0: x = x - 1
print(x)
