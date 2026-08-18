#pragma once
#include "EventScheduler.h"
#include "Statistics.h"
#include "../Network/NetworkManager.h"
#include "../Network/FailureSimulator.h"
#include "../Packet/PacketManager.h"

namespace nprs {

// Top-level tick loop. Owns PacketManager/Statistics/EventScheduler and pulls
// events off the queue once per tick, mutating NetworkManager/PacketManager
// as needed. The GUI layer just calls tick() and reads back state to draw.
class Simulator {
public:
    Simulator(NetworkManager& network, FailureSimulator& failures)
        : network_(network), failures_(failures), packets_(network) {}

    void tick();
    void requestSpawn(int source, int destination);
    void requestLinkFailure(int a, int b);
    void requestLinkRestore(int a, int b);

    PacketManager& packetManager() { return packets_; }
    const PacketManager& packetManager() const { return packets_; }
    const Statistics& statistics() const { return stats_; }

private:
    NetworkManager& network_;
    FailureSimulator& failures_;
    PacketManager packets_;
    Statistics stats_;
    EventScheduler events_;
};

} // namespace nprs
