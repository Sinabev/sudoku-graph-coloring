#include <cassert>
#include <utility>
#include "graph.hpp"
int main() {
    List<int> a; a.push_back(1); a.push_front(2); a.push_back(3);
    auto i = a.begin(); ++i; a.insert(i, 4); assert(a.size() == 4);
    assert(a.pop_front() == 2 && a.pop_back() == 3);
    List<int> b(a); b = std::move(a); assert(a.size() == 0 && b.size() == 2);
    assert(b.pop_front() == 4 && b.pop_back() == 1);
    Graph g; g.add_vertex(); g.add_vertex(); g.add_vertex();
    g.connect(1,2); g.connect(2,3); g.connect(1,3);
    Graph h; h.add_vertex(); h = g; assert(h.color());
    assert(h[1]->color() != h[2]->color() && h[1]->color() != h[3]->color() && h[2]->color() != h[3]->color());
    Graph j; j.add_vertex(); j = std::move(h); assert(j[1]->color() != 0);
    return 0;
}
