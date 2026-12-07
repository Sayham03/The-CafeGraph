#ifndef BST_H
#define BST_H

#include <iostream>
#include "CafeNode.h"


class BSTNode {
public:
    CafeNode data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(const CafeNode& cafe);
};

class BST {
private:
    BSTNode* root;

    BSTNode* insertHelper(BSTNode* node, const CafeNode& cafe);
    void rangeSearchHelper(BSTNode* node, double minRating,
                           double maxRating, int& count) const;
    void inorderHelper(BSTNode* node) const;
    void destroyHelper(BSTNode* node);

public:
    BST();
    ~BST();

    void insert(const CafeNode& cafe);
    int rangeSearch(double minRating, double maxRating) const;
    void inorder() const;
    void destroy();
};

#endif // BST_H
