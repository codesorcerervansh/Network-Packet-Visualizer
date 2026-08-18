#include "NPRS/Visualization/SFMLRenderer.h"
#include "NPRS/Network/NetworkManager.h"
#include "NPRS/Packet/PacketManager.h"
#include <iostream>
#include <algorithm>

namespace nprs {

SFMLRenderer::SFMLRenderer(unsigned width, unsigned height, const std::string& title)
    : window_(sf::VideoMode({width, height}), title) {
    window_.setFramerateLimit(60);
    // Dashboard look wants a monospace font; degrade gracefully to SFML's
    // built-in glyph-less text rather than crashing if it isn't present -
    // drop a .ttf (e.g. a mono face) into assets/fonts/ to get labels.
    if (!font_.openFromFile("assets/fonts/mono.ttf"))
        std::cerr << "[SFMLRenderer] warning: assets/fonts/mono.ttf not found, labels will be blank\n";
}

void SFMLRenderer::resizeView(sf::Vector2u size) {
    if (size.x == 0 || size.y == 0) return;

    constexpr float logicalW = 1200.f;
    constexpr float logicalH = 760.f;
    const float scale = std::min(static_cast<float>(size.x) / logicalW,
                                 static_cast<float>(size.y) / logicalH);
    const float viewportW = logicalW * scale;
    const float viewportH = logicalH * scale;
    const float left = (static_cast<float>(size.x) - viewportW) / 2.f;
    const float top = (static_cast<float>(size.y) - viewportH) / 2.f;

    sf::View view(sf::FloatRect({0.f, 0.f}, {logicalW, logicalH}));
    view.setViewport(sf::FloatRect(
        {left / static_cast<float>(size.x),
         top / static_cast<float>(size.y)},
        {viewportW / static_cast<float>(size.x),
         viewportH / static_cast<float>(size.y)}
    ));
    window_.setView(view);
}

void SFMLRenderer::updatePackets(PacketManager& packets, float dt) {
    packetAnimator_.step(packets.packets(), dt);
}

void SFMLRenderer::beginFrame() {
    window_.clear(sf::Color(18, 22, 28));
}

bool SFMLRenderer::onPath(int id) const {
    for (size_t i = 0; i < highlightPath_.size(); ++i) if (highlightPath_[i] == id) return true;
    return false;
}

bool SFMLRenderer::edgeOnPath(int a, int b) const {
    for (size_t i = 0; i + 1 < highlightPath_.size(); ++i) {
        if ((highlightPath_[i] == a && highlightPath_[i + 1] == b) ||
            (highlightPath_[i] == b && highlightPath_[i + 1] == a))
            return true;
    }
    return false;
}

void SFMLRenderer::drawNetwork(const NetworkManager& network) {
    DynamicArray<int> ids = network.routerIds();

    // edges first, drawn once per undirected pair
    for (size_t i = 0; i < ids.size(); ++i) {
        for (auto& edge : network.graph().neighbors(ids[i])) {
            if (edge.to < ids[i]) continue; // avoid drawing each link twice
            const Router& a = network.router(ids[i]);
            const Router& b = network.router(edge.to);
            edgeView_.draw(window_, {a.x, a.y}, {b.x, b.y}, edge.weight, edge.up,
                            edgeOnPath(ids[i], edge.to), font_);
        }
    }
    for (size_t i = 0; i < ids.size(); ++i) {
        const Router& r = network.router(ids[i]);
        nodeView_.draw(window_, r, font_, ids[i] == selectedNode_, onPath(ids[i]));
    }
}

void SFMLRenderer::drawPackets(const NetworkManager& network, const PacketManager& packets) {
    packetAnimator_.draw(window_, network, packets.packets());
}

void SFMLRenderer::endFrame() {
    window_.display();
}

} // namespace nprs
