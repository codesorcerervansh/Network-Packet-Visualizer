#pragma once
#include <SFML/Graphics.hpp>

namespace nprs {

// Draws one link as a line plus its weight label. Failed links render dashed
// red instead of the normal solid cyan.
class EdgeView {
public:
    void draw(sf::RenderTarget& target, sf::Vector2f from, sf::Vector2f to,
              double weight, bool up, bool onPath, const sf::Font& font) const;
};

} // namespace nprs
