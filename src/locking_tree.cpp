#include "locking_tree.hpp"
#include <utility>

LockingTree::LockingTree(const std::string& rootName)
    : root(nullptr) {
    auto node = std::make_unique<TreeNode>(rootName);
    root = node.get();

    nodeMap[rootName] = root;
    nodes.push_back(std::move(node));
}

bool LockingTree::addChild(
    const std::string& parentName,
    const std::string& childName
) {
    auto it = nodeMap.find(parentName);

    if (it == nodeMap.end() || nodeMap.count(childName)) {
        return false;
    }

    auto child = std::make_unique<TreeNode>(
        childName, it->second
    );

    TreeNode* childPtr = child.get();

    it->second->children.push_back(childPtr);
    nodeMap[childName] = childPtr;
    nodes.push_back(std::move(child));

    return true;
}

bool LockingTree::hasLockedAncestor(TreeNode* node) const {
    TreeNode* current = node->parent;

    while (current) {
        if (current->isLocked()) {
            return true;
        }
        current = current->parent;
    }

    return false;
}

bool LockingTree::hasLockedDescendant(TreeNode* node) const {
    for (TreeNode* child : node->children) {
        if (child->isLocked() || hasLockedDescendant(child)) {
            return true;
        }
    }

    return false;
}

void LockingTree::collectLockedDescendants(
    TreeNode* node,
    std::vector<TreeNode*>& result
) const {
    for (TreeNode* child : node->children) {
        if (child->isLocked()) {
            result.push_back(child);
        }

        collectLockedDescendants(child, result);
    }
}

bool LockingTree::lock(const std::string& name, int userId) {
    auto it = nodeMap.find(name);

    if (it == nodeMap.end() || userId < 0) {
        return false;
    }

    TreeNode* node = it->second;

    if (node->isLocked() ||
        hasLockedAncestor(node) ||
        hasLockedDescendant(node)) {
        return false;
    }

    node->lockedBy = userId;
    return true;
}

bool LockingTree::unlock(const std::string& name, int userId) {
    auto it = nodeMap.find(name);

    if (it == nodeMap.end()) {
        return false;
    }

    TreeNode* node = it->second;

    if (!node->isLocked() || node->lockedBy != userId) {
        return false;
    }

    node->lockedBy = -1;
    return true;
}

bool LockingTree::upgradeLock(const std::string& name, int userId) {
    auto it = nodeMap.find(name);

    if (it == nodeMap.end() || userId < 0) {
        return false;
    }

    TreeNode* node = it->second;

    if (node->isLocked() || hasLockedAncestor(node)) {
        return false;
    }

    std::vector<TreeNode*> lockedDescendants;
    collectLockedDescendants(node, lockedDescendants);

    if (lockedDescendants.empty()) {
        return false;
    }

    for (TreeNode* descendant : lockedDescendants) {
        if (descendant->lockedBy != userId) {
            return false;
        }
    }

    for (TreeNode* descendant : lockedDescendants) {
        descendant->lockedBy = -1;
    }

    node->lockedBy = userId;
    return true;
}
