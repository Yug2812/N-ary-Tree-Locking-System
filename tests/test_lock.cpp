#include "locking_tree.hpp"
#include <cassert>

int main() {
    LockingTree tree("World");

    assert(tree.addChild("World", "Asia"));
    assert(tree.addChild("World", "Africa"));
    assert(tree.addChild("Asia", "India"));
    assert(tree.addChild("Asia", "China"));

    assert(tree.lock("India", 10));
    assert(!tree.lock("Asia", 20));
    assert(!tree.lock("India", 20));

    assert(tree.unlock("India", 10));
    assert(!tree.unlock("India", 10));

    assert(tree.lock("India", 10));
    assert(tree.lock("China", 10));
    assert(tree.upgradeLock("Asia", 10));

    assert(!tree.lock("India", 20));
    assert(tree.unlock("Asia", 10));

    return 0;
}
