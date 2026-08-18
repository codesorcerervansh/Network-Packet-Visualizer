#include "NPRS/Simulation/Simulator.h"

namespace nprs {

void Simulator::requestSpawn(int source, int destination) {
    events_.schedule({EventType::SpawnPacket, source, destination});
}

void Simulator::requestLinkFailure(int a, int b) {
    events_.schedule({EventType::LinkFailure, a, b});
}

void Simulator::requestLinkRestore(int a, int b) {
    events_.schedule({EventType::LinkRestore, a, b});
}

void Simulator::tick() {
    while (events_.hasNext()) {
        SimEvent e = events_.next();
        switch (e.type) {
            case EventType::SpawnPacket:
                packets_.spawnPacket(e.a, e.b);
                break;
            case EventType::LinkFailure:
                failures_.failLink(e.a, e.b);
                break;
            case EventType::LinkRestore:
                failures_.restoreLink(e.a, e.b);
                break;
            case EventType::AdvancePackets:
                packets_.advanceAll();
                break;
        }
    }
    stats_.update(packets_);
}

} // namespace nprs
