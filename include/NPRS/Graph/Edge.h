#pragma once

namespace nprs {

// One directed connection in the adjacency list. Links are added as a pair
// of Edges (both directions) so the graph behaves as undirected, matching
// how the network builder treats router links.
struct Edge {
    int to;
    double weight;
    bool up; // false while the link is failed

    Edge(int t = -1, double w = 0.0) : to(t), weight(w), up(true) {}
};

} // namespace nprs
