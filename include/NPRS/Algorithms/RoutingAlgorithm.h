#pragma once
#include "AlgorithmResult.h"
#include "../Graph/Graph.h"

namespace nprs {

// Kept abstract on purpose even with a single implementation: Simulator,
// NetworkManager and the UI panels are written against this interface, not
// against Dijkstra directly, so nothing downstream needs to change if a
// second algorithm is ever added.
class RoutingAlgorithm {
public:
    virtual ~RoutingAlgorithm() = default;
    virtual AlgorithmResult run(const Graph& graph, int source, int destination) const = 0;
    virtual const char* name() const = 0;
};

} // namespace nprs
