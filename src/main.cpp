#include "NPRS/Algorithms/Dijkstra.h"
#include "NPRS/Network/NetworkManager.h"
#include "NPRS/Network/FailureSimulator.h"
#include "NPRS/Simulation/Simulator.h"
#include "NPRS/Visualization/SFMLRenderer.h"
#include "NPRS/UI/ControlPanel.h"
#include "NPRS/UI/PerformancePanel.h"
#include "NPRS/UI/StatisticsDashboard.h"
#include <SFML/Graphics.hpp>
#include <cmath>

using namespace nprs;

static int routerAt(const NetworkManager& network, sf::Vector2f pos) {
    DynamicArray<int> ids = network.routerIds();
    for (size_t i = 0; i < ids.size(); ++i) {
        const Router& r = network.router(ids[i]);
        float dx = r.x - pos.x, dy = r.y - pos.y;
        if (dx * dx + dy * dy <= NodeView::radius * NodeView::radius * 4.f)
            return ids[i];
    }
    return -1;
}

int main() {
    Dijkstra dijkstra;
    NetworkManager network(dijkstra);
    FailureSimulator failures(network);
    Simulator simulator(network, failures);

    SFMLRenderer renderer(1200, 760, "Network Packet Routing Simulator - Dijkstra");
    ControlPanel controlPanel(network, failures);
    renderer.resizeView(renderer.window().getSize());
    PerformancePanel perfPanel;
    StatisticsDashboard statsDash;
    controlPanel.setWindowSize(renderer.logicalSize());

    const auto size = renderer.logicalSize();
    const float graphCenterX = (ControlPanel::sidebarWidth +
                                static_cast<float>(size.x) - ControlPanel::rightPanelWidth) / 2.f;
    int a = network.createRouter("R1", graphCenterX - 170.f, 220.f);
    int b = network.createRouter("R2", graphCenterX + 90.f, 310.f);
    int c = network.createRouter("R3", graphCenterX - 40.f, 470.f);
    network.connectRouters(a, b, 4.0);
    network.connectRouters(b, c, 2.0);
    network.connectRouters(a, c, 9.0);

    sf::Clock clock;
    bool hasRoute = false;

    while (renderer.window().isOpen()) {
        while (const std::optional<sf::Event> event = renderer.window().pollEvent()) {
            if (event->is<sf::Event::Closed>()) renderer.window().close();

            if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                renderer.resizeView(resized->size);
                controlPanel.setWindowSize(renderer.logicalSize());
            }

            if (const auto* text = event->getIf<sf::Event::TextEntered>())
                controlPanel.handleTextInput(text->unicode);

            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
                controlPanel.handleKey(key->code);

            if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (click->button != sf::Mouse::Button::Left) continue;

                // Convert from physical window pixels through the current
                // view. This keeps hit testing correct after resizing.
                sf::Vector2f pos = renderer.window().mapPixelToCoords(click->position);
                if (!controlPanel.handleSidebarClick(pos)) {
                    int hit = routerAt(network, pos);
                    controlPanel.handleCanvasClick(pos, hit);
                }
            }
        }

        if (controlPanel.consumeClearRoute()) {
            perfPanel.clear();
            renderer.setHighlightPath(DynamicArray<int>());
            renderer.setSelectedNode(-1);
            hasRoute = false;
        }

        if (controlPanel.consumeFindRoute()) {
            int source = controlPanel.source();
            int destination = controlPanel.destination();
            if (source != -1 && destination != -1) {
                AlgorithmResult result = dijkstra.run(network.graph(), source, destination);
                perfPanel.setResult(result);
                renderer.setHighlightPath(result.path);
                renderer.setSelectedNode(source);
                hasRoute = result.reachable;
            }
        }

        if (controlPanel.consumeSendPacket() && hasRoute)
            simulator.requestSpawn(controlPanel.source(), controlPanel.destination());

        float dt = clock.restart().asSeconds();
        simulator.tick();
        renderer.updatePackets(simulator.packetManager(), dt);

        renderer.beginFrame();
        renderer.drawNetwork(network);
        renderer.drawPackets(network, simulator.packetManager());
        controlPanel.draw(renderer.window(), renderer.font());
        const float perfX = static_cast<float>(renderer.logicalSize().x) - ControlPanel::rightPanelWidth + 14.f;
        perfPanel.draw(renderer.window(), renderer.font(), perfX, 440.f);
        statsDash.draw(renderer.window(), renderer.font(), simulator.statistics(), network);
        renderer.endFrame();
    }

    return 0;
}
