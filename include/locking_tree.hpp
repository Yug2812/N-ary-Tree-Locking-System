#ifndef LOCKING_TREE_HPP
#define LOCKING_TREE_HPP

#include "tree_node.hpp"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class LockingTree {
private:
    std::unordered_map<std::string, TreeNode*> nodeMap;
    std::vector<std::unique_ptr<TreeNode>> nodes;
    TreeNode* root;

    bool hasLockedAncestor(TreeNode* node) const;
    bool hasLockedDescendant(TreeNode* node) const;
    void collectLockedDescendants(
        TreeNode* node,
        std::vector<TreeNode*>& result
    ) const;

public:
    explicit LockingTree(const std::string& rootName);

    bool addChild(
        const std::string& parentName,
        const std::string& childName
    );

    bool lock(const std::string& name, int userId);
    bool unlock(const std::string& name, int userId);
    bool upgradeLock(const std::string& name, int userId);
};

#endif
