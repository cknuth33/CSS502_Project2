// ------------------------------------------------ bintree.cpp -------------------------------------------------------
// Conner Knuth - CSS 502 A Wi26
// Created Jan 19, 2026
// Modified Jan 21, 2026
// --------------------------------------------------------------------------------------------------------------------
// The purpose of this file is to implement the necessary functions of a Binary Search Tree
// With the use of this class, Project 2 will read a data file containing short strings and build a BST
// based on the alphabetical value of those strings (a's to the left, z's to the right).
// The Project will use functions
// --------------------------------------------------------------------------------------------------------------------
// Notes on specifications, special algorithms, and assumptions.
// --------------------------------------------------------------------------------------------------------------------

#include "bintree.h"
#include <algorithm>
using namespace std;

// ---------------- constructors / destructor ----------------

BinTree::BinTree() : root(nullptr) {}

BinTree::BinTree(const BinTree& other) : root(nullptr) {
    root = deepCopy(other.root);
}

BinTree::~BinTree() {
    makeEmpty();
}

// ---------------- basic ops ----------------

bool BinTree::isEmpty() const {
    return root == nullptr;
}

void BinTree::makeEmpty() {
    makeEmptyHelper(root);
    root = nullptr;
}

void BinTree::makeEmptyHelper(Node*& current) {
    if (current == nullptr) return;

    makeEmptyHelper(current->left);
    makeEmptyHelper(current->right);

    delete current->data;   // tree owns NodeData*
    current->data = nullptr;

    delete current;
    current = nullptr;
}
// ---------------- deep copy ----------------

BinTree::Node* BinTree::deepCopy(const Node* current) {
    if (current == nullptr) return nullptr;

    Node* n = new Node;
    n->data = new NodeData(*current->data);  // NodeData copy
    n->left = deepCopy(current->left);
    n->right = deepCopy(current->right);
    return n;
}

// ---------------- assignment ----------------

BinTree& BinTree::operator=(const BinTree& rhs) {
    if (this == &rhs) return *this;

    makeEmpty();
    root = deepCopy(rhs.root);
    return *this;
}

// ---------------- equality ----------------

bool BinTree::operator==(const BinTree& rhs) const {
    return equalsHelper(root, rhs.root);
}

bool BinTree::operator!=(const BinTree& rhs) const {
    return !(*this == rhs);
}

bool BinTree::equalsHelper(const Node* a, const Node* b) {
    if (a == nullptr && b == nullptr) return true;
    if (a == nullptr || b == nullptr) return false;

    if (*a->data != *b->data) return false;

    return equalsHelper(a->left, b->left) && equalsHelper(a->right, b->right);
}

// ---------------- insert (BST) ----------------
// duplicates are rejected (caller deletes NodeData* if insert returns false)

bool BinTree::insert(NodeData* data) {
    if (data == nullptr) return false;

    Node** cur = &root;
    while (*cur != nullptr) {
        if (*data == *(*cur)->data) {
            return false; // duplicate
        } else if (*data < *(*cur)->data) {
            cur = &((*cur)->left);
        } else {
            cur = &((*cur)->right);
        }
    }

    *cur = new Node{data, nullptr, nullptr};
    return true;
}

// ---------------- retrieve (BST search) ----------------

bool BinTree::retrieve(const NodeData& target, NodeData*& found) const {
    found = nullptr;
    Node* cur = root;

    while (cur != nullptr) {
        if (target == *cur->data) {
            found = cur->data;
            return true;
        } else if (target < *cur->data) {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }

    return false;
}

// ---------------- getHeight (GENERAL TREE SEARCH) ----------------
// Special instruction: do NOT assume BST ordering for this function.

int BinTree::getHeight(const NodeData& target) const {
    Node* n = findNodeGeneral(root, target);
    if (n == nullptr) return 0;
    return heightHelper(n);
}

BinTree::Node* BinTree::findNodeGeneral(Node* current, const NodeData& target) {
    if (current == nullptr) return nullptr;

    if (*current->data == target) return current;

    Node* leftHit = findNodeGeneral(current->left, target);
    if (leftHit != nullptr) return leftHit;

    return findNodeGeneral(current->right, target);
}

int BinTree::heightHelper(const Node* current) {
    if (current == nullptr) return 0;
    return 1 + max(heightHelper(current->left), heightHelper(current->right));
}

// ---------------- bstreeToArray ----------------
// Inorder traversal, moves NodeData* into array, leaves tree empty.
// Assumes array has 100 slots and is initially all NULL (per assignment).

void BinTree::bstreeToArray(NodeData* array[]) {
    int index = 0;
    bstreeToArrayHelper(root, array, index);
    root = nullptr;
}

void BinTree::bstreeToArrayHelper(Node*& current, NodeData* array[], int& index) {
    if (current == nullptr) return;

    bstreeToArrayHelper(current->left, array, index);

    array[index++] = current->data; // move ownership to array
    current->data = nullptr;

    bstreeToArrayHelper(current->right, array, index);

    delete current;                 // delete node only (NOT NodeData)
    current = nullptr;
}

// ---------------- arrayToBSTree ----------------
// Builds a balanced tree from a sorted array of NodeData*.
// Leaves the array full of NULL pointers (per assignment).
// If tree currently has data, we delete it first to avoid leaks.

void BinTree::arrayToBSTree(NodeData* array[]) {
    makeEmpty();

    // Find highest non-null index (assume size 100)
    int high = -1;
    for (int i = 0; i < 100; ++i) {
        if (array[i] != nullptr) high = i;
    }

    if (high < 0) {
        root = nullptr;
        return;
    }

    root = arrayToBSTreeHelper(array, 0, high);
}

// Balanced build: root at (low+high)/2 recursively.
// The array should be sorted and dense for this assignment.
// This version is also tolerant of a few NULLs (scans outward for mid).

BinTree::Node* BinTree::arrayToBSTreeHelper(NodeData* array[], int low, int high) {
    if (low > high) return nullptr;

    int mid = (low + high) / 2;

    // If array is sparse (shouldn't be after bstreeToArray, but safe):
    if (array[mid] == nullptr) {
        int L = mid - 1;
        int R = mid + 1;
        while (L >= low || R <= high) {
            if (L >= low && array[L] != nullptr) { mid = L; break; }
            if (R <= high && array[R] != nullptr) { mid = R; break; }
            --L; ++R;
        }
        if (array[mid] == nullptr) return nullptr; // no data in this range
    }

    Node* n = new Node{array[mid], nullptr, nullptr};
    array[mid] = nullptr; // array is emptied as we build

    n->left = arrayToBSTreeHelper(array, low, mid - 1);
    n->right = arrayToBSTreeHelper(array, mid + 1, high);
    return n;
}

// ---------------- operator<< (inorder) ----------------

std::ostream& operator<<(std::ostream& out, const BinTree& t) {
    t.inorderHelper(t.root, out);
    out << std::endl;
    return out;
}

void BinTree::inorderHelper(const Node* current, std::ostream& out) const {
    if (current == nullptr) return;
    inorderHelper(current->left, out);
    out << *current->data << " ";
    inorderHelper(current->right, out);
}

// ---------------- sideways display ----------------
// Matches the provided style (right subtree first, indented by level).

void BinTree::displaySideways() const {
    sideways(root, 0);
}

void BinTree::sideways(Node* current, int level) const {
    if (current == nullptr) return;

    sideways(current->right, level + 1);

    for (int i = 0; i < level; ++i) {
        std::cout << "    ";
    }
    std::cout << *current->data << std::endl;

    sideways(current->left, level + 1);
}

