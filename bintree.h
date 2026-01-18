//
// Created by Conner Knuth on 1/18/26.
//

#ifndef CSS502_PROJECT2_BINTREE_H
#define CSS502_PROJECT2_BINTREE_H

#include "nodedata.h"

class BinTree {

public:
    BinTree();								// constructor
    BinTree(const BinTree &);				// copy constructor
    ~BinTree();								// destructor, calls makeEmpty

    bool isEmpty() const;					// true if tree is empty, otherwise false
    void makeEmpty();						// make the tree empty so isEmpty returns true

    BinTree& operator=(const BinTree &);
    bool operator==(const BinTree &) const;
    bool operator!=(const BinTree &) const;

    bool insert(NodeData*);
    bool retrieve(const NodeData &, NodeData* &) const;
    void displaySideways() const;			// provided below, displays the tree sideways

private:
    struct Node {
        NodeData* data;						// pointer to data object
        Node* left;							// left subtree pointer
        Node* right;						// right subtree pointer
    };
    Node* root;								// root of the tree

    // utility functions
    void inorderHelper() const;
    void sideways(Node*, int) const;			// provided below, helper for displaySideways()

};


#endif //CSS502_PROJECT2_BINTREE_H