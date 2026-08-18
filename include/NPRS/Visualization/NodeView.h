#pragma once
#include <SFML/Graphics.hpp>
#include "../Router/Router.h"

namespace nprs {

// Draws one router as a labeled circle. Highlight flags let ControlPanel show
// "selected as link endpoint" / PerformancePanel show "on the current path".
class NodeView {
public:
    void draw(sf::RenderTarget& target, const Router& router, const sf::Font& font,
              bool selected, bool onPath) const;

    static constexpr float radius = 22.f;
};

} // namespace nprs
