#include "NPRS/Visualization/EdgeView.h"
#include <cmath>
#include <sstream>
#include <iomanip>

namespace nprs {

void EdgeView::draw(sf::RenderTarget& target, sf::Vector2f from, sf::Vector2f to,
                     double weight, bool up, bool onPath, const sf::Font& font) const {
    sf::Color color = !up ? sf::Color(200, 60, 60)
                     : onPath ? sf::Color(40, 200, 130)
                              : sf::Color(70, 90, 110);

    if (!up) {
        // dashed line: short segments with gaps
        sf::Vector2f dir = to - from;
        float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
        if (len > 0.f) {
            sf::Vector2f step = dir / len * 10.f;
            for (float t = 0.f; t < len; t += 20.f) {
                sf::Vector2f a = from + dir / len * t;
                sf::Vector2f b = a + step;
                sf::Vertex seg[] = { sf::Vertex{a, color}, sf::Vertex{b, color} };
                target.draw(seg, 2, sf::PrimitiveType::Lines);
            }
        }
    } else {
        sf::Vertex line[] = { sf::Vertex{from, color}, sf::Vertex{to, color} };
        target.draw(line, 2, sf::PrimitiveType::Lines);
    }

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1) << weight;
    sf::Text label(font, oss.str(), 12);
    label.setFillColor(sf::Color(160, 175, 185));
    label.setPosition({(from.x + to.x) / 2.f, (from.y + to.y) / 2.f});
    target.draw(label);
}

} // namespace nprs
