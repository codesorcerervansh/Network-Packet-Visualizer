#include "NPRS/Graph/Graph.h"
#include <stdexcept>

namespace nprs {

void Graph::addNode(int id) {
    if (!adj_.contains(id)) adj_.put(id, LinkedList<Edge>());
}

void Graph::removeNode(int id) {
    if (!adj_.contains(id)) return;
    // strip id out of every other node's adjacency list before dropping it
    DynamicArray<int> ids = nodeIds();
    for (size_t i = 0; i < ids.size(); ++i) {
        if (ids[i] != id) removeEdge(ids[i], id);
    }
    adj_.remove(id);
}

bool Graph::hasNode(int id) const { return adj_.contains(id); }

void Graph::addEdge(int a, int b, double weight) {
    if (!adj_.contains(a) || !adj_.contains(b))
        throw std::invalid_argument("Graph::addEdge - unknown router id");
    if (hasEdge(a, b)) return;
    adj_.get(a).pushBack(Edge(b, weight));
    adj_.get(b).pushBack(Edge(a, weight));
}

void Graph::removeEdge(int a, int b) {
    // LinkedList::removeIf only takes a stateless predicate and the target id
    // changes per call, so rebuild each side's list manually instead.
    if (adj_.contains(a)) {
        LinkedList<Edge>& list = adj_.get(a);
        LinkedList<Edge> kept;
        for (auto& e : list) if (e.to != b) kept.pushBack(e);
        list = kept;
    }
    if (adj_.contains(b)) {
        LinkedList<Edge>& list = adj_.get(b);
        LinkedList<Edge> kept;
        for (auto& e : list) if (e.to != a) kept.pushBack(e);
        list = kept;
    }
}

bool Graph::hasEdge(int a, int b) const {
    if (!adj_.contains(a)) return false;
    for (auto& e : adj_.get(a)) if (e.to == b) return true;
    return false;
}

void Graph::setEdgeUp(int a, int b, bool up) {
    if (adj_.contains(a)) for (auto& e : adj_.get(a)) if (e.to == b) e.up = up;
    if (adj_.contains(b)) for (auto& e : adj_.get(b)) if (e.to == a) e.up = up;
}

void Graph::setEdgeWeight(int a, int b, double weight) {
    if (weight <= 0.0) throw std::invalid_argument("Graph::setEdgeWeight - weight must be positive");
    if (adj_.contains(a)) for (auto& e : adj_.get(a)) if (e.to == b) e.weight = weight;
    if (adj_.contains(b)) for (auto& e : adj_.get(b)) if (e.to == a) e.weight = weight;
}

const LinkedList<Edge>& Graph::neighbors(int id) const {
    return adj_.get(id);
}

DynamicArray<int> Graph::nodeIds() const {
    DynamicArray<int> ids;
    adj_.forEach([&](int id, const LinkedList<Edge>&) { ids.pushBack(id); });
    return ids;
}

} // namespace nprs
