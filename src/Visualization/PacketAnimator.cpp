#include "NPRS/Visualization/PacketAnimator.h"

namespace nprs {

void PacketAnimator::step(DynamicArray<Packet>& packets, float dt) {
    for (size_t i = 0; i < packets.size(); ++i) {
        if (packets[i].status != PacketStatus::InTransit) continue;
        packets[i].progress += speed * dt;
        if (packets[i].progress >= 1.f) {
            packets[i].progress = 0.f;
            if (packets[i].hopIndex + 1 >= packets[i].route.size())
                packets[i].status = PacketStatus::Delivered;
            else {
                ++packets[i].hopIndex;
                if (packets[i].route[packets[i].hopIndex] == packets[i].destination)
                    packets[i].status = PacketStatus::Delivered;
            }
        }
    }
}

void PacketAnimator::draw(sf::RenderTarget& target, const NetworkManager& network,
                           const DynamicArray<Packet>& packets) const {
    for (size_t i = 0; i < packets.size(); ++i) {
        const Packet& p = packets[i];
        if (p.status != PacketStatus::InTransit) continue;
        if (p.hopIndex + 1 >= p.route.size()) continue;
        int fromId = p.route[p.hopIndex];
        int toId = p.route[p.hopIndex + 1];
        if (!network.hasRouter(fromId) || !network.hasRouter(toId)) continue;
        const Router& a = network.router(fromId);
        const Router& b = network.router(toId);
        float x = a.x + (b.x - a.x) * p.progress;
        float y = a.y + (b.y - a.y) * p.progress;

        sf::CircleShape dot(5.f);
        dot.setOrigin({5.f, 5.f});
        dot.setPosition({x, y});
        dot.setFillColor(sf::Color(250, 210, 60));
        target.draw(dot);
    }
}

} // namespace nprs
