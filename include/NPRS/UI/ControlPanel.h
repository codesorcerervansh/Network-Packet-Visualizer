#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "../Network/NetworkManager.h"
#include "../Network/FailureSimulator.h"
#include "../DataStructures/DynamicArray.h"

namespace nprs {

enum class BuildMode { None, PlaceRouter, LinkRouters, RemoveRouter, RemoveLink, FailLink };

class ControlPanel {
public:
    ControlPanel(NetworkManager& network, FailureSimulator& failures)
        : network_(network), failures_(failures) {}

    void draw(sf::RenderTarget& target, const sf::Font& font) const;
    bool handleSidebarClick(sf::Vector2f pos);
    void handleCanvasClick(sf::Vector2f pos, int hitRouterId);
    void handleTextInput(char32_t unicode);
    void handleKey(sf::Keyboard::Key key);
    void setWindowSize(sf::Vector2u size) { windowSize_ = size; }

    void setMode(BuildMode m) { mode_ = m; pendingLinkFrom_ = -1; }
    BuildMode mode() const { return mode_; }

    int firstSelected() const { return pendingLinkFrom_; }

    bool consumeFindRoute() { bool v = findRoute_; findRoute_ = false; return v; }
    bool consumeSendPacket() { bool v = sendPacket_; sendPacket_ = false; return v; }
    bool consumeClearRoute() { bool v = clearRoute_; clearRoute_ = false; return v; }

    int source() const { return source_; }
    int destination() const { return destination_; }
    void setRouteSelection(int source, int destination) { source_ = source; destination_ = destination; }

    bool addRouterOpen() const { return addRouterOpen_; }
    void clearRouteSelection() { source_ = destination_ = -1; pickingSource_ = pickingDestination_ = false; }

    static constexpr float sidebarWidth = 290.f;
    static constexpr float rightPanelWidth = 300.f;
    static constexpr float topBarHeight = 58.f;
    static constexpr float bottomBarHeight = 42.f;

private:
    struct PendingConnection {
        int routerId;
        double weight;
        bool selected;
        PendingConnection(int id = -1) : routerId(id), weight(1.0), selected(false) {}
    };

    NetworkManager& network_;
    FailureSimulator& failures_;
    BuildMode mode_ = BuildMode::None;
    int pendingLinkFrom_ = -1;
    double pendingWeight_ = 1.0;

    int source_ = -1;
    int destination_ = -1;
    bool pickingSource_ = false;
    bool pickingDestination_ = false;
    bool findRoute_ = false;
    bool sendPacket_ = false;
    bool clearRoute_ = false;

    bool addRouterOpen_ = false;
    bool addLinkOpen_ = false;
    bool nameFocus_ = true;
    bool weightFocus_ = false;
    std::string newRouterName_;
    std::string weightText_ = "1.0";
    int activeConnection_ = -1;
    bool replaceWeight_ = false;
    DynamicArray<PendingConnection> pendingConnections_;
    sf::Vector2u windowSize_{1200, 760};
    std::string notice_;

    sf::FloatRect leftButton(float y) const;
    sf::FloatRect rightButton(float y) const;
    bool pointIn(const sf::FloatRect& r, sf::Vector2f p) const { return r.contains(p); }

    void openAddRouter();
    void closeAddRouter();
    void openAddLink();
    void closeAddLink();
    void refreshPendingConnections();
    void toggleAddConnection(int id);
    void updateActiveWeight();
    void createRouter();
    void chooseSource(int id);
    void chooseDestination(int id);
    bool isSelectedConnection(int id) const;
    double connectionWeight(int id) const;
    bool linkIsUp(int a, int b) const;
    bool linkExists(int a, int b) const;
    bool nameAvailable(const std::string& name) const;
    sf::Vector2f nextRouterPosition() const;
    void setNotice(const std::string& text) { notice_ = text; }
    void invalidateRoute();
};

} // namespace nprs
