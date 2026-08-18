#pragma once
#include "RoutingAlgorithm.h"

namespace nprs {

class Dijkstra : public RoutingAlgorithm {
public:
    AlgorithmResult run(const Graph& graph, int source, int destination) const override;
    const char* name() const override { return "Dijkstra"; }
};

} // namespace nprs
