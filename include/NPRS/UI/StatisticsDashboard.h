#pragma once
#include <SFML/Graphics.hpp>
#include "../Simulation/Statistics.h"
#include "../Network/NetworkManager.h"

namespace nprs {

class StatisticsDashboard {
public:
    void draw(sf::RenderTarget& target, const sf::Font& font,
              const Statistics& stats, const NetworkManager& network) const;
};

} // namespace nprs
