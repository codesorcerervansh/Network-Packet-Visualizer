#pragma once
#include "../DataStructures/Queue.h"

namespace nprs {

enum class EventType { SpawnPacket, AdvancePackets, LinkFailure, LinkRestore };

struct SimEvent {
    EventType type;
    int a = -1, b = -1; // meaning depends on type: router ids or link endpoints
};

// FIFO event queue the Simulator drains once per frame/tick. Kept separate
// from Simulator itself so scheduling policy can change without touching the
// main loop.
class EventScheduler {
public:
    void schedule(const SimEvent& e) { queue_.push(e); }
    bool hasNext() const { return !queue_.empty(); }
    SimEvent next() { return queue_.pop(); }

private:
    Queue<SimEvent> queue_;
};

} // namespace nprs
