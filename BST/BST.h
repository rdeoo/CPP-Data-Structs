#pragma once

/*
* Author: Rohan Deo ( A01358820 )
*/

#include "TreeNode.h"
#include "Iterator.h"
#include <vector>

using namespace std; 

template <typename T>
class BST
{
public:
	BST();							// Creates a default binary tree
	BST(T[], int);					// Creates a binary tree from an array of objects
	BST(const BST<T>&);				// (copy constructor) Copies tree to this tree
	~BST();							// (destructor) // destructs this tree
	bool search(T) const;			// Returns true if the element is in the tree
	bool insert(T);					// Returns true if the element is inserted successfully
	bool remove(T);					// Returns true if element is removed successfully
	void inorder() const;			// Prints the nodes in inorder traversal
	void preorder() const;			// Prints the nodes in preorder traversal
	void postorder() const;			// Prints the nodes in postorder traversal
	int getSize() const;			// Returns the number of nodes in the tree 
	void clear();					// Removes all nodes from the tree
	vector<TreeNode<T>*> *path(T);  // Returns the path of nodes from the root leading to the node that contains the element. The element may not be in the tree
	Iterator<T> begin() const;		// Returns an iterator for the first element in the list
	Iterator<T> end() const;		// Returns an iterator that passes the last element in the list
	int count();					// Returns the count of nodes in binary tree
protected:
	TreeNode<T>* createNewNode(T);  // Creates a new TreeNode for the specific element 

	TreeNode<T>* root;				// The root of the tree 
	int size;						// The number of nodes in the tree
};

#include "BST_inc.h"