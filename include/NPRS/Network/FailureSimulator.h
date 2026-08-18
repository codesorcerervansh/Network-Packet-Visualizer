#pragma once
#include "NetworkManager.h"

namespace nprs {

// Link failure only (per locked scope - no router failure, no congestion).
// Marks a link down on the live graph and triggers a full routing-table
// recalculation so every router's next hop reflects the outage immediately.
class FailureSimulator {
public:
    explicit FailureSimulator(NetworkManager& network) : network_(network) {}

    void failLink(int a, int b);
    void restoreLink(int a, int b);

private:
    NetworkManager& network_;
};

} // namespace nprs
