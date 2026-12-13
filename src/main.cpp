#include <iostream>
#include <exception>
#include "sudoku.hpp"

int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Usage: sudoku puzzle.txt\n"; return 2; }
    try {
        Sudoku sudoku;
        sudoku.set_clues(argv[1]);
        if (!sudoku.solve()) { std::cout << "No solution available!\n"; return 1; }
        sudoku.print();
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 2; }
}
