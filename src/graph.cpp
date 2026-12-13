#include <algorithm>
#include <string>
#include <utility>
#include "graph.hpp"
#include "memory.hpp"

Graph::Vertex::Vertex(size_t id) : m_id(id), m_color(0) { }

size_t Graph::Vertex::id() const {
    return m_id;
}

int Graph::Vertex::color() const {
    return m_color;
}

bool Graph::Vertex::color(int color) {
    // Always allow setting color to 0 (unassigned)
    if (color == 0) {
        m_color = 0;
        return true;
    }
    
    // Check if any neighbor has the same color
    for (auto neighbor : m_neighbors) {
        if (neighbor->color() == color) {
            return false;
        }
    }
    
    m_color = color;
    return true;
}

void Graph::Vertex::add_neighbor(Vertex* other) {
    if (!other || other == this) return;
    
    // Check if neighbor already exists
    for (auto neighbor : m_neighbors) {
        if (neighbor == other) return;
    }
    
    // Add bidirectional connection
    m_neighbors.push_back(other);
    other->m_neighbors.push_back(this);
}

void Graph::Vertex::remove_neighbor(Vertex* other) {
    if (!other) return;
    
    // Remove from this vertex's neighbors
    for (auto it = m_neighbors.begin(); it != m_neighbors.end(); ++it) {
        if (*it == other) {
            m_neighbors.remove(it);
            break;
        }
    }
    
    // Remove from other vertex's neighbors
    for (auto it = other->m_neighbors.begin(); it != other->m_neighbors.end(); ++it) {
        if (*it == this) {
            other->m_neighbors.remove(it);
            break;
        }
    }
}

Graph::Graph() { }

Graph::~Graph() {
    for (auto vertex : m_vertices) {
        delete vertex;
    }
}

Graph::Graph(const Graph& other) {
    // Create new vertices with same IDs
    for (auto vertex : other.m_vertices) {
        Vertex* new_vertex = new Vertex(vertex->id());
        new_vertex->m_color = vertex->color();
        m_vertices.push_back(new_vertex);
    }
    
    // Recreate connections using the same vertex IDs
    for (auto vertex : other.m_vertices) {
        Vertex* current = (*this)[vertex->id()];
        for (auto neighbor : vertex->m_neighbors) {
            current->add_neighbor((*this)[neighbor->id()]);
        }
    }
}

Graph::Graph(Graph&& other) {
    std::swap(m_vertices, other.m_vertices);
}

Graph& Graph::operator=(const Graph& other) {
    if (this != &other) {
        Graph temp(other);
        std::swap(m_vertices, temp.m_vertices);
    }
    return *this;
}

Graph& Graph::operator=(Graph&& other) {
    if (this != &other) {
        Graph temp(std::move(other));
        std::swap(m_vertices, temp.m_vertices);
    }
    return *this;
}

size_t Graph::add_vertex() {
    size_t new_id = m_vertices.size() + 1;  // 1-based indexing
    Vertex* new_vertex = new Vertex(new_id);
    m_vertices.push_back(new_vertex);
    return new_id;
}

Graph::Vertex* Graph::operator[](size_t id)
{


    if (m_vertices.size() == 0) {

        throw std::domain_error("Vertex with the given ID does not exist.");
    }

    for (List<Vertex*>::Iterator it = m_vertices.begin(); it != m_vertices.end(); ++it) {
        if (*it == nullptr) {

            throw std::runtime_error("Corrupted m_vertices: nullptr entry.");
        }



        if ((*it)->id() == id) {

            return *it;
        }
    }


    throw std::domain_error("Vertex with the given ID does not exist.");
}

void Graph::connect(size_t id1, size_t id2) {
    try {
        Vertex* v1 = (*this)[id1];
        Vertex* v2 = (*this)[id2];
        v1->add_neighbor(v2);
    } catch (const std::domain_error& e) {
        throw std::domain_error("Cannot connect: " + std::string(e.what()));
    }
}

int Graph::max_color() const {
    int max_degree = 0;
    
    // Find maximum degree in the graph
    for (auto vertex : m_vertices) {
        int degree = 0;
        degree = static_cast<int>(vertex->m_neighbors.size());
        max_degree = std::max(max_degree, degree);
    }
    
    // Maximum possible color is max_degree + 1
    return max_degree + 1;
}

bool Graph::color_helper(List<Vertex*>::Iterator vertex) {
    if (vertex == m_vertices.end()) return true;

    auto next = vertex;
    ++next;
    if ((*vertex)->color() != 0) return color_helper(next);

    for (int c = 1; c <= max_color(); c++) {
        if ((*vertex)->color(c)) {
            if (color_helper(next)) return true;
            (*vertex)->color(0);
        }
    }
    return false;
}

bool Graph::color() {
    return color_helper(m_vertices.begin());
}
