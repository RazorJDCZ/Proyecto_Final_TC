CXX ?= g++
FLEX ?= flex
BISON ?= bison
PYTHON ?= python3
CXXFLAGS ?= -O2 -std=c++17 -Wall -Wextra -Wpedantic

BUILD_DIR ?= build/native
BIN_DIR ?= .
EXEEXT ?=
BIN = $(BIN_DIR)/calc_bin$(EXEEXT)
ROM = $(BIN_DIR)/calc_rom$(EXEEXT)
COMMON = $(addprefix $(BUILD_DIR)/,parser.o lexer.o calculator.o natural.o)

.PHONY: all test clean windows
all: $(BIN) $(ROM)

$(BIN): $(COMMON) $(BUILD_DIR)/main_bin.o
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(ROM): $(COMMON) $(BUILD_DIR)/main_rom.o
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.cpp $(BUILD_DIR)/%.hpp: src/%.y | $(BUILD_DIR)
	$(BISON) -Wall -Werror=conflicts-sr -Werror=conflicts-rr -v \
	    --defines=$(BUILD_DIR)/$*.hpp --output=$(BUILD_DIR)/$*.cpp $<

$(BUILD_DIR)/lexer.cpp: src/lexer.l | $(BUILD_DIR)
	$(FLEX) --outfile=$@ $<

$(BUILD_DIR)/parser.o: $(BUILD_DIR)/parser.cpp $(BUILD_DIR)/parser.hpp src/calculator.hpp src/natural.hpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -Isrc -I$(BUILD_DIR) -c $< -o $@

$(BUILD_DIR)/lexer.o: $(BUILD_DIR)/lexer.cpp $(BUILD_DIR)/parser.hpp src/calculator.hpp src/natural.hpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -Isrc -I$(BUILD_DIR) -c $< -o $@

$(BUILD_DIR)/main_bin.o $(BUILD_DIR)/main_rom.o: src/main.cpp $(BUILD_DIR)/parser.hpp src/calculator.hpp src/natural.hpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -Isrc -I$(BUILD_DIR) $(if $(filter main_rom.o,$(@F)),-DCALC_ROMAN) -c $< -o $@

$(BUILD_DIR)/calculator.o: src/calculator.cpp src/calculator.hpp src/natural.hpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/natural.o: src/natural.cpp src/natural.hpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

test: all
	$(PYTHON) tests/test_calculators.py $(BIN) $(ROM)

windows:
	$(MAKE) all CXX=x86_64-w64-mingw32-g++ EXEEXT=.exe LDFLAGS=-static \
	    BUILD_DIR=build/windows BIN_DIR=build/windows

clean:
	$(RM) -r build calc_bin calc_rom
