#include <iostream>
#include "sudoku.hpp"

Sudoku::Sudoku() {
    for (int i = 0; i < 81; ++i) add_vertex();
    // Cells sharing a row, column or 3x3 box are adjacent.
    for (int a = 0; a < 81; ++a) {
        for (int b = a + 1; b < 81; ++b) {
            int ar = a / 9, ac = a % 9;
            int br = b / 9, bc = b % 9;
            if (ar == br || ac == bc || (ar / 3 == br / 3 && ac / 3 == bc / 3))
                connect(a + 1, b + 1);
        }
    }
}

Sudoku::~Sudoku() {}

bool Sudoku::solve() { return color(); }

void Sudoku::print() {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (c) std::cout << ' ';
            std::cout << (*this)[9*r + c + 1]->color();
        }
        std::cout << '\n';
    }
}

int Sudoku::max_color() const { return 9; }
