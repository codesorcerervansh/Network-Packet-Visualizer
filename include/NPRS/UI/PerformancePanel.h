#pragma once
#include <SFML/Graphics.hpp>
#include "../Algorithms/AlgorithmResult.h"

namespace nprs {

// Single-run Dijkstra result readout.
class PerformancePanel {
public:
    void setResult(const AlgorithmResult& result) { last_ = result; hasResult_ = true; }
    void clear() { hasResult_ = false; }
    void draw(sf::RenderTarget& target, const sf::Font& font, float x, float y) const;

private:
    AlgorithmResult last_;
    bool hasResult_ = false;
};

} // namespace nprs
