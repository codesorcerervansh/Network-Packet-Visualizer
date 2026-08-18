#pragma once
#include "Edge.h"
#include "../DataStructures/HashMap.h"
#include "../DataStructures/LinkedList.h"

namespace nprs {

// Just names the storage shape Graph is built on: router id -> chain of
// outgoing edges. Kept as its own type so Graph.h reads clearly and the
// storage choice can change later without touching Graph's public API.
using AdjacencyList = HashMap<int, LinkedList<Edge>>;

} // namespace nprs
