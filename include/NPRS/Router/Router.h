#pragma once
#include <string>

namespace nprs {

struct Router {
    int id;
    std::string label;
    float x = 0.f, y = 0.f; // canvas position, set by ControlPanel on placement

    Router(int id_ = -1, const std::string& label_ = "") : id(id_), label(label_) {}
};

} // namespace nprs
