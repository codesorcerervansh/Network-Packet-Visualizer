#pragma once
#include "../DataStructures/DynamicArray.h"

namespace nprs {

// Everything the performance panel and the packet layer need out of one
// Dijkstra run: the path itself plus the metrics to display.
struct AlgorithmResult {
    bool reachable = false;
    DynamicArray<int> path;      // source -> ... -> destination, empty if unreachable
    DynamicArray<int> visitOrder; // routers in the order Dijkstra finalized them
    double totalCost = 0.0;

};

} // namespace nprs
