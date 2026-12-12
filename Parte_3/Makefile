CXX ?= g++
FLEX ?= flex
BISON ?= bison
PYTHON ?= python3
CXXFLAGS ?= -O2 -std=c++17 -Wall -Wextra -Wpedantic

BUILD_DIR ?= build/native
BIN_DIR ?= .
EXEEXT ?=
PROGRAM = $(BIN_DIR)/py2cpp$(EXEEXT)
OBJECTS = $(addprefix $(BUILD_DIR)/,main.o lexer.o parser.o translation.o expressions.o literals.o layout.o facts.o)
HEADERS = src/translation.hpp src/layout.hpp

.PHONY: all test test-ui clean windows
all: $(PROGRAM)

$(PROGRAM): $(OBJECTS)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.cpp $(BUILD_DIR)/%.hpp: src/%.y | $(BUILD_DIR)
	$(BISON) -Wall -Wno-precedence -Werror=conflicts-sr -Werror=conflicts-rr -v \
	    --report=states,solved --defines=$(BUILD_DIR)/$*.hpp --output=$(BUILD_DIR)/$*.cpp $<

$(BUILD_DIR)/lexer.cpp: src/lexer.l | $(BUILD_DIR)
	$(FLEX) --outfile=$@ $<

$(BUILD_DIR)/lexer.o: $(BUILD_DIR)/lexer.cpp $(BUILD_DIR)/parser.hpp $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -Isrc -I$(BUILD_DIR) -c $< -o $@

$(BUILD_DIR)/parser.o: $(BUILD_DIR)/parser.cpp $(BUILD_DIR)/parser.hpp $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -Isrc -I$(BUILD_DIR) -c $< -o $@

$(BUILD_DIR)/main.o: src/main.cpp $(BUILD_DIR)/parser.hpp $(HEADERS)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -Isrc -I$(BUILD_DIR) -c $< -o $@

$(BUILD_DIR)/%.o: src/%.cpp $(HEADERS) | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

test: all
	$(PYTHON) tests/test_py2cpp.py $(PROGRAM) --compiler "$(CXX)"

test-ui: all
	$(PYTHON) tests/test_gui.py

windows:
	$(MAKE) all CXX=x86_64-w64-mingw32-g++ EXEEXT=.exe LDFLAGS=-static \
	    BUILD_DIR=build/windows BIN_DIR=build/windows

clean:
	$(RM) -r build py2cpp
