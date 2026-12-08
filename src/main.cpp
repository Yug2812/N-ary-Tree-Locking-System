#include "locking_tree.hpp"
#include <iostream>
#include <string>
#include <vector>

int main() {
    int n, m, q;

    if (!(std::cin >> n >> m >> q) || n <= 0 || m <= 0 || q < 0) {
        std::cerr << "Invalid input.\n";
        return 1;
    }

    std::vector<std::string> names(n);

    for (int i = 0; i < n; ++i) {
        std::cin >> names[i];
    }

    LockingTree tree(names[0]);

    for (int i = 1; i < n; ++i) {
        int parentIndex = (i - 1) / m;

        if (!tree.addChild(names[parentIndex], names[i])) {
            std::cerr << "Unable to build tree.\n";
            return 1;
        }
    }

    for (int i = 0; i < q; ++i) {
        int operation, userId;
        std::string nodeName;

        if (!(std::cin >> operation >> nodeName >> userId)) {
            std::cerr << "Invalid query input.\n";
            return 1;
        }

        bool result = false;

        switch (operation) {
            case 1:
                result = tree.lock(nodeName, userId);
                break;

            case 2:
                result = tree.unlock(nodeName, userId);
                break;

            case 3:
                result = tree.upgradeLock(nodeName, userId);
                break;

            default:
                result = false;
        }

        std::cout << (result ? "true" : "false") << '\n';
    }

    return 0;
}
