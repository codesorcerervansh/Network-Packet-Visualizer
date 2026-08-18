#pragma once
#include "../Graph/Graph.h"
#include "../Router/Router.h"
#include "../Router/RoutingTable.h"
#include "../Algorithms/RoutingAlgorithm.h"
#include "../DataStructures/HashMap.h"
#include "../DataStructures/DynamicArray.h"

namespace nprs {

// Owns the live topology: routers, links, and every router's routing table.
// This is what the ControlPanel mutates directly, and what Dijkstra reads
// from when the user asks for a path.
class NetworkManager {
public:
    explicit NetworkManager(const RoutingAlgorithm& algo) : algo_(algo), nextId_(1) {}
    ~NetworkManager();
    NetworkManager(const NetworkManager&) = delete;
    NetworkManager& operator=(const NetworkManager&) = delete;

    int createRouter(const std::string& label, float x, float y);
    void deleteRouter(int id);
    void connectRouters(int a, int b, double weight);
    void disconnectRouters(int a, int b);

    void recalculateAllTables();
    void setLinkUp(int a, int b, bool up); // used by FailureSimulator
    void setLinkWeight(int a, int b, double weight);

    const Graph& graph() const { return graph_; }
    bool hasRouter(int id) const { return routers_.contains(id); }
    const Router& router(int id) const { return routers_.get(id); }
    DynamicArray<int> routerIds() const { return graph_.nodeIds(); }
    const RoutingTable& routingTableFor(int id) const { return *tables_.get(id); }

private:
    Graph graph_;
    HashMap<int, Router> routers_;
    HashMap<int, RoutingTable*> tables_; // RoutingTable holds a HashMap, not copyable
    const RoutingAlgorithm& algo_;
    int nextId_;
};

} // namespace nprs
