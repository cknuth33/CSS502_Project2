// ------------------------------------------------ bintree.cpp -------------------------------------------------------
// Conner Knuth - CSS 502 A Wi26
// Created Jan 19, 2026
// Modified Jan 26, 2026
// --------------------------------------------------------------------------------------------------------------------
// The purpose of this file is to implement the necessary functions of a Binary Search Tree
// With the use of this class, Project 2 will read a data file containing short strings and build a BST
// based on the alphabetical value of those strings (a's to the left, z's to the right).
// The Project will use function insert to build a tree, and then use bstreeToArray to transfer the nodes into an
// array. Finally, it will use arrayToBSTree to transfer the nodes from an array and build a balanced Binary
// Search Tree.
// --------------------------------------------------------------------------------------------------------------------
// Special Algorithms:
// --operator<< and bstToArray use inorder traversal to guarantee sorted order in the Binary Search Tree
// --getHeight does not assume BST ordering; it checks the height of every leaf
// Assumptions:
// --input file with tree data is formatted such that every tree ends before "$$"
// --bstToArray assumes that no tree will be larger than 100 nodes
// --------------------------------------------------------------------------------------------------------------------

#include "bintree.h"
#include <algorithm>
using namespace std;

// --------------------------------------------------------------------------------------------------------------------
// Default constructor
BinTree::BinTree() : root(nullptr) {}

// --------------------------------------------------------------------------------------------------------------------
// Copy constructor
BinTree::BinTree(const BinTree& other) : root(nullptr) {
    root = deepCopy(other.root);
}

// --------------------------------------------------------------------------------------------------------------------
// Destructor
BinTree::~BinTree() {
    makeEmpty();
}

// --------------------------------------------------------------------------------------------------------------------
// checks to see if a BinTree object is empty
bool BinTree::isEmpty() const {
    return root == nullptr;
}

// --------------------------------------------------------------------------------------------------------------------
// Calls makeEmpty helper
void BinTree::makeEmpty() {
    makeEmptyHelper(root);
    root = nullptr;
}

// --------------------------------------------------------------------------------------------------------------------
// Recursively and inclusively deletes the data and nodes in the subtree of a given root node
void BinTree::makeEmptyHelper(Node*& current) {
    if (current == nullptr) return;

    makeEmptyHelper(current->left);
    makeEmptyHelper(current->right);

    delete current->data;
    current->data = nullptr;

    delete current;
    current = nullptr;
}

// --------------------------------------------------------------------------------------------------------------------
// Copy constructor helper
BinTree::Node* BinTree::deepCopy(const Node* current) {
    if (current == nullptr) return nullptr;

    Node* n = new Node;
    n->data = new NodeData(*current->data);
    n->left = deepCopy(current->left);
    n->right = deepCopy(current->right);
    return n;
}

// --------------------------------------------------------------------------------------------------------------------
// Overloaded assignment operator
BinTree& BinTree::operator=(const BinTree& rhs) {
    if (this == &rhs) return *this;

    makeEmpty();
    root = deepCopy(rhs.root);
    return *this;
}

// --------------------------------------------------------------------------------------------------------------------
// Overloaded equality operator
bool BinTree::operator==(const BinTree& rhs) const {
    return equalsHelper(root, rhs.root);
}

// --------------------------------------------------------------------------------------------------------------------
// Overloaded inequality operator
bool BinTree::operator!=(const BinTree& rhs) const {
    return !(*this == rhs);
}

// --------------------------------------------------------------------------------------------------------------------
// Overloaded inequality helper
bool BinTree::equalsHelper(const Node* a, const Node* b) {
    if (a == nullptr && b == nullptr) return true;
    if (a == nullptr || b == nullptr) return false;

    if (*a->data != *b->data) return false;

    return equalsHelper(a->left, b->left) && equalsHelper(a->right, b->right);
}

// --------------------------------------------------------------------------------------------------------------------
// Inserts a node with the given data at the correctly sorted position
// Does not insert duplicates; returns false
// Returns true if successfully inserted

bool BinTree::insert(NodeData* data) {
    if (data == nullptr) return false;

    Node** cur = &root;
    while (*cur != nullptr) {
        if (*data == *(*cur)->data) {
            return false;
        } else if (*data < *(*cur)->data) {
            cur = &((*cur)->left);
        } else {
            cur = &((*cur)->right);
        }
    }

    *cur = new Node{data, nullptr, nullptr};
    return true;
}

// --------------------------------------------------------------------------------------------------------------------
// Retrieves the given object in the BST and points at it with "found"; returns true
// Returns false if not found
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

// --------------------------------------------------------------------------------------------------------------------
// Returns the height for a given target, 0 if target not found
// Uses two helper functions
int BinTree::getHeight(const NodeData& target) const {
    Node* n = findNode(root, target);                           // First check if target exists in tree
    if (n == nullptr) return 0;
    return heightHelper(n);                                     // Then return height
}

// --------------------------------------------------------------------------------------------------------------------
// Searches a tree for a target node; needed for a General Tree where a value could be anywhere
BinTree::Node* BinTree::findNode(Node* current, const NodeData& target) {
    if (current == nullptr) return nullptr;                     // Return nullptr if not found

    if (*current->data == target) return current;               // Check current node

    Node* found = findNode(current->left, target);              // Search left subtree
    if (found != nullptr) return found;

    return findNode(current->right, target);                    // Search right subtree
}

// --------------------------------------------------------------------------------------------------------------------
// Calculates the height level of a given node
int BinTree::heightHelper(const Node* current) {
    if (current == nullptr) return 0;
    return 1 + max(heightHelper(current->left), heightHelper(current->right));
}

// --------------------------------------------------------------------------------------------------------------------
// Sets index to 0, passes array to helper function, sets root to nullptr
void BinTree::bstreeToArray(NodeData* array[]) {
    int index = 0;
    bstreeToArrayHelper(root, array, index);
    root = nullptr;
}

// --------------------------------------------------------------------------------------------------------------------
// Moves data from tree into array; takes a reference to Node pointer, array of NodeData pointers, and array index
// Inorder traversal, adds data to array in sorted order
void BinTree::bstreeToArrayHelper(Node*& current, NodeData* array[], int& index) {
    if (current == nullptr) return;

    bstreeToArrayHelper(current->left, array, index);       // Traverse left

    array[index++] = current->data;                               // Move ownership to array
    current->data = nullptr;

    bstreeToArrayHelper(current->right, array, index);      // Traverse right

    delete current;                                               // Delete node only
    current = nullptr;
}

// --------------------------------------------------------------------------------------------------------------------
// Takes an array, finds the highest non-null index, and passes index 0 - index high to the helper function
void BinTree::arrayToBSTree(NodeData* array[]) {
    makeEmpty();

    int high = -1;                                                // Find highest non-null index (assume size 100)
    for (int i = 0; i < 100; ++i) {
        if (array[i] != nullptr) high = i;
    }

    if (high < 0) {                                               // Array is empty
        root = nullptr;
        return;
    }

    root = arrayToBSTreeHelper(array, 0, high);
}

// --------------------------------------------------------------------------------------------------------------------
// Builds a balanced tree based on arguments array, index low, and index high
BinTree::Node* BinTree::arrayToBSTreeHelper(NodeData* array[], int low, int high) {
    if (low > high) return nullptr;

    int mid = (low + high) / 2;                                 // Find mid-point of array to use for root


    if (array[mid] == nullptr) {                                // Checks for sparse array
        int L = mid - 1;
        int R = mid + 1;
        while (L >= low || R <= high) {
            if (L >= low && array[L] != nullptr) { mid = L; break; }
            if (R <= high && array[R] != nullptr) { mid = R; break; }
            --L; ++R;
        }
        if (array[mid] == nullptr) return nullptr;              // No data in this range
    }
    // Start building array
    Node* n = new Node{array[mid], nullptr, nullptr};
    array[mid] = nullptr;                                       // Array is emptied as tree is filled

    n->left = arrayToBSTreeHelper(array, low, mid - 1);    // Build left subtree
    n->right = arrayToBSTreeHelper(array, mid + 1, high);   // Build right subtree
    return n;                                                   // Return root node pointer
}

// --------------------------------------------------------------------------------------------------------------------
// Overloaded output operator; calls helper function to assist with inorder traversal
std::ostream& operator<<(std::ostream& out, const BinTree& t) {
    t.inorderHelper(t.root, out);
    out << std::endl;
    return out;
}

// --------------------------------------------------------------------------------------------------------------------
// Traverses the tree inorder to print data
void BinTree::inorderHelper(const Node* current, std::ostream& out) const {
    if (current == nullptr) return;
    inorderHelper(current->left, out);
    out << *current->data << " ";
    inorderHelper(current->right, out);
}

// --------------------------------------------------------------------------------------------------------------------
// Calls Sideways to help with visualizing the tree
void BinTree::displaySideways() const {
    sideways(root, 0);
}

// --------------------------------------------------------------------------------------------------------------------
// Prints data based on Node's level in the tree; helps to visualize tree
void BinTree::sideways(Node* current, int level) const {
    if (current == nullptr) return;

    sideways(current->right, level + 1);

    for (int i = 0; i < level; ++i) {
        std::cout << "    ";
    }
    std::cout << *current->data << std::endl;

    sideways(current->left, level + 1);
}

