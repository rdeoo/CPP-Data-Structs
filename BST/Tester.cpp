#include <iostream>
#include "BST.h"
#include "Iterator.h"

using namespace std;

int main() 
{
    cout << "BST Test" << endl;

    int arr[] = { 50, 30, 70, 20, 40, 60, 80 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Create BST from array
    BST<int> tree(arr, n);

    cout << "Inorder traversal: ";
    tree.inorder();   // Expected: 20 30 40 50 60 70 80
    cout << endl;

    cout << "Preorder traversal: ";
    tree.preorder();  // Expected: 50 30 20 40 70 60 80
    cout << endl;

    cout << "Postorder traversal: ";
    tree.postorder(); // Expected: 20 40 30 60 80 70 50
    cout << endl;

    cout << "Tree size: " << tree.getSize() << endl; // Expected: 7
    cout << "Node count using count(): " << tree.count() << endl; // Expected: 7

    cout << "Search 40: " << (tree.search(40) ? "Found" : "Not Found") << endl; // Expected: Found
    cout << "Search 90: " << (tree.search(90) ? "Found" : "Not Found") << endl; // Expected: Not Found

    cout << "Inserting 25..." << endl;
    tree.insert(25);
    cout << "Inorder after insert: ";
    tree.inorder(); // Expected: 20 25 30 40 50 60 70 80
    cout << endl;

    cout << "Removing 30..." << endl;
    tree.remove(30);
    cout << "Inorder after remove: ";
    tree.inorder(); // Expected: 20 25 40 50 60 70 80
    cout << endl;
    cout << "Size after remove: " << tree.getSize();

    auto pathList = tree.path(60);
    
    if(pathList->empty()) 
    {
        cout << "Path to 60 not found." << endl;
    }
    else 
    {
        cout << "Path to 60: ";
        for(auto node : *pathList) cout << node->element << " ";
        cout << endl;
    }

    delete pathList; 

    cout << "Iterating over BST using Iterator: ";
    for (Iterator<int> it = tree.begin(); it != tree.end(); ++it) 
    {
        cout << *it << " ";
    }
    cout << endl;

    BST<int> treeCopy(tree);
    cout << "Copy of tree, inorder traversal: ";
    treeCopy.inorder();
    cout << endl << "Add to tree and see if it copies to treeCopy" << endl; 
    tree.insert(100); 
    cout << "treeCopy inorder traversal: ";
    treeCopy.inorder();
    cout << endl << "tree, inorder traversal: ";
    tree.inorder();
    cout << endl;

    tree.clear();
    cout << "After clearing, size: " << tree.getSize() << endl;

    return 0;
}
