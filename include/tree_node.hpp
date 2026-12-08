#ifndef TREE_NODE_HPP
#define TREE_NODE_HPP

#include <string>
#include <vector>

class TreeNode {
public:
    std::string name;
    int lockedBy;
    TreeNode* parent;
    std::vector<TreeNode*> children;

    TreeNode(const std::string& nodeName, TreeNode* parentNode = nullptr);

    bool isLocked() const;
};

#endif
