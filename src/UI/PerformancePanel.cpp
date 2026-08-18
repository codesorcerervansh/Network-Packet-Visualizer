#include "NPRS/UI/PerformancePanel.h"
#include <sstream>

namespace nprs {

void PerformancePanel::draw(sf::RenderTarget& target, const sf::Font& font, float x, float y) const {
    sf::RectangleShape box(sf::Vector2f(220.f, 112.f));
    box.setPosition({x, y});
    box.setFillColor(sf::Color(24, 28, 36));
    box.setOutlineThickness(1.f);
    box.setOutlineColor(sf::Color(60, 75, 90));
    target.draw(box);

    sf::Text title(font, "PERFORMANCE (Dijkstra)", 13);
    title.setFillColor(sf::Color(150, 220, 230));
    title.setPosition({x + 10.f, y + 8.f});
    target.draw(title);

    if (!hasResult_) {
        sf::Text none(font, "run a route to see metrics", 12);
        none.setFillColor(sf::Color(120, 130, 140));
        none.setPosition({x + 10.f, y + 34.f});
        target.draw(none);
        return;
    }

    std::ostringstream oss;
    oss << (last_.reachable ? "reachable: yes\n" : "reachable: NO\n")
        << "path cost: " << std::fixed << std::setprecision(2) << last_.totalCost << "\n"
        << "path nodes: " << last_.path.size() << "\n"
        << "nodes processed: " << last_.visitOrder.size();

    sf::Text body(font, oss.str(), 12);
    body.setFillColor(sf::Color(210, 220, 225));
    body.setPosition({x + 10.f, y + 32.f});
    target.draw(body);
}

} // namespace nprs
