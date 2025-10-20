#include <iostream>
#include <string>
#include <vector>
#include "Graph.h"
#include "Edge.h"
#include "Tree.h"

using namespace std;

void testEdge() {
    cout << "=== Testing Edge Class ===" << endl;

    Edge e1(0, 1);
    cout << "Edge e1(0, 1): u=" << e1.u << ", v=" << e1.v << endl;
    cout << "Expected: u=0, v=1" << endl;

    Edge e2(3, 5);
    cout << "Edge e2(3, 5): u=" << e2.u << ", v=" << e2.v << endl;
    cout << "Expected: u=3, v=5" << endl;

    cout << endl;
}

void testGraphConstructor1() {
    cout << "=== Test 1: Graph(vector<V>&, int[][2], int) ===" << endl;

    vector<string> vertices = { "Seattle", "San Francisco", "Los Angeles",
                                "Denver", "Kansas City", "Chicago", "Boston",
                                "New York", "Atlanta", "Miami", "Dallas", "Houston" };

    int edges[][2] = {
        {0, 1}, {0, 3}, {0, 5},
        {1, 0}, {1, 2}, {1, 3},
        {2, 1}, {2, 3}, {2, 4}, {2, 10},
        {3, 0}, {3, 1}, {3, 2}, {3, 4}, {3, 5},
        {4, 2}, {4, 3}, {4, 5}, {4, 7}, {4, 8}, {4, 10},
        {5, 0}, {5, 3}, {5, 4}, {5, 6}, {5, 7},
        {6, 5}, {6, 7},
        {7, 4}, {7, 5}, {7, 6}, {7, 8},
        {8, 4}, {8, 7}, {8, 9}, {8, 10}, {8, 11},
        {9, 8}, {9, 11},
        {10, 2}, {10, 4}, {10, 8}, {10, 11},
        {11, 8}, {11, 9}, {11, 10}
    };

    Graph<string> graph1(vertices, edges, 46);

    cout << "Number of vertices: " << graph1.getSize() << endl;
    cout << "Expected: 12" << endl;

    cout << "Vertex at index 0: " << graph1.getVertex(0) << endl;
    cout << "Expected: Seattle" << endl;

    cout << "Index of 'Chicago': " << graph1.getIndex("Chicago") << endl;
    cout << "Expected: 5" << endl;

    cout << "Degree of vertex 4 (Kansas City): " << graph1.getDegree(4) << endl;
    cout << "Expected: 6" << endl;

    cout << "Neighbors of vertex 0 (Seattle): ";
    vector<int> neighbors = graph1.getNeighbors(0);
    for (int n : neighbors) cout << n << " ";
    cout << endl;
    cout << "Expected: 1 3 5 (in some order)" << endl;

    cout << endl;
}

void testGraphConstructor2() {
    cout << "=== Test 2: Graph(int, int[][2], int) ===" << endl;

    int edges[][2] = {
        {0, 1}, {0, 2},
        {1, 0}, {1, 2}, {1, 3},
        {2, 0}, {2, 1}, {2, 3},
        {3, 1}, {3, 2}
    };

    Graph<int> graph2(4, edges, 10);

    cout << "Number of vertices: " << graph2.getSize() << endl;
    cout << "Expected: 4" << endl;

    cout << "Vertex at index 2: " << graph2.getVertex(2) << endl;
    cout << "Expected: 2" << endl;

    cout << "Degree of vertex 1: " << graph2.getDegree(1) << endl;
    cout << "Expected: 3" << endl;

    cout << endl;
}

void testGraphConstructor3() {
    cout << "=== Test 3: Graph(vector<V>&, vector<Edge>&) ===" << endl;

    vector<char> vertices = { 'A', 'B', 'C', 'D', 'E' };
    vector<Edge> edges;
    edges.push_back(Edge(0, 1));
    edges.push_back(Edge(0, 2));
    edges.push_back(Edge(1, 3));
    edges.push_back(Edge(2, 3));
    edges.push_back(Edge(3, 4));

    Graph<char> graph3(vertices, edges);

    cout << "Number of vertices: " << graph3.getSize() << endl;
    cout << "Expected: 5" << endl;

    cout << "Vertex at index 0: " << graph3.getVertex(0) << endl;
    cout << "Expected: A" << endl;

    cout << "Degree of vertex 3: " << graph3.getDegree(3) << endl;
    cout << "Expected: 3" << endl;

    vector<int> neighbors = graph3.getNeighbors(3);
    cout << "Neighbors of vertex 3 (D): ";
    for (int n : neighbors) cout << n << " ";
    cout << endl;
    cout << "Expected: 1 2 4 (in some order)" << endl;

    cout << endl;
}

void testGraphConstructor4() {
    cout << "=== Test 4: Graph(int, vector<Edge>&) ===" << endl;

    vector<Edge> edges;
    edges.push_back(Edge(0, 1));
    edges.push_back(Edge(1, 2));
    edges.push_back(Edge(2, 3));
    edges.push_back(Edge(3, 0));

    Graph<int> graph4(4, edges);

    cout << "Number of vertices: " << graph4.getSize() << endl;
    cout << "Expected: 4" << endl;

    cout << "Degree of vertex 0: " << graph4.getDegree(0) << endl;
    cout << "Expected: 2" << endl;

    cout << "Degree of vertex 2: " << graph4.getDegree(2) << endl;
    cout << "Expected: 2" << endl;

    cout << endl;
}

void testAddVertex() {
    cout << "=== Test 5: addVertex() ===" << endl;

    Graph<string> graph5;

    cout << "Initial size: " << graph5.getSize() << endl;
    cout << "Expected: 0" << endl;

    bool added1 = graph5.addVertex("Node1");
    cout << "Added 'Node1': " << (added1 ? "true" : "false") << endl;
    cout << "Expected: true" << endl;

    bool added2 = graph5.addVertex("Node2");
    cout << "Added 'Node2': " << (added2 ? "true" : "false") << endl;
    cout << "Expected: true" << endl;

    cout << "Size after adding 2 vertices: " << graph5.getSize() << endl;
    cout << "Expected: 2" << endl;

    bool added3 = graph5.addVertex("Node1");
    cout << "Added 'Node1' again: " << (added3 ? "true" : "false") << endl;
    cout << "Expected: false (already exists)" << endl;

    cout << "Final size: " << graph5.getSize() << endl;
    cout << "Expected: 2" << endl;

    cout << endl;
}

void testAddEdge() {
    cout << "=== Test 6: addEdge() ===" << endl;

    Graph<int> graph6(5, nullptr, 0);

    bool edge1 = graph6.addEdge(0, 1);
    cout << "Added edge (0,1): " << (edge1 ? "true" : "false") << endl;
    cout << "Expected: true" << endl;

    cout << "Degree of vertex 0: " << graph6.getDegree(0) << endl;
    cout << "Expected: 1" << endl;

    cout << "Degree of vertex 1: " << graph6.getDegree(1) << endl;
    cout << "Expected: 1" << endl;

    graph6.addEdge(0, 2);
    graph6.addEdge(1, 3);
    graph6.addEdge(2, 4);

    cout << "Degree of vertex 0 after adding (0,2): " << graph6.getDegree(0) << endl;
    cout << "Expected: 2" << endl;

    vector<int> neighbors = graph6.getNeighbors(0);
    cout << "Neighbors of vertex 0: ";
    for (int n : neighbors) cout << n << " ";
    cout << endl;
    cout << "Expected: 1 2 (in some order)" << endl;

    cout << endl;
}

void testGetVertices() {
    cout << "=== Test 7: getVertices() ===" << endl;

    vector<string> cities = { "NYC", "LA", "Chicago" };
    int edges[][2] = { {0, 1}, {1, 0}, {1, 2}, {2, 1} };
    Graph<string> graph7(cities, edges, 4);

    vector<string> allVertices = graph7.getVertices();
    cout << "All vertices: ";
    for (const string& v : allVertices) cout << v << " ";
    cout << endl;
    cout << "Expected: NYC LA Chicago" << endl;

    cout << endl;
}

void testDFS() {
    cout << "=== Test 8: DFS (Depth-First Search) ===" << endl;

    int edges[][2] = {
        {0, 1}, {0, 2},
        {1, 0}, {1, 3}, {1, 4},
        {2, 0}, {2, 5},
        {3, 1}, {4, 1}, {5, 2}
    };

    Graph<int> graph8(6, edges, 10);

    cout << "Starting DFS from vertex 0..." << endl;
    Tree dfsTree = graph8.dfs(0);

    cout << "DFS Tree root: " << dfsTree.getRoot() << endl;
    cout << "Expected: 0" << endl;

    cout << "Number of vertices in DFS tree: " << dfsTree.getNumberOfVerticesFound() << endl;
    cout << "Expected: 6" << endl;

    cout << "Parent of vertex 3: " << dfsTree.getParent(3) << endl;
    cout << "Expected: 1" << endl;

    cout << "Search order: ";
    vector<int> searchOrder = dfsTree.getSearchOrders();
    for (int v : searchOrder) cout << v << " ";
    cout << endl;
    cout << "Expected: 0 followed by other vertices in DFS order" << endl;

    cout << endl;
}

void testBFS() {
    cout << "=== Test 9: BFS (Breadth-First Search) ===" << endl;

    int edges[][2] = {
        {0, 1}, {0, 2},
        {1, 0}, {1, 3}, {1, 4},
        {2, 0}, {2, 5},
        {3, 1}, {4, 1}, {5, 2}
    };

    Graph<int> graph9(6, edges, 10);

    cout << "Starting BFS from vertex 0..." << endl;
    Tree bfsTree = graph9.bfs(0);

    cout << "BFS Tree root: " << bfsTree.getRoot() << endl;
    cout << "Expected: 0" << endl;

    cout << "Number of vertices in BFS tree: " << bfsTree.getNumberOfVerticesFound() << endl;
    cout << "Expected: 6" << endl;

    cout << "Parent of vertex 1: " << bfsTree.getParent(1) << endl;
    cout << "Expected: 0" << endl;

    cout << "Search order: ";
    vector<int> searchOrder = bfsTree.getSearchOrders();
    for (int v : searchOrder) cout << v << " ";
    cout << endl;
    cout << "Expected: 0 1 2 3 4 5 (level-by-level order)" << endl;

    cout << "Path from 0 to 5: ";
    vector<int> path = bfsTree.getPath(5);
    for (int v : path) cout << v << " ";
    cout << endl;
    cout << "Expected: 0 2 5" << endl;

    cout << endl;
}

void testPrintFunctions() {
    cout << "=== Test 10: printEdges() and printAdjacencyMatrix() ===" << endl;

    int edges[][2] = {
        {0, 1}, {0, 2},
        {1, 0}, {1, 2},
        {2, 0}, {2, 1}
    };

    Graph<int> graph10(3, edges, 6);

    cout << "Edges:" << endl;
    graph10.printEdges();
    cout << "Expected: List of edges connecting vertices 0, 1, 2" << endl;

    cout << "\nAdjacency Matrix:" << endl;
    graph10.printAdjacencyMatrix();
    cout << "Expected: 3x3 matrix with 1s where edges exist" << endl;

    cout << endl;
}

void testClear() {
    cout << "=== Test 11: clear() ===" << endl;

    int edges[][2] = { {0, 1}, {1, 0}, {1, 2}, {2, 1} };
    Graph<int> graph11(3, edges, 4);

    cout << "Size before clear: " << graph11.getSize() << endl;
    cout << "Expected: 3" << endl;

    graph11.clear();

    cout << "Size after clear: " << graph11.getSize() << endl;
    cout << "Expected: 0" << endl;

    cout << endl;
}

void testEmptyGraph() {
    cout << "=== Test 12: Empty Graph ===" << endl;

    Graph<double> emptyGraph;

    cout << "Size of empty graph: " << emptyGraph.getSize() << endl;
    cout << "Expected: 0" << endl;

    cout << endl;
}

int main() {
    cout << "========================================" << endl;
    cout << "  COMPREHENSIVE GRAPH CLASS TESTING" << endl;
    cout << "========================================" << endl << endl;

    try {
        testEdge();
        testGraphConstructor1();
        testGraphConstructor2();
        testGraphConstructor3();
        testGraphConstructor4();
        testAddVertex();
        testAddEdge();
        testGetVertices();
        testDFS();
        testBFS();
        testPrintFunctions();
        testClear();
        testEmptyGraph();

        cout << "========================================" << endl;
        cout << "  ALL TESTS COMPLETED!" << endl;
        cout << "========================================" << endl;

    }
    catch (const exception& e) {
        cout << "ERROR: " << e.what() << endl;
        return 1;
    }

    return 0;
}