#include "NPRS/Graph/Graph.h"
#include <cassert>
#include <cstdio>

using namespace nprs;

int main() {
    Graph g;
    g.addNode(1); g.addNode(2); g.addNode(3);
    assert(g.hasNode(1) && g.hasNode(2) && g.hasNode(3));

    g.addEdge(1, 2, 4.0);
    g.addEdge(2, 3, 1.5);
    assert(g.hasEdge(1, 2));
    assert(g.hasEdge(2, 1)); // undirected
    assert(!g.hasEdge(1, 3));

    g.setEdgeUp(1, 2, false);
    for (auto& e : g.neighbors(1)) if (e.to == 2) assert(!e.up);

    g.removeEdge(2, 3);
    assert(!g.hasEdge(2, 3));

    g.removeNode(2);
    assert(!g.hasNode(2));
    assert(g.nodeCount() == 2);

    printf("test_graph: OK\n");
    return 0;
}
