#pragma once
#include "../DataStructures/DynamicArray.h"

namespace nprs {

enum class PacketStatus { InTransit, Delivered, Dropped };

struct Packet {
    int id;
    int source;
    int destination;
    DynamicArray<int> route;   // full hop path, filled in by PacketManager
    size_t hopIndex = 0;       // current position along route
    PacketStatus status = PacketStatus::InTransit;
    float progress = 0.f;      // 0..1 along the current hop, driven by PacketAnimator

    Packet() : id(-1), source(-1), destination(-1) {}
    Packet(int id_, int src, int dst) : id(id_), source(src), destination(dst) {}
};

} // namespace nprs
