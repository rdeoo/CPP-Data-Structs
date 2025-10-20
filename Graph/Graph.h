#pragma once

#include <vector>
#include "Edge.h"
#include "Tree.h"

using namespace std; 

template <typename V>
class Graph
{
public: 
	Graph();																// Constructs an empty graph
	~Graph();																// Destructor
	Graph(vector<V>&, int[][2], int);										// Constructs a graph with the specified vertices in a vector and edges in a 2-D array
	Graph(int, int[][2], int);												// Constructs a graph whose vertices are 0,1,..., n-1 and edges are specified in a 2-D array
	Graph(vector<V>&, vector<Edge>&);										// Constructs a graph with the vertices in a vector and edges in a vector of Edge objects
	Graph(int, vector<Edge>&);												// Constructs a graph whose vertices are 0,1,...,n-1 and edges in a vector of Edge objects
	int getSize() const;													// Returns the number of vertices in the graph
	int getDegree(int) const;												// Returns the degree for specified vertex index
	V getVertex(int) const;													// Returns the vertex for the specified vertex index
	int getIndex(V) const;													// Returns the index for the specified vertex
	vector<V> getVertices() const;											// Returns the vertices in the graph in a vector
	vector<int> getNeighbors(int) const;									// Returns the neighbors of vertex with index v
	void printEdges() const;												// Prints the edges of the graph to the console
	void printAdjacencyMatrix() const;										// Prints the adjacency matrix of the graph to the console
	void clear();															// Clears the graph
	bool addVertex(V);														// Returns true if v is added to the graph. Returns false if v is already in the graph
	bool addEdge(int, int);													// Adds an edge from u to v to the graph throws invalid_arguement if u or v is invalid. Returns true if the edge is added and false if (u,v) is already in the graph
	Tree dfs(int) const;													// Obtains a depth-first search tree
	void dfsHelper(int, vector<int>&, vector<int>&, vector<bool>&) const;   // Helper function to obtatin depth-first search tree 
	Tree bfs(int) const;													// Obtains a breadth-first search tree

protected: 
	bool createEdge(Edge*);				// This protected function is called by addEdge

	vector<V> vertices;					// Verticies in the graph
	vector<vector<Edge*>> neighbors;	// neighbors[i] stores all edges adjacent to vertex with index i
};

#include "Graph_inc.h"
