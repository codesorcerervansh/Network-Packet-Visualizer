#include "NPRS/UI/ControlPanel.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>
#include <cmath>

namespace nprs {

static sf::Color panelColor() { return sf::Color(24, 28, 36); }
static sf::Color cardColor() { return sf::Color(30, 38, 48); }
static sf::Color selectedColor() { return sf::Color(43, 79, 88); }
static sf::Color borderColor() { return sf::Color(58, 72, 88); }
static sf::Color accent() { return sf::Color(80, 190, 205); }
static sf::Color textColor() { return sf::Color(215, 222, 228); }
static sf::Color muted() { return sf::Color(135, 148, 160); }
static sf::Color success() { return sf::Color(70, 190, 135); }
static sf::Color warning() { return sf::Color(220, 175, 70); }
static sf::Color danger() { return sf::Color(205, 90, 90); }

sf::FloatRect ControlPanel::leftButton(float y) const {
    return sf::FloatRect({14.f, y}, {sidebarWidth - 28.f, 38.f});
}

sf::FloatRect ControlPanel::rightButton(float y) const {
    return sf::FloatRect({0.f, y}, {rightPanelWidth - 28.f, 40.f});
}

void ControlPanel::openAddRouter() {
    addRouterOpen_ = true;
    addLinkOpen_ = false;
    mode_ = BuildMode::None;
    pendingLinkFrom_ = -1;
    newRouterName_.clear();
    nameFocus_ = true;
    weightFocus_ = false;
    activeConnection_ = -1;
    replaceWeight_ = false;
    refreshPendingConnections();
}

void ControlPanel::closeAddRouter() {
    addRouterOpen_ = false;
    activeConnection_ = -1;
    pendingConnections_.clear();
    nameFocus_ = false;
    weightFocus_ = false;
}

void ControlPanel::openAddLink() {
    addLinkOpen_ = true;
    addRouterOpen_ = false;
    mode_ = BuildMode::LinkRouters;
    pendingLinkFrom_ = -1;
    weightText_ = "1.0";
    nameFocus_ = false;
    weightFocus_ = true;
    replaceWeight_ = true;
}

void ControlPanel::closeAddLink() {
    addLinkOpen_ = false;
    pendingLinkFrom_ = -1;
    weightFocus_ = false;
    mode_ = BuildMode::None;
}

void ControlPanel::refreshPendingConnections() {
    pendingConnections_.clear();
    DynamicArray<int> ids = network_.routerIds();
    for (size_t i = 0; i < ids.size(); ++i)
        pendingConnections_.pushBack(PendingConnection(ids[i]));
}

bool ControlPanel::isSelectedConnection(int id) const {
    for (size_t i = 0; i < pendingConnections_.size(); ++i)
        if (pendingConnections_[i].routerId == id) return pendingConnections_[i].selected;
    return false;
}

double ControlPanel::connectionWeight(int id) const {
    for (size_t i = 0; i < pendingConnections_.size(); ++i)
        if (pendingConnections_[i].routerId == id) return pendingConnections_[i].weight;
    return 1.0;
}

void ControlPanel::toggleAddConnection(int id) {
    for (size_t i = 0; i < pendingConnections_.size(); ++i) {
        if (pendingConnections_[i].routerId != id) continue;
        if (!pendingConnections_[i].selected) {
            size_t selectedCount = 0;
            for (size_t j = 0; j < pendingConnections_.size(); ++j)
                if (pendingConnections_[j].selected) ++selectedCount;
            if (selectedCount >= 2) {
                setNotice("A new router can have at most two adjacent routers.");
                return;
            }
        }
        pendingConnections_[i].selected = !pendingConnections_[i].selected;
        if (!pendingConnections_[i].selected) {
            if (activeConnection_ == id) {
                activeConnection_ = -1;
                weightFocus_ = false;
            }
            return;
        }
        activeConnection_ = id;
        std::ostringstream out;
        out << std::fixed << std::setprecision(1) << pendingConnections_[i].weight;
        weightText_ = out.str();
        weightFocus_ = true;
        nameFocus_ = false;
        replaceWeight_ = true;
        return;
    }
}

void ControlPanel::updateActiveWeight() {
    if (activeConnection_ == -1) return;
    try {
        double w = std::stod(weightText_);
        if (w <= 0.0) return;
        for (size_t i = 0; i < pendingConnections_.size(); ++i)
            if (pendingConnections_[i].routerId == activeConnection_)
                pendingConnections_[i].weight = w;
    } catch (...) {
    }
}

bool ControlPanel::nameAvailable(const std::string& name) const {
    if (name.empty()) return false;
    DynamicArray<int> ids = network_.routerIds();
    for (size_t i = 0; i < ids.size(); ++i)
        if (network_.router(ids[i]).label == name) return false;
    return true;
}

sf::Vector2f ControlPanel::nextRouterPosition() const {
    const float left = sidebarWidth + 55.f;
    const float right = static_cast<float>(windowSize_.x) - rightPanelWidth - 55.f;
    const float top = topBarHeight + 70.f;
    const float bottom = static_cast<float>(windowSize_.y) - bottomBarHeight - 55.f;

    const sf::Vector2f candidates[] = {
        {(left + right) * 0.50f, top + 70.f},
        {left + 100.f, top + 170.f},
        {right - 100.f, top + 170.f},
        {left + 100.f, bottom - 100.f},
        {right - 100.f, bottom - 100.f},
        {(left + right) * 0.50f, bottom - 55.f},
        {left + 190.f, (top + bottom) * 0.50f},
        {right - 190.f, (top + bottom) * 0.50f}
    };

    DynamicArray<int> ids = network_.routerIds();
    for (const auto& candidate : candidates) {
        bool free = true;
        for (size_t i = 0; i < ids.size(); ++i) {
            const Router& r = network_.router(ids[i]);
            const float dx = r.x - candidate.x;
            const float dy = r.y - candidate.y;
            if (dx * dx + dy * dy < 75.f * 75.f) { free = false; break; }
        }
        if (free) return candidate;
    }

    size_t n = ids.size();
    const float x = left + 70.f + static_cast<float>(n % 5) * std::max(80.f, (right - left - 140.f) / 4.f);
    const float y = top + 50.f + static_cast<float>((n / 5) % 4) * 100.f;
    return {x, y};
}

void ControlPanel::invalidateRoute() {
    source_ = destination_ = -1;
    pickingSource_ = pickingDestination_ = false;
    clearRoute_ = true;
}

void ControlPanel::createRouter() {
    updateActiveWeight();

    if (newRouterName_.empty()) {
        int n = 1;
        do {
            newRouterName_ = "R" + std::to_string(n++);
        } while (!nameAvailable(newRouterName_));
    }

    if (!nameAvailable(newRouterName_)) {
        setNotice("Router name already exists. Choose a different name.");
        return;
    }

    bool hasConnection = false;
    for (size_t i = 0; i < pendingConnections_.size(); ++i) {
        if (pendingConnections_[i].selected) {
            hasConnection = true;
            break;
        }
    }
    if (!hasConnection) {
        setNotice("Select at least one adjacent router before creating.");
        return;
    }

    for (size_t i = 0; i < pendingConnections_.size(); ++i) {
        if (!pendingConnections_[i].selected) continue;
        if (pendingConnections_[i].weight <= 0.0) {
            setNotice("Connection weights must be greater than zero.");
            return;
        }
    }

    const sf::Vector2f p = nextRouterPosition();
    const int id = network_.createRouter(newRouterName_, p.x, p.y);
    for (size_t i = 0; i < pendingConnections_.size(); ++i) {
        if (pendingConnections_[i].selected)
            network_.connectRouters(id, pendingConnections_[i].routerId, pendingConnections_[i].weight);
    }

    closeAddRouter();
    invalidateRoute();
    setNotice("Router created successfully.");
}

void ControlPanel::chooseSource(int id) {
    if (id == -1 || !network_.hasRouter(id)) return;
    source_ = id;
    destination_ = -1;
    pickingSource_ = false;
    pickingDestination_ = true;
    clearRoute_ = true;
}

void ControlPanel::chooseDestination(int id) {
    if (id == -1 || !network_.hasRouter(id) || id == source_) return;
    destination_ = id;
    pickingDestination_ = false;
    clearRoute_ = true;
}

bool ControlPanel::linkExists(int a, int b) const {
    return network_.graph().hasEdge(a, b);
}

bool ControlPanel::linkIsUp(int a, int b) const {
    if (!linkExists(a, b)) return false;
    for (auto& e : network_.graph().neighbors(a))
        if (e.to == b) return e.up;
    return false;
}

bool ControlPanel::handleSidebarClick(sf::Vector2f pos) {
    if (pos.y < topBarHeight) return true;

    if (pos.x < sidebarWidth) {
        if (addRouterOpen_) {
            // Name input
            if (sf::FloatRect({14.f, 116.f}, {sidebarWidth - 28.f, 34.f}).contains(pos)) {
                nameFocus_ = true; weightFocus_ = false; return true;
            }

            // Each connection row has its own weight field.
            DynamicArray<int> ids = network_.routerIds();
            const float rowY = 188.f;
            for (size_t i = 0; i < ids.size(); ++i) {
                const float y = rowY + static_cast<float>(i) * 48.f;
                sf::FloatRect row({14.f, y}, {sidebarWidth - 28.f, 42.f});
                if (!row.contains(pos)) continue;

                if (sf::FloatRect({14.f, y}, {150.f, 42.f}).contains(pos)) {
                    toggleAddConnection(ids[i]);
                    return true;
                }
                if (sf::FloatRect({178.f, y + 6.f}, {90.f, 30.f}).contains(pos)) {
                    if (!isSelectedConnection(ids[i])) toggleAddConnection(ids[i]);
                    activeConnection_ = ids[i];
                    std::ostringstream out;
                    out << std::fixed << std::setprecision(1) << connectionWeight(ids[i]);
                    weightText_ = out.str();
                    weightFocus_ = true;
                    nameFocus_ = false;
                    replaceWeight_ = true;
                    return true;
                }
            }

            float createY = rowY + static_cast<float>(ids.size()) * 48.f + 14.f;
            if (leftButton(createY).contains(pos)) { updateActiveWeight(); createRouter(); return true; }
            if (leftButton(createY + 46.f).contains(pos)) { closeAddRouter(); return true; }
            return true;
        }

        if (addLinkOpen_) {
            if (sf::FloatRect({14.f, 116.f}, {sidebarWidth - 28.f, 34.f}).contains(pos)) {
                weightFocus_ = true; replaceWeight_ = true; return true;
            }
            if (leftButton(220.f).contains(pos)) { closeAddLink(); return true; }
            return true;
        }

        if (leftButton(78.f).contains(pos)) { openAddRouter(); return true; }
        if (leftButton(122.f).contains(pos)) { openAddLink(); return true; }
        if (leftButton(166.f).contains(pos)) { mode_ = BuildMode::RemoveRouter; pendingLinkFrom_ = -1; return true; }
        if (leftButton(210.f).contains(pos)) { mode_ = BuildMode::RemoveLink; pendingLinkFrom_ = -1; return true; }
        if (leftButton(254.f).contains(pos)) { mode_ = BuildMode::FailLink; pendingLinkFrom_ = -1; return true; }
        return true;
    }

    const float rightX = static_cast<float>(windowSize_.x) - rightPanelWidth;
    if (pos.x >= rightX) {
        sf::Vector2f local(pos.x - rightX, pos.y);
        if (rightButton(106.f).contains(local)) { pickingSource_ = true; pickingDestination_ = false; return true; }
        if (rightButton(166.f).contains(local)) { pickingDestination_ = true; pickingSource_ = false; return true; }
        if (rightButton(226.f).contains(local)) {
            if (source_ != -1 && destination_ != -1) findRoute_ = true;
            else setNotice("Choose a source and destination first.");
            return true;
        }
        if (rightButton(272.f).contains(local)) {
            if (source_ != -1 && destination_ != -1) sendPacket_ = true;
            else setNotice("Choose a source and destination first.");
            return true;
        }
        if (rightButton(318.f).contains(local)) { clearRoute_ = true; source_ = destination_ = -1; pickingSource_ = pickingDestination_ = false; return true; }
        return true;
    }

    return false;
}

void ControlPanel::handleCanvasClick(sf::Vector2f pos, int hitRouterId) {
    if (addRouterOpen_) return;

    if (pickingSource_) { chooseSource(hitRouterId); return; }
    if (pickingDestination_) { chooseDestination(hitRouterId); return; }

    if (addLinkOpen_ || mode_ == BuildMode::LinkRouters) {
        if (hitRouterId == -1) return;
        if (pendingLinkFrom_ == -1) {
            pendingLinkFrom_ = hitRouterId;
            return;
        }
        if (pendingLinkFrom_ == hitRouterId) return;
        try {
            const double weight = std::stod(weightText_);
            if (weight <= 0.0) {
                setNotice("Link weight must be greater than zero.");
                return;
            }
            if (linkExists(pendingLinkFrom_, hitRouterId)) {
                network_.setLinkWeight(pendingLinkFrom_, hitRouterId, weight);
                setNotice("Existing link weight updated.");
            } else {
                network_.connectRouters(pendingLinkFrom_, hitRouterId, weight);
                setNotice("Link created successfully.");
            }
            invalidateRoute();
            pendingLinkFrom_ = -1;
            closeAddLink();
        } catch (...) {
            setNotice("Enter a valid positive link weight.");
        }
        return;
    }

    switch (mode_) {
        case BuildMode::RemoveRouter:
            if (hitRouterId != -1) {
                network_.deleteRouter(hitRouterId);
                setNotice("Router deleted.");
                if (source_ == hitRouterId || destination_ == hitRouterId) clearRouteSelection();
                invalidateRoute();
            }
            mode_ = BuildMode::None;
            break;

        case BuildMode::RemoveLink:
            if (hitRouterId == -1) break;
            if (pendingLinkFrom_ == -1) pendingLinkFrom_ = hitRouterId;
            else if (pendingLinkFrom_ != hitRouterId) {
                if (linkExists(pendingLinkFrom_, hitRouterId)) {
                    network_.disconnectRouters(pendingLinkFrom_, hitRouterId);
                    setNotice("Link removed.");
                }
                pendingLinkFrom_ = -1;
                invalidateRoute();
                mode_ = BuildMode::None;
            }
            break;

        case BuildMode::FailLink:
            if (hitRouterId == -1) break;
            if (pendingLinkFrom_ == -1) pendingLinkFrom_ = hitRouterId;
            else if (pendingLinkFrom_ != hitRouterId) {
                if (linkExists(pendingLinkFrom_, hitRouterId)) {
                    if (linkIsUp(pendingLinkFrom_, hitRouterId))
                        failures_.failLink(pendingLinkFrom_, hitRouterId);
                    else
                        failures_.restoreLink(pendingLinkFrom_, hitRouterId);
                    setNotice(linkIsUp(pendingLinkFrom_, hitRouterId) ? "Link restored." : "Link disabled.");
                }
                pendingLinkFrom_ = -1;
                invalidateRoute();
                mode_ = BuildMode::None;
            }
            break;

        case BuildMode::PlaceRouter:
            if (hitRouterId == -1) {
                network_.createRouter("", pos.x, pos.y);
                invalidateRoute();
                setNotice("Router created successfully.");
            }
            mode_ = BuildMode::None;
            break;
        case BuildMode::None:
        default:
            break;
    }
}

void ControlPanel::handleTextInput(char32_t unicode) {
    if (!addRouterOpen_ && !addLinkOpen_) return;

    if (unicode == 8) {
        if (nameFocus_ && !newRouterName_.empty()) newRouterName_.pop_back();
        else if (weightFocus_ && !weightText_.empty()) weightText_.pop_back();
        if (weightFocus_) updateActiveWeight();
        return;
    }
    if (unicode < 32 || unicode > 126) return;
    const char c = static_cast<char>(unicode);

    if (nameFocus_) {
        if (std::isalnum(static_cast<unsigned char>(c)) && newRouterName_.size() < 10)
            newRouterName_ += c;
    } else if (weightFocus_) {
        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
            if (replaceWeight_) { weightText_.clear(); replaceWeight_ = false; }
            if (weightText_.size() < 8) { weightText_ += c; updateActiveWeight(); }
        }
    }
}

void ControlPanel::handleKey(sf::Keyboard::Key key) {
    if (addRouterOpen_) {
        if (key == sf::Keyboard::Key::Escape) closeAddRouter();
        else if (key == sf::Keyboard::Key::Enter) { updateActiveWeight(); createRouter(); }
        return;
    }
    if (addLinkOpen_) {
        if (key == sf::Keyboard::Key::Escape) closeAddLink();
        return;
    }

    switch (key) {
        case sf::Keyboard::Key::Num1: mode_ = BuildMode::PlaceRouter; break;
        case sf::Keyboard::Key::Num2: openAddLink(); break;
        case sf::Keyboard::Key::Num3: mode_ = BuildMode::RemoveRouter; break;
        case sf::Keyboard::Key::Num4: mode_ = BuildMode::RemoveLink; break;
        case sf::Keyboard::Key::Num5: mode_ = BuildMode::FailLink; break;
        case sf::Keyboard::Key::R: source_ = destination_ = -1; pickingSource_ = pickingDestination_ = false; clearRoute_ = true; break;
        default: break;
    }
}

void ControlPanel::draw(sf::RenderTarget& target, const sf::Font& font) const {
    const float width = static_cast<float>(windowSize_.x);
    const float height = static_cast<float>(windowSize_.y);
    const float rightX = width - rightPanelWidth;

    sf::RectangleShape top({width, topBarHeight});
    top.setFillColor(sf::Color(31, 34, 42));
    target.draw(top);

    sf::RectangleShape left({sidebarWidth, height - topBarHeight - bottomBarHeight});
    left.setPosition({0.f, topBarHeight});
    left.setFillColor(panelColor());
    target.draw(left);

    sf::RectangleShape right({rightPanelWidth, height - topBarHeight - bottomBarHeight});
    right.setPosition({rightX, topBarHeight});
    right.setFillColor(panelColor());
    target.draw(right);

    sf::Text title(font, "NETWORK PACKET ROUTING SIMULATOR", 18);
    title.setFillColor(textColor());
    title.setPosition({18.f, 18.f});
    target.draw(title);

    sf::Text algo(font, "DIJKSTRA", 12);
    algo.setFillColor(accent());
    algo.setPosition({width - 92.f, 21.f});
    target.draw(algo);

    auto drawButton = [&](sf::FloatRect r, const std::string& label, bool active = false) {
        sf::RectangleShape b(r.size);
        b.setPosition(r.position);
        b.setFillColor(active ? selectedColor() : cardColor());
        b.setOutlineThickness(1.f);
        b.setOutlineColor(active ? accent() : borderColor());
        target.draw(b);
        sf::Text t(font, label, 12);
        t.setFillColor(textColor());
        t.setPosition({r.position.x + 11.f, r.position.y + 10.f});
        target.draw(t);
    };

    if (!addRouterOpen_ && !addLinkOpen_) {
        sf::Text h(font, "NETWORK", 12); h.setFillColor(accent()); h.setPosition({14.f, 72.f}); target.draw(h);
        drawButton(leftButton(88.f), "+  Add Router");
        drawButton(leftButton(132.f), "+  Add Link", mode_ == BuildMode::LinkRouters);
        drawButton(leftButton(176.f), "Delete Router", mode_ == BuildMode::RemoveRouter);
        drawButton(leftButton(220.f), "Remove Link", mode_ == BuildMode::RemoveLink);
        drawButton(leftButton(264.f), "Toggle Link", mode_ == BuildMode::FailLink);

        sf::Text rh(font, "ROUTERS", 12); rh.setFillColor(accent()); rh.setPosition({14.f, 318.f}); target.draw(rh);
        DynamicArray<int> ids = network_.routerIds();
        float y = 344.f;
        for (size_t i = 0; i < ids.size() && y < height - 210.f; ++i, y += 25.f) {
            const Router& r = network_.router(ids[i]);
            sf::Text t(font, r.label, 12); t.setFillColor(textColor()); t.setPosition({18.f, y}); target.draw(t);
        }

        sf::Text ch(font, "CONNECTIONS", 12); ch.setFillColor(accent()); ch.setPosition({14.f, y + 8.f}); target.draw(ch);
        y += 32.f;
        for (size_t i = 0; i < ids.size() && y < height - 55.f; ++i) {
            for (auto& e : network_.graph().neighbors(ids[i])) {
                if (e.to < ids[i]) continue;
                std::ostringstream s;
                s << network_.router(ids[i]).label << " - " << network_.router(e.to).label
                  << "   " << std::fixed << std::setprecision(1) << e.weight;
                sf::Text t(font, s.str(), 10);
                t.setFillColor(e.up ? textColor() : danger());
                t.setPosition({14.f, y}); target.draw(t); y += 20.f;
                if (y >= height - 55.f) break;
            }
        }

        std::string hint = mode_ == BuildMode::RemoveRouter ? "Click one router to delete it."
                          : mode_ == BuildMode::RemoveLink ? "Click two routers to remove the link."
                          : mode_ == BuildMode::FailLink ? "Click two routers to disable/restore the link."
                          : "Add, remove, or change the network here.";
        sf::Text ht(font, hint, 9); ht.setFillColor(muted()); ht.setPosition({14.f, height - 58.f}); target.draw(ht);
    }

    if (addRouterOpen_) {
        sf::Text h(font, "ADD ROUTER", 13); h.setFillColor(accent()); h.setPosition({14.f, 72.f}); target.draw(h);
        sf::Text sub(font, "Choose 1 link minimum; a 2nd link is optional (max 2).", 9); sub.setFillColor(muted()); sub.setPosition({14.f, 92.f}); target.draw(sub);

        sf::RectangleShape nameBox({sidebarWidth - 28.f, 34.f});
        nameBox.setPosition({14.f, 116.f}); nameBox.setFillColor(cardColor()); nameBox.setOutlineThickness(1.f); nameBox.setOutlineColor(nameFocus_ ? accent() : borderColor()); target.draw(nameBox);
        sf::Text nl(font, "Router name", 9); nl.setFillColor(muted()); nl.setPosition({18.f, 103.f}); target.draw(nl);
        sf::Text nv(font, newRouterName_.empty() ? "Auto (next R number)" : newRouterName_, 12); nv.setFillColor(newRouterName_.empty() ? muted() : textColor()); nv.setPosition({22.f, 126.f}); target.draw(nv);

        sf::Text ah(font, "ADJACENT ROUTERS", 10); ah.setFillColor(accent()); ah.setPosition({14.f, 168.f}); target.draw(ah);
        sf::Text tip(font, "1 required  |  2nd optional  |  max 2", 9); tip.setFillColor(muted()); tip.setPosition({160.f, 168.f}); target.draw(tip);

        DynamicArray<int> ids = network_.routerIds();
        const float rowY = 188.f;
        for (size_t i = 0; i < ids.size(); ++i) {
            const float y = rowY + static_cast<float>(i) * 48.f;
            const bool selected = isSelectedConnection(ids[i]);
            sf::RectangleShape row({sidebarWidth - 28.f, 42.f});
            row.setPosition({14.f, y}); row.setFillColor(selected ? selectedColor() : cardColor());
            row.setOutlineThickness(1.f); row.setOutlineColor(selected ? accent() : borderColor()); target.draw(row);

            sf::Text check(font, selected ? "[x]" : "[ ]", 11); check.setFillColor(selected ? success() : muted()); check.setPosition({22.f, y + 12.f}); target.draw(check);
            sf::Text rn(font, network_.router(ids[i]).label, 11); rn.setFillColor(textColor()); rn.setPosition({54.f, y + 12.f}); target.draw(rn);

            sf::RectangleShape wb({90.f, 30.f});
            wb.setPosition({178.f, y + 6.f}); wb.setFillColor(sf::Color(25, 32, 40));
            wb.setOutlineThickness(1.f); wb.setOutlineColor(activeConnection_ == ids[i] && weightFocus_ ? accent() : borderColor()); target.draw(wb);
            std::ostringstream ws; ws << std::fixed << std::setprecision(1) << connectionWeight(ids[i]);
            sf::Text wt(font, ws.str(), 11); wt.setFillColor(selected ? textColor() : muted()); wt.setPosition({188.f, y + 12.f}); target.draw(wt);
        }

        const float createY = rowY + static_cast<float>(ids.size()) * 48.f + 14.f;
        drawButton(leftButton(createY), "Create Router", true);
        drawButton(leftButton(createY + 46.f), "Cancel");
        sf::Text esc(font, "Enter = create   Esc = cancel", 9); esc.setFillColor(muted()); esc.setPosition({14.f, createY + 92.f}); target.draw(esc);
    }

    if (addLinkOpen_) {
        sf::Text h(font, "ADD LINK", 13); h.setFillColor(accent()); h.setPosition({14.f, 72.f}); target.draw(h);
        sf::Text s1(font, "1. Set the weight", 10); s1.setFillColor(textColor()); s1.setPosition({14.f, 96.f}); target.draw(s1);
        sf::RectangleShape wb({sidebarWidth - 28.f, 34.f});
        wb.setPosition({14.f, 116.f}); wb.setFillColor(cardColor()); wb.setOutlineThickness(1.f); wb.setOutlineColor(weightFocus_ ? accent() : borderColor()); target.draw(wb);
        sf::Text wt(font, weightText_, 12); wt.setFillColor(textColor()); wt.setPosition({22.f, 126.f}); target.draw(wt);
        sf::Text s2(font, "2. Click the first router, then the second", 10); s2.setFillColor(textColor()); s2.setPosition({14.f, 164.f}); target.draw(s2);
        sf::Text sel(font, pendingLinkFrom_ == -1 ? "No router selected" : "First router selected: " + network_.router(pendingLinkFrom_).label, 9); sel.setFillColor(pendingLinkFrom_ == -1 ? muted() : warning()); sel.setPosition({14.f, 188.f}); target.draw(sel);
        drawButton(leftButton(220.f), "Cancel");
    }

    // Right route analysis
    sf::Text rh(font, "ROUTE ANALYSIS", 13); rh.setFillColor(accent()); rh.setPosition({rightX + 14.f, 72.f}); target.draw(rh);
    sf::Text instruction(font, "Choose two routers, then run Dijkstra.", 9); instruction.setFillColor(muted()); instruction.setPosition({rightX + 14.f, 92.f}); target.draw(instruction);

    const std::string sourceLabel = source_ == -1 ? "Select Source" : "Source: " + network_.router(source_).label;
    const std::string destLabel = destination_ == -1 ? "Select Destination" : "Destination: " + network_.router(destination_).label;
    drawButton(sf::FloatRect({rightX, 106.f}, {rightPanelWidth - 28.f, 40.f}), sourceLabel, pickingSource_ || source_ != -1);
    drawButton(sf::FloatRect({rightX, 166.f}, {rightPanelWidth - 28.f, 40.f}), destLabel, pickingDestination_ || destination_ != -1);
    drawButton(sf::FloatRect({rightX, 226.f}, {rightPanelWidth - 28.f, 40.f}), "Find Shortest Path", false);
    drawButton(sf::FloatRect({rightX, 272.f}, {rightPanelWidth - 28.f, 40.f}), "Send Packet", source_ != -1 && destination_ != -1);
    drawButton(sf::FloatRect({rightX, 318.f}, {rightPanelWidth - 28.f, 40.f}), "Clear Route", false);

    if (pickingSource_ || pickingDestination_) {
        sf::Text help(font, pickingSource_ ? "Now click a router in the graph for SOURCE."
                          : "Now click a router in the graph for DESTINATION.", 9);
        help.setFillColor(warning());
        help.setPosition({rightX + 14.f, 368.f}); target.draw(help);
    }

    if (!notice_.empty()) {
        sf::Text note(font, notice_, 9);
        note.setFillColor(success());
        note.setPosition({rightX + 14.f, 392.f});
        target.draw(note);
    }

    if (pendingLinkFrom_ != -1 && (mode_ == BuildMode::RemoveLink || mode_ == BuildMode::FailLink)) {
        sf::Text linkHint(font, "First router: " + network_.router(pendingLinkFrom_).label + "  |  choose second", 9);
        linkHint.setFillColor(warning()); linkHint.setPosition({rightX + 14.f, 370.f}); target.draw(linkHint);
    }
}

} // namespace nprs
