PYTHON ?= python3
CXX ?= g++

.PHONY: test
test:
	$(MAKE) -C .. part2 part3
	$(PYTHON) probar_division.py --compiler "$(CXX)"
