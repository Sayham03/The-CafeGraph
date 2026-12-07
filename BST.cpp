#include "../include/BST.h"

using namespace std;


BSTNode::BSTNode(const CafeNode& cafe)
    : data(cafe), left(nullptr), right(nullptr) {}

BST::BST() : root(nullptr) {}

BST::~BST() {
    destroy();
}

BSTNode* BST::insertHelper(BSTNode* node, const CafeNode& cafe) {
    if (node == nullptr) {
        return new BSTNode(cafe);
    }

    if (cafe.getRating() < node->data.getRating()) {
        node->left = insertHelper(node->left, cafe);
    } else {
        node->right = insertHelper(node->right, cafe);
    }

    return node;
}

void BST::insert(const CafeNode& cafe) {
    root = insertHelper(root, cafe);
}

void BST::rangeSearchHelper(BSTNode* node, double minRating,
                            double maxRating, int& count) const {
    if (node == nullptr) return;

    if (node->data.getRating() > minRating) {
        rangeSearchHelper(node->left, minRating, maxRating, count);
    }

    if (node->data.getRating() >= minRating &&
        node->data.getRating() <= maxRating) {
        cout << "  - " << node->data.getName()
                  << " (" << node->data.getCity() << ")"
                  << "  Rating: " << node->data.getRating() << "\n";
        count++;
    }

    if (node->data.getRating() < maxRating) {
        rangeSearchHelper(node->right, minRating, maxRating, count);
    }
}

int BST::rangeSearch(double minRating, double maxRating) const {
    int count = 0;
    rangeSearchHelper(root, minRating, maxRating, count);
    return count;
}

void BST::inorderHelper(BSTNode* node) const {
    if (node == nullptr) return;

    inorderHelper(node->left);
    cout << node->data.getName()
              << " - Rating: " << node->data.getRating() << "\n";
    inorderHelper(node->right);
}

void BST::inorder() const {
    inorderHelper(root);
}

void BST::destroyHelper(BSTNode* node) {
    if (node == nullptr) return;

    destroyHelper(node->left);
    destroyHelper(node->right);
    delete node;
}

void BST::destroy() {
    destroyHelper(root);
    root = nullptr;
}
