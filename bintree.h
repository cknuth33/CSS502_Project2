// ------------------------------------------------ bintree.cpp -------------------------------------------------------
// Conner Knuth - CSS 502 A Wi26
// Created Jan 19, 2026
// Modified Jan 21, 2026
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

#ifndef CSS502_PROJECT2_BINTREE_H
#define CSS502_PROJECT2_BINTREE_H

#include "nodedata.h"

class BinTree {
    friend std::ostream& operator<<(std::ostream&, const BinTree&);

public:
    BinTree();                                                      // Default constructor
    BinTree(const BinTree&);                                        // Copy constructor (deep copy)
    ~BinTree();                                                     // Destructor; calls makeEmpty()

    bool isEmpty() const;                                           // Checks if tree is empty
    void makeEmpty();                                               // Makes the tree empty

    // Overloaded operators
    BinTree& operator=(const BinTree&);
    bool operator==(const BinTree&) const;
    bool operator!=(const BinTree&) const;

    bool insert(NodeData*);                                         // Inserts NodeData object in sorted position
    bool retrieve(const NodeData&, NodeData*&) const;               // Retrieves object in BST by pointing at it

    int getHeight(const NodeData&) const;                           // Searches tree for target value, returns height
    void bstreeToArray(NodeData* []);                               // Moves tree data in-order into array
    void arrayToBSTree(NodeData* []);                               // Moves array data into balanced BST

    void displaySideways() const;                                   // Helps to visualize tree

private:
    struct Node {
        NodeData* data;
        Node* left;
        Node* right;
    };

    Node* root;

    // helpers (minimal + necessary)
    void makeEmptyHelper(Node*& current);                           // Deletes NodeData + Nodes
    Node* deepCopy(const Node* current);                            // Deep copy helper
    static bool equalsHelper(const Node* a, const Node* b);         // Equality overload helper

    static Node* findNode(Node* current, const NodeData& target);   // getHeight() helper
    static int heightHelper(const Node* current);                   // getHeight() helper

    static void bstreeToArrayHelper(Node*& current, NodeData* array[], int& index);
    Node* arrayToBSTreeHelper(NodeData* array[], int low, int high);

    //ostream overload helper
    void inorderHelper(const Node* current, std::ostream& out) const;
    void sideways(Node* current, int level) const;                  // DisplaySideways helper
};

#endif