#pragma once
#include "AdjacencyList.h"
#include "../DataStructures/DynamicArray.h"

namespace nprs {

// Undirected weighted graph. Node existence is tracked by whether it has an
// (possibly empty) entry in the adjacency map, so isolated routers still show
// up in nodeIds().
class Graph {
public:
    void addNode(int id);
    void removeNode(int id);
    bool hasNode(int id) const;

    void addEdge(int a, int b, double weight);
    void removeEdge(int a, int b);
    bool hasEdge(int a, int b) const;

    // marks the link up/down without deleting it, so recalculation can see it again
    void setEdgeUp(int a, int b, bool up);
    void setEdgeWeight(int a, int b, double weight);

    const LinkedList<Edge>& neighbors(int id) const;
    DynamicArray<int> nodeIds() const;

    size_t nodeCount() const { return adj_.size(); }

private:
    AdjacencyList adj_;
};

} // namespace nprs
