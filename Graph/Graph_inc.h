#pragma once

#include <vector>
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <queue>
#include "Edge.h"

using namespace std; 

// Constructs an empty graph
template <typename V>
Graph<V>::Graph()
{

}

// Destructor
template <typename V>
Graph<V>::~Graph()
{
	clear(); 
}

// Constructs a graph with the specified vertices in a vector and edges in a 2-D array
template <typename V>
Graph<V>::Graph(vector<V>& vertices, int edges[][2], int numberOfEdges)
	: vertices(vertices)
{	
	neighbors.resize(vertices.size()); 

	for(int i = 0; i < numberOfEdges; i++)
	{
		int u = edges[i][0];
		int v = edges[i][1];

		neighbors[u].push_back(new Edge(u , v));
		neighbors[v].push_back(new Edge(v , u));
	}
}

// Constructs a graph whose vertices are 0,1,..., n-1 and edges are specified in a 2-D array
template <typename V>
Graph<V>::Graph(int numberOfVertices , int edges[][2], int numberOfEdges)
	: vertices(numberOfVertices)
{	
	neighbors.resize(vertices.size());

	for(int i = 0; i < numberOfEdges; i++)
	{
		int u = edges[i][0];
		int v = edges[i][1];

		neighbors[u].push_back(new Edge(u, v));
		neighbors[v].push_back(new Edge(v, u));
	}
}

// Constructs a graph with the vertices in a vector and edges in a vector of Edge objects
template <typename V>
Graph<V>::Graph(vector<V>& vertices, vector<Edge>& edges)
	: vertices(vertices)
{
	neighbors.resize(vertices.size());

	for(Edge edge : edges)
	{
		neighbors[edge.u].push_back(new Edge(edge.u , edge.v));
		neighbors[edge.v].push_back(new Edge(edge.v , edge.u));
	}
}

// Constructs a graph whose vertices are 0,1,...,n-1 and edges in a vector of Edge objects
template <typename V>
Graph<V>::Graph(int numberOfVertices, vector<Edge>& edges)
	: vertices(numberOfVertices)
{
	neighbors.resize(vertices.size());

	for(Edge edge : edges)
	{
		neighbors[edge.u].push_back(new Edge(edge.u, edge.v));
		neighbors[edge.v].push_back(new Edge(edge.v, edge.u));
	}
}

// Returns the number of vertices in the graph
template <typename V>
int Graph<V>::getSize() const
{
	return vertices.size(); 
}

// Returns the degree for specified vertex index
template <typename V>
int Graph<V>::getDegree(int v) const
{
	return neighbors.at(v).size();
}

// Returns the vertex for the specified vertex index
template <typename V>
V Graph<V>::getVertex(int index) const
{
	return vertices.at(index); 
}

// Returns the index for the specified vertex
template <typename V>
int Graph<V>::getIndex(V v) const
{
	for(int i = 0; i < vertices.size(); i++)
	{
		if(vertices.at(i) == v)
			return i; 
	}

	return -1; 
}

// Returns the vertices in the graph in a vector
template <typename V>
vector<V> Graph<V>::getVertices() const
{
	return vertices; 
}

// Returns the neighbors of vertex with index v
template <typename V>
vector<int> Graph<V>::getNeighbors(int v) const
{
	vector<int> vertexNeighbors; 

	vector<Edge*> vertexEdges = neighbors.at(v); 

	for(Edge* edge : vertexEdges)
		vertexNeighbors.push_back(edge->v);

	return vertexNeighbors; 
}

// Prints the edges of the graph to the console
template <typename V>
void Graph<V>::printEdges() const
{
	for(vector<Edge*> edgesVector : neighbors)
	{
		for(Edge* edge : edgesVector)
			cout << "Edge from: " << edge->u << " to: " << edge->v << endl; 
	}
}

// Prints the adjacency matrix of the graph to the console
template <typename V>
void Graph<V>::printAdjacencyMatrix() const
{	
	int matrixSize = vertices.size(); 

	vector<vector<int>> matrix2D(matrixSize, vector<int>(matrixSize, 0));

	for(int i = 0; i < matrixSize; i++)
	{
		for(Edge* edge : neighbors.at(i))
		{
			matrix2D[i][edge->v] = 1;
			matrix2D[edge->v][i] = 1;
		}
		 
	}

	for(int i = 0; i < matrixSize; i++)
	{
		for(int j = 0; j < matrixSize; j++)
			cout << matrix2D[i][j] << " ";
		
		cout << endl;
	}
}

// Clears the graph
template <typename V>
void Graph<V>::clear()
{
	for(vector<Edge*>& edgesVector : neighbors)
	{
		for (Edge* edge : edgesVector)
			delete edge;
	}

	neighbors.clear(); 
	vertices.clear(); 
}

// Returns true if v is added to the graph. Returns false if v is already in the graph
template <typename V>
bool Graph<V>::addVertex(V v)
{
	if(getIndex(v) == -1)
	{	
		vector<Edge*> vertexNeighbors; 

		vertices.push_back(v); 
		neighbors.push_back(vertexNeighbors); 

		return true; 
	}

	return false; 
}

// Adds an edge from u to v to the graph throws invalid_arguement if u or v is invalid. 
// Returns true if the edge is added and false if (u,v) is already in the graph
template <typename V>
bool Graph<V>::addEdge(int u , int v)
{
	if(u < 0 || u >= vertices.size())
		throw invalid_argument("u must be greater then 0 and less than the number of vertices");
	
	if(v < 0 || v >= vertices.size())
		throw invalid_argument("v must be greater then 0 and less than the number of vertices");

	return createEdge(new Edge(u, v)); 
}

// This protected function is called by addEdge
template <typename V>
bool Graph<V>::createEdge(Edge* e)
{
	for(vector<Edge*>& edgesVector : neighbors)
	{
		for(Edge* edge : edgesVector)
		{
			if(edge->u == e->u && edge->v == e->v)
			{
				return false; 
			}
		}
	}

	neighbors.at(e->u).push_back(e); 

	Edge* reverseEdge = new Edge(e->v, e->u); 
	neighbors.at(reverseEdge->u).push_back(reverseEdge); 

	return true; 
}

// Obtains a depth-first search tree
template <typename V>
Tree Graph<V>::dfs(int v) const
{
	vector<int> parent(getSize(), -1);
	vector<int> searchOrder;
	vector<bool> visited(getSize(), false);

	dfsHelper(v, parent, searchOrder, visited);

	return Tree(v, parent, searchOrder);
}


template <typename V>
void Graph<V>::dfsHelper(int u, vector<int>& parent, vector<int>& searchOrder, vector<bool>& visited) const
{
	visited[u] = true;
	searchOrder.push_back(u);

	for(Edge* e : neighbors[u])
	{
		int neighbor = e->v;
		if(!visited[neighbor])
		{
			parent[neighbor] = u;
			dfsHelper(neighbor, parent, searchOrder, visited);
		}
	}
}

template <typename V>
Tree Graph<V>::bfs(int v) const
{
	vector<int> parent(getSize(), -1);
	vector<int> searchOrder;
	vector<bool> visited(getSize(), false);
	queue<int> q;

	visited[v] = true;
	q.push(v);

	while(!q.empty())
	{
		int u = q.front();
		q.pop();
		searchOrder.push_back(u);

		// visit all neighbors of u
		for(Edge* e : neighbors[u])
		{
			int neighbor = e->v;
			if (!visited[neighbor])
			{
				q.push(neighbor);
				parent[neighbor] = u;
				visited[neighbor] = true;
			}
		}
	}

	return Tree(v, parent, searchOrder);
}







