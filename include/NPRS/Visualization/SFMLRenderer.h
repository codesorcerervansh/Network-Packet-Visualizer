#pragma once
#include "IRenderer.h"
#include "NodeView.h"
#include "EdgeView.h"
#include "PacketAnimator.h"
#include "../DataStructures/DynamicArray.h"
#include <SFML/Graphics.hpp>

namespace nprs {

// Concrete IRenderer backed by an sf::RenderWindow. Owns the window and font
// so main.cpp just constructs one of these and hands it to everything else.
class SFMLRenderer : public IRenderer {
public:
    SFMLRenderer(unsigned width, unsigned height, const std::string& title);

    void beginFrame() override;
    void drawNetwork(const NetworkManager& network) override;
    void drawPackets(const NetworkManager& network, const PacketManager& packets) override;
    void endFrame() override;
    void resizeView(sf::Vector2u size);
    sf::Vector2u logicalSize() const { return {1200u, 760u}; }
    void updatePackets(PacketManager& packets, float dt);

    sf::RenderWindow& window() { return window_; }
    const sf::Font& font() const { return font_; }

    void setSelectedNode(int id) { selectedNode_ = id; }
    void setHighlightPath(const DynamicArray<int>& path) { highlightPath_ = path; }

private:
    sf::RenderWindow window_;
    sf::Font font_;
    NodeView nodeView_;
    EdgeView edgeView_;
    PacketAnimator packetAnimator_;
    int selectedNode_ = -1;
    DynamicArray<int> highlightPath_;

    bool onPath(int id) const;
    bool edgeOnPath(int a, int b) const;
};

} // namespace nprs
