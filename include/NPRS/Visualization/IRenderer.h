#pragma once

namespace nprs {

class NetworkManager;
class PacketManager;

// Abstraction the UI panels and Simulator render through, so SFML is the only
// place that actually touches sf:: types.
class IRenderer {
public:
    virtual ~IRenderer() = default;
    virtual void beginFrame() = 0;
    virtual void drawNetwork(const NetworkManager& network) = 0;
    virtual void drawPackets(const NetworkManager& network, const PacketManager& packets) = 0;
    virtual void endFrame() = 0;
};

} // namespace nprs
