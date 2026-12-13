CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic
SRC = src/graph.cpp src/parser.cpp src/sudoku.cpp

sudoku: $(SRC) src/main.cpp $(wildcard src/*.hpp)
	$(CXX) $(CXXFLAGS) -Isrc $(SRC) src/main.cpp -o $@

test: sudoku
	$(CXX) $(CXXFLAGS) -Isrc $(SRC) tests/test_graph.cpp -o test_graph
	./test_graph
	python3 tests/test_puzzles.py

clean:
	rm -f sudoku test_graph
