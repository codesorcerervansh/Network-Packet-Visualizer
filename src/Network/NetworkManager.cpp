#include "NPRS/Network/NetworkManager.h"
#include <stdexcept>

namespace nprs {

NetworkManager::~NetworkManager() {
    DynamicArray<int> ids = graph_.nodeIds();
    for (size_t i = 0; i < ids.size(); ++i) {
        if (tables_.contains(ids[i])) delete tables_.get(ids[i]);
    }
}

int NetworkManager::createRouter(const std::string& label, float x, float y) {
    int id = nextId_++;
    Router r(id, label.empty() ? ("R" + std::to_string(id)) : label);
    r.x = x; r.y = y;
    routers_.put(id, r);
    graph_.addNode(id);
    tables_.put(id, new RoutingTable());
    return id;
}

void NetworkManager::deleteRouter(int id) {
    if (!graph_.hasNode(id)) throw std::invalid_argument("deleteRouter - unknown router id");
    if (tables_.contains(id)) { delete tables_.get(id); tables_.remove(id); }
    routers_.remove(id);
    graph_.removeNode(id);
    recalculateAllTables();
}

void NetworkManager::connectRouters(int a, int b, double weight) {
    if (!graph_.hasNode(a) || !graph_.hasNode(b))
        throw std::invalid_argument("connectRouters - unknown router id");
    graph_.addEdge(a, b, weight);
    recalculateAllTables();
}

void NetworkManager::disconnectRouters(int a, int b) {
    graph_.removeEdge(a, b);
    recalculateAllTables();
}

void NetworkManager::setLinkUp(int a, int b, bool up) {
    graph_.setEdgeUp(a, b, up);
    recalculateAllTables();
}

void NetworkManager::setLinkWeight(int a, int b, double weight) {
    if (!graph_.hasEdge(a, b)) throw std::invalid_argument("setLinkWeight - unknown link");
    graph_.setEdgeWeight(a, b, weight);
    recalculateAllTables();
}

void NetworkManager::recalculateAllTables() {
    DynamicArray<int> ids = graph_.nodeIds();
    for (size_t i = 0; i < ids.size(); ++i) {
        tables_.get(ids[i])->rebuild(ids[i], graph_, algo_);
    }
}

} // namespace nprs
