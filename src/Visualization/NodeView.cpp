#include "NPRS/Visualization/NodeView.h"

namespace nprs {

void NodeView::draw(sf::RenderTarget& target, const Router& router, const sf::Font& font,
                     bool selected, bool onPath) const {
    sf::CircleShape circle(radius);
    circle.setOrigin({radius, radius});
    circle.setPosition({router.x, router.y});
    circle.setOutlineThickness(2.f);

    if (onPath) circle.setFillColor(sf::Color(40, 200, 130));
    else if (selected) circle.setFillColor(sf::Color(230, 180, 40));
    else circle.setFillColor(sf::Color(35, 45, 60));
    circle.setOutlineColor(sf::Color(90, 210, 220));
    target.draw(circle);

    sf::Text label(font, router.label, 14);
    label.setFillColor(sf::Color(220, 230, 235));
    sf::FloatRect bounds = label.getLocalBounds();
    label.setOrigin({bounds.size.x / 2.f, bounds.size.y / 2.f + bounds.position.y});
    label.setPosition({router.x, router.y});
    target.draw(label);
}

} // namespace nprs
