# Proyecto final: calculadoras (Parte 1) y traductores cpp2py / py2cpp (Partes 2 y 3).
#   make        construye calc_bin, calc_rom, cpp2py y py2cpp
#   make test   construye y corre la batería de pruebas
#   make clean  borra lo generado

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wno-unused-function
BISON    ?= bison
FLEX     ?= flex
PYTHON   ?= python3
B        := build

.PHONY: all test clean
all: calc_bin calc_rom cpp2py py2cpp

$(B):
	mkdir -p $(B)

# --- Parte 1: el mismo lexer y la misma gramática dan las dos calculadoras ---
$(B)/calc.tab.cpp: Parte_1/calc.y | $(B)
	$(BISON) -v -Wall -Wno-precedence -Werror=conflicts-sr -Werror=conflicts-rr -d -o $@ $<
$(B)/calc.lex.cpp: Parte_1/calc.l $(B)/calc.tab.cpp
	$(FLEX) -o $@ $<
CALC := $(B)/calc.tab.cpp $(B)/calc.lex.cpp
calc_bin: $(CALC) Parte_1/numeros.hpp
	$(CXX) $(CXXFLAGS) -IParte_1 -I$(B) -DMODO_ROMANO=0 $(CALC) -o $@
calc_rom: $(CALC) Parte_1/numeros.hpp
	$(CXX) $(CXXFLAGS) -IParte_1 -I$(B) -DMODO_ROMANO=1 $(CALC) -o $@

# --- Partes 2 y 3: un traductor por carpeta ---
$(B)/%.tab.cpp: Parte_2/%.y | $(B)
	$(BISON) -v -Wall -Wno-precedence -Werror=conflicts-sr -Werror=conflicts-rr -d -o $@ $<
$(B)/%.tab.cpp: Parte_3/%.y | $(B)
	$(BISON) -v -Wall -Wno-precedence -Werror=conflicts-sr -Werror=conflicts-rr -d -o $@ $<
$(B)/%.lex.cpp: Parte_2/%.l $(B)/%.tab.cpp
	$(FLEX) -o $@ $<
$(B)/%.lex.cpp: Parte_3/%.l $(B)/%.tab.cpp
	$(FLEX) -o $@ $<
cpp2py py2cpp: %: $(B)/%.tab.cpp $(B)/%.lex.cpp comun/traductor.hpp
	$(CXX) $(CXXFLAGS) -I$(B) -Icomun $(B)/$@.tab.cpp $(B)/$@.lex.cpp -o $@

test: all
	$(PYTHON) pruebas/correr_pruebas.py

clean:
	rm -rf $(B) calc_bin calc_rom cpp2py py2cpp pruebas/salidas
