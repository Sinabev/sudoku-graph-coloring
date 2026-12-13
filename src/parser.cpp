#include <fstream>
#include <string>
#include <sstream>
#include <stdexcept>
#include "graph.hpp"
#include "sudoku.hpp"

Graph create(const char* filename) {
    std::ifstream f(filename);
    if (!f) throw std::runtime_error("Cannot open graph file");
    Graph graph;
    std::string line;
    size_t rows = 0;
    while (std::getline(f, line)) {
        if (line.find_first_not_of(" \t\r") != std::string::npos) {
            graph.add_vertex();
            ++rows;
        }
    }
    f.clear(); f.seekg(0);
    size_t r = 0;
    while (std::getline(f, line)) {
        if (line.find_first_not_of(" \t\r") == std::string::npos) continue;
        ++r;
        std::stringstream ss(line);
        int edge;
        size_t c = 0;
        while (ss >> edge) {
            ++c;
            if (c > rows || (edge != 0 && edge != 1) || (r == c && edge))
                throw std::runtime_error("Invalid adjacency matrix");
            if (edge) graph.connect(r, c);
        }
        if (c != rows || !ss.eof()) throw std::runtime_error("Invalid adjacency row");
    }
    return graph;
}

void Sudoku::set_clues(const char* filename) {
    std::ifstream f(filename);
    if (!f) throw std::runtime_error("Cannot open puzzle file");
    int clues[81];
    for (int i = 0; i < 81; ++i) {
        if (!(f >> clues[i]) || clues[i] < 0 || clues[i] > 9)
            throw std::runtime_error("Expected 81 digits from 0 to 9");
    }
    std::string extra;
    if (f >> extra) throw std::runtime_error("Too many clues");
    for (size_t i = 1; i <= 81; ++i) (*this)[i]->color(0);
    for (size_t i = 1; i <= 81; ++i) {
        if (!(*this)[i]->color(clues[i-1]))
            throw std::runtime_error("Conflicting clues");
    }
}
