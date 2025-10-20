#pragma once

#include <vector>

using namespace std;

class Tree
{
public: 
	Tree();									// Constructs an empty tree
	Tree(int, vector<int>&, vector<int>&);	// Constructs a tree with the specified root, parent, and searchOrders
	Tree(int, vector<int>&);				// Constructs a tree with the specified root, parent
	int getRoot() const;					// Returns the root of the tree
	vector<int> getSearchOrders() const;	// Returns the order of vertices searched
	int getParent(int) const;				// Returns the parent of vertex v
	int getNumberOfVerticesFound() const;	// Returns the number of vertices searched
	vector<int> getPath(int) const;			// Returns a path of all vertices leading to the root from v. The return values are in a vector
	void printTree() const;					// Displays tree with the root and all edges

private: 
	int root;								// The root of the tree
	vector<int> parent;						// parent[i] stores the parent of vertex i in the tree
	vector<int> searchOrders;				// The orders for traversing the vertices 
};