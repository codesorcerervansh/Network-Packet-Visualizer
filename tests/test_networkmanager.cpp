#include "NPRS/Network/FailureSimulator.h"
#include "NPRS/Algorithms/Dijkstra.h"
#include <cassert>
#include <cstdio>
#include <stdexcept>

using namespace nprs;

int main() {
    Dijkstra d;
    NetworkManager nm(d);

    int a = nm.createRouter("A", 0, 0);
    int b = nm.createRouter("B", 1, 0);
    int c = nm.createRouter("C", 2, 0);
    nm.connectRouters(a, b, 1.0);
    nm.connectRouters(b, c, 1.0);
    nm.connectRouters(a, c, 10.0);

    RouteEntry viaB = nm.routingTableFor(a).routeTo(c);
    assert(viaB.reachable);
    assert(viaB.nextHop == b);
    assert(viaB.cost == 2.0);

    FailureSimulator fs(nm);
    fs.failLink(a, b);
    RouteEntry viaDirect = nm.routingTableFor(a).routeTo(c);
    assert(viaDirect.reachable);
    assert(viaDirect.nextHop == c);
    assert(viaDirect.cost == 10.0);

    fs.restoreLink(a, b);
    nm.setLinkWeight(a, b, 3.0);
    assert(nm.graph().hasEdge(a, b));
    for (auto& e : nm.graph().neighbors(a)) if (e.to == b) assert(e.weight == 3.0 && e.up);
    fs.failLink(a, b);
    nm.setLinkWeight(a, b, 2.5);
    for (auto& e : nm.graph().neighbors(a)) if (e.to == b) assert(e.weight == 2.5 && !e.up);
    fs.restoreLink(a, b);
    nm.setLinkWeight(a, c, 8.0);
    assert(nm.routingTableFor(a).routeTo(c).cost == 3.5);
    assert(nm.routingTableFor(a).routeTo(c).nextHop == b);

    nm.deleteRouter(b);
    assert(!nm.hasRouter(b));
    RouteEntry afterRemoval = nm.routingTableFor(a).routeTo(c);
    assert(afterRemoval.reachable);
    assert(afterRemoval.nextHop == c); // only the direct 8.0 link is left

    bool threw = false;
    try { nm.deleteRouter(999); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    printf("test_networkmanager: OK\n");
    return 0;
}
