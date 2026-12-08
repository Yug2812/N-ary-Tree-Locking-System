#include "tree_node.hpp"

TreeNode::TreeNode(
    const std::string& nodeName,
    TreeNode* parentNode
) : name(nodeName),
    lockedBy(-1),
    parent(parentNode) {}

bool TreeNode::isLocked() const {
    return lockedBy != -1;
}
