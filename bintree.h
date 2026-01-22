//
// Created by Conner Knuth on 1/18/26.
//

#ifndef CSS502_PROJECT2_BINTREE_H
#define CSS502_PROJECT2_BINTREE_H


#include <iostream>
#include "nodedata.h"

class BinTree {
    friend std::ostream& operator<<(std::ostream&, const BinTree&);

public:
    BinTree();                     // default ctor
    BinTree(const BinTree&);        // copy ctor (deep copy)
    ~BinTree();                    // dtor calls makeEmpty

    bool isEmpty() const;
    void makeEmpty();

    BinTree& operator=(const BinTree&);
    bool operator==(const BinTree&) const;
    bool operator!=(const BinTree&) const;

    bool insert(NodeData*);
    bool retrieve(const NodeData&, NodeData*&) const;

    int getHeight(const NodeData&) const;      // general binary tree search
    void bstreeToArray(NodeData* []);          // inorder, empties tree
    void arrayToBSTree(NodeData* []);          // balanced, empties array

    void displaySideways() const;              // provided style

private:
    struct Node {
        NodeData* data;
        Node* left;
        Node* right;
    };

    Node* root;

    // helpers (minimal + necessary)
    void makeEmptyHelper(Node*& current);                 // deletes NodeData + Nodes
    Node* deepCopy(const Node* current);                  // deep copy subtree
    static bool equalsHelper(const Node* a, const Node* b);      // structure + data

    static Node* findNodeGeneral(Node* current, const NodeData& target); // no BST assumptions
    static int heightHelper(const Node* current);                // height of subtree

    void bstreeToArrayHelper(Node*& current, NodeData* array[], int& index);
    Node* arrayToBSTreeHelper(NodeData* array[], int low, int high);

    void inorderHelper(const Node* current, std::ostream& out) const;
    void sideways(Node* current, int level) const;
};

#endif