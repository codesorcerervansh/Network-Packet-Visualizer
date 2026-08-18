#include "NPRS/Algorithms/Dijkstra.h"
#include "NPRS/DataStructures/MinHeap.h"
#include "NPRS/DataStructures/HashMap.h"
#include <limits>

namespace nprs {

AlgorithmResult Dijkstra::run(const Graph& graph, int source, int destination) const {
    AlgorithmResult result;
    if (!graph.hasNode(source) || !graph.hasNode(destination)) {
        return result;
    }

    const double INF = std::numeric_limits<double>::infinity();
    HashMap<int, double> dist;
    HashMap<int, int> prev;
    HashMap<int, bool> finalized;
    MinHeap<int> pq;

    DynamicArray<int> ids = graph.nodeIds();
    for (size_t i = 0; i < ids.size(); ++i) {
        dist.put(ids[i], INF);
        finalized.put(ids[i], false);
    }
    dist.put(source, 0.0);
    pq.push(source, 0.0);

    while (!pq.empty()) {
        HeapItem<int> top = pq.popMin();
        int u = top.value;
        if (finalized.get(u)) continue; // stale entry left by an earlier relax
        finalized.put(u, true);
        result.visitOrder.pushBack(u);

        if (u == destination) break;

        for (auto& edge : graph.neighbors(u)) {
            if (!edge.up) continue; // skip failed links
            double alt = dist.get(u) + edge.weight;
            if (alt < dist.get(edge.to)) {
                dist.put(edge.to, alt);
                prev.put(edge.to, u);
                pq.push(edge.to, alt);
            }
        }
    }

    if (dist.get(destination) < INF) {
        result.reachable = true;
        result.totalCost = dist.get(destination);
        DynamicArray<int> reversed;
        int cur = destination;
        reversed.pushBack(cur);
        while (cur != source) {
            cur = prev.get(cur);
            reversed.pushBack(cur);
        }
        for (size_t i = reversed.size(); i-- > 0;) result.path.pushBack(reversed[i]);
    }

    return result;
}

} // namespace nprs
