#include "NPRS/Algorithms/Dijkstra.h"
#include <cassert>
#include <cstdio>

using namespace nprs;

int main() {
    Graph g;
    for (int i = 1; i <= 5; ++i) g.addNode(i);
    g.addEdge(1, 2, 4); g.addEdge(1, 3, 1);
    g.addEdge(3, 2, 1); g.addEdge(2, 4, 1); g.addEdge(4, 5, 3);

    Dijkstra d;
    AlgorithmResult r = d.run(g, 1, 5);
    assert(r.reachable);
    assert(r.totalCost == 6.0);
    assert(r.path.size() == 5); // 1-3-2-4-5
    assert(r.path[0] == 1 && r.path[r.path.size() - 1] == 5);

    // disconnected destination must report unreachable, not crash
    Graph isolated;
    isolated.addNode(10); isolated.addNode(20);
    AlgorithmResult r2 = d.run(isolated, 10, 20);
    assert(!r2.reachable);
    assert(r2.path.empty());

    // a failed link should route around it if an alternate exists
    g.setEdgeUp(1, 3, false);
    AlgorithmResult r3 = d.run(g, 1, 5);
    assert(r3.reachable);
    assert(r3.path[1] == 2); // now goes 1-2-...

    printf("test_dijkstra: OK\n");
    return 0;
}
