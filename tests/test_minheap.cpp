// Plain assert-based tests, no external framework: the whole suite is a
// handful of quick sanity checks, and pulling in Catch2 would cost more
// build time than it saves for a project this size.
#include "NPRS/DataStructures/MinHeap.h"
#include <cassert>
#include <cstdio>

using namespace nprs;

int main() {
    MinHeap<int> heap;
    heap.push(5, 5.0);
    heap.push(1, 1.0);
    heap.push(3, 3.0);
    heap.push(2, 2.0);

    assert(heap.popMin().value == 1);
    assert(heap.popMin().value == 2);
    assert(heap.popMin().value == 3);
    assert(heap.popMin().value == 5);
    assert(heap.empty());

    MinHeap<int> tie;
    tie.push(10, 1.0);
    tie.push(20, 1.0);
    assert(tie.size() == 2);

    printf("test_minheap: OK\n");
    return 0;
}
