#pragma once
#include <SFML/Graphics.hpp>
#include "../Packet/Packet.h"
#include "../Network/NetworkManager.h"

namespace nprs {

// Draws in-transit packets as small dots interpolated along their current
// hop using Packet::progress, and owns advancing that progress each frame.
class PacketAnimator {
public:
    void step(DynamicArray<Packet>& packets, float dt);
    void draw(sf::RenderTarget& target, const NetworkManager& network,
              const DynamicArray<Packet>& packets) const;

    float speed = 1.2f; // hops per second
};

} // namespace nprs
