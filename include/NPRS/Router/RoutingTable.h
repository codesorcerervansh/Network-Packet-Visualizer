#pragma once
#include "../DataStructures/HashMap.h"
#include "../Graph/Graph.h"
#include "../Algorithms/RoutingAlgorithm.h"

namespace nprs {

struct RouteEntry {
    int nextHop = -1;
    double cost = 0.0;
    bool reachable = false;
};

// One router's view of "how do I get to X". Rebuilt from scratch any time the
// topology changes (link add/remove/failure) by re-running the algorithm from
// this router to every other node - simplest possible answer to "recalculate
// after a failure" and cheap enough for the network sizes this project targets.
class RoutingTable {
public:
    void rebuild(int ownerId, const Graph& graph, const RoutingAlgorithm& algo);
    RouteEntry routeTo(int destination) const;
    bool hasRoute(int destination) const { return entries_.contains(destination); }

private:
    HashMap<int, RouteEntry> entries_;
};

} // namespace nprs
