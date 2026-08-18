#include "NPRS/Router/RoutingTable.h"

namespace nprs {

void RoutingTable::rebuild(int ownerId, const Graph& graph, const RoutingAlgorithm& algo) {
    entries_.clear();
    DynamicArray<int> ids = graph.nodeIds();
    for (size_t i = 0; i < ids.size(); ++i) {
        int dest = ids[i];
        if (dest == ownerId) continue;
        AlgorithmResult r = algo.run(graph, ownerId, dest);
        RouteEntry entry;
        entry.reachable = r.reachable;
        if (r.reachable) {
            entry.cost = r.totalCost;
            entry.nextHop = r.path.size() > 1 ? r.path[1] : dest;
        }
        entries_.put(dest, entry);
    }
}

RouteEntry RoutingTable::routeTo(int destination) const {
    if (!entries_.contains(destination)) return RouteEntry();
    return entries_.get(destination);
}

} // namespace nprs
