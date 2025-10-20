#include <iostream>
#include <vector>
#include <algorithm>
#include "Tree.h"

using namespace std; 

// Constructs an empty tree
Tree::Tree()
	: root(-1)
{

}

// Constructs a tree with the specified root, parent, and searchOrders
Tree::Tree(int root, vector<int>& parent, vector<int>& searchOrders)
	: root(root) , parent(parent) , searchOrders(searchOrders)
{

}

// Constructs a tree with the specified root, parent
Tree::Tree(int root, vector<int>& parent)
	: root(root) , parent(parent)
{
	for (int i = 0; i < parent.size(); i++)
		searchOrders.push_back(i); 
}

// Returns the root of the tree
int Tree::getRoot() const
{
	return root; 
}

// Returns the order of vertices searched
vector<int> Tree::getSearchOrders() const
{
	return searchOrders; 
}

// Returns the parent of vertex v
int Tree::getParent(int v) const
{
	return parent.at(v); 
}

// Returns the number of vertices searched
int Tree::getNumberOfVerticesFound() const
{
	return searchOrders.size(); 
}

// Returns a path of all vertices leading to the root from v. The return values are in a vector
vector<int> Tree::getPath(int v) const
{
	vector<int> path; 

	if(v < 0 || v >= parent.size())
		return path;

	int current = v; 

	while(current != -1)
	{
		path.push_back(current); 
		current = parent[current]; 
	}

	reverse(path.begin(), path.end()); 
	return path; 
}

// Displays tree with the root and all edges
void Tree::printTree() const
{
	cout << "Root: " << root << endl;
	cout << "Edges (parent -> child):" << endl;

	for(int i = 0; i < parent.size(); i++) 
	{	
		if(parent[i] != -1)
			cout << parent[i] << " -> " << i << endl;
	}
}

