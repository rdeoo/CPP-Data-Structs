#pragma once

/*
* Author: Rohan Deo ( A01358820 )
*/

#include "TreeNode.h"
#include "BST.h"
#include <vector>

using namespace std; 

template <typename T>
class Iterator
{
	template <typename U>        
	friend class BST;            // BST<U> can access private members of Iterator<T>

public:
	Iterator(TreeNode<T>*);	       // Constructs an iterator with a specified pointer
	Iterator operator++();	   // Obtains the iterator for the next pointer
	T operator*();			       // Returns the element pointed by the iterator
	bool operator==(const Iterator<T>&); // Returns true if this iterator is the same as itr        <-- NOTE: MADE CONST TO USE IN LOOPS -->
	bool operator!=(const Iterator<T>&); // Returns true if this iterator is different from itr     <-- NOTE: MADE CONST TO USE IN LOOPS -->
private:
	int current; // Current pointer in the iterator
	vector<T> v; // Auxiliary storage for the elements in the tree
};

#include "Iterator_inc.h"

