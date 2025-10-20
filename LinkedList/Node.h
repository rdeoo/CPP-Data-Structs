#pragma once

/*
* Author: Rohan Deo ( A01358820 )
*/

template<typename T>
class Node
{
public:
	Node();  // Creates an empty Node 
	Node(T); // Creates a Node with the specified element

	T element;     // the element contained in the Node
	Node<T>* next; // pointer to the next Node
};

#include "Node_inc.h"
