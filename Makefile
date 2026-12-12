PYTHON ?= python3
CXX ?= g++

.PHONY: all part1 part2 part3 test test-roundtrip windows
all: part1 part2 part3

part1:
	$(MAKE) -C Parte_1 all

part2:
	$(MAKE) -C Parte_2 all

part3:
	$(MAKE) -C Parte_3 all

test: all
	$(MAKE) -C Parte_1 test
	$(MAKE) -C Parte_2 test
	$(MAKE) -C Parte_3 test
	$(PYTHON) Parte_3/tests/test_roundtrip.py Parte_2/cpp2py Parte_3/py2cpp --compiler "$(CXX)"

test-roundtrip: part2 part3
	$(PYTHON) Parte_3/tests/test_roundtrip.py Parte_2/cpp2py Parte_3/py2cpp --compiler "$(CXX)"

windows:
	$(MAKE) -C Parte_1 windows
	$(MAKE) -C Parte_2 windows
	$(MAKE) -C Parte_3 windows
