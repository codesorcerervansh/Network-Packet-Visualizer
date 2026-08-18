#include "NPRS/Packet/PacketManager.h"

namespace nprs {

int PacketManager::spawnPacket(int source, int destination) {
    Packet p(nextId_++, source, destination);
    if (network_.hasRouter(source) && network_.hasRouter(destination)) {
        RouteEntry e = network_.routingTableFor(source).routeTo(destination);
        if (!e.reachable) {
            p.status = PacketStatus::Dropped;
        } else {
            // walk next hops until destination, guarding against routing loops
            p.route.pushBack(source);
            int cur = source;
            size_t guard = network_.routerIds().size() + 1;
            while (cur != destination && guard-- > 0) {
                RouteEntry step = network_.routingTableFor(cur).routeTo(destination);
                if (!step.reachable) { p.status = PacketStatus::Dropped; break; }
                cur = step.nextHop;
                p.route.pushBack(cur);
            }
        }
    } else {
        p.status = PacketStatus::Dropped;
    }
    packets_.pushBack(p);
    return p.id;
}

void PacketManager::advanceAll() {
    for (size_t i = 0; i < packets_.size(); ++i) {
        Packet& p = packets_[i];
        if (p.status != PacketStatus::InTransit) continue;
        if (p.hopIndex + 1 >= p.route.size()) { p.status = PacketStatus::Delivered; continue; }
        ++p.hopIndex;
        p.progress = 0.f;
        if (p.route[p.hopIndex] == p.destination) p.status = PacketStatus::Delivered;
    }
}

void PacketManager::clearDelivered() {
    DynamicArray<Packet> kept;
    for (size_t i = 0; i < packets_.size(); ++i) {
        if (packets_[i].status == PacketStatus::InTransit) kept.pushBack(packets_[i]);
    }
    packets_ = kept;
}

} // namespace nprs
