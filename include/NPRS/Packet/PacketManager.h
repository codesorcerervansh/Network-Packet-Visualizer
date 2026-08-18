#pragma once
#include "Packet.h"
#include "../Network/NetworkManager.h"
#include "../DataStructures/DynamicArray.h"

namespace nprs {

// Spawns packets, advances them one hop at a time along the route their
// origin router's current RoutingTable resolves for them, and retires them
// once delivered or once a hop turns out to be unreachable (link failed
// mid-flight, router removed, etc).
class PacketManager {
public:
    explicit PacketManager(NetworkManager& network) : network_(network), nextId_(1) {}

    int spawnPacket(int source, int destination);
    void advanceAll();        // one hop step for every in-transit packet
    void clearDelivered();

    const DynamicArray<Packet>& packets() const { return packets_; }
    DynamicArray<Packet>& packets() { return packets_; }

private:
    NetworkManager& network_;
    DynamicArray<Packet> packets_;
    int nextId_;
};

} // namespace nprs
