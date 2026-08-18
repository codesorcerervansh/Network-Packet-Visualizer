#include "NPRS/UI/StatisticsDashboard.h"
#include <sstream>

namespace nprs {

void StatisticsDashboard::draw(sf::RenderTarget& target, const sf::Font& font,
                               const Statistics& stats, const NetworkManager& network) const {
    const float h = 38.f;
    constexpr float logicalHeight = 760.f;
    constexpr float logicalWidth = 1200.f;
    const float y = logicalHeight - h;
    sf::RectangleShape bar(sf::Vector2f(logicalWidth, h));
    bar.setPosition({0.f, y});
    bar.setFillColor(sf::Color(31, 34, 42));
    bar.setOutlineThickness(1.f);
    bar.setOutlineColor(sf::Color(55, 65, 76));
    target.draw(bar);

    size_t links = 0;
    DynamicArray<int> ids = network.routerIds();
    for (size_t i = 0; i < ids.size(); ++i)
        for (auto& e : network.graph().neighbors(ids[i]))
            if (e.to > ids[i]) ++links;

    std::ostringstream out;
    out << "Nodes: " << ids.size()
        << "    Links: " << links
        << "    Delivered: " << stats.delivered()
        << "    Dropped: " << stats.dropped()
        << "    In transit: " << stats.inTransit();

    sf::Text text(font, out.str(), 11);
    text.setFillColor(sf::Color(190, 200, 208));
    text.setPosition({16.f, y + 12.f});
    target.draw(text);
}

} // namespace nprs
