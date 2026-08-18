#pragma once
#include "../Packet/PacketManager.h"

namespace nprs {

// Rolls the current packet set into simple running counters for the
// StatisticsDashboard - delivered / dropped / in-flight totals.
class Statistics {
public:
    void update(const PacketManager& pm);

    size_t delivered() const { return delivered_; }
    size_t dropped() const { return dropped_; }
    size_t inTransit() const { return inTransit_; }

private:
    size_t delivered_ = 0, dropped_ = 0, inTransit_ = 0;
};

} // namespace nprs
