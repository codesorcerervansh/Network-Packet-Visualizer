#include "NPRS/Simulation/Statistics.h"

namespace nprs {

void Statistics::update(const PacketManager& pm) {
    delivered_ = dropped_ = inTransit_ = 0;
    const auto& packets = pm.packets();
    for (size_t i = 0; i < packets.size(); ++i) {
        switch (packets[i].status) {
            case PacketStatus::Delivered: ++delivered_; break;
            case PacketStatus::Dropped:   ++dropped_; break;
            case PacketStatus::InTransit: ++inTransit_; break;
        }
    }
}

} // namespace nprs
