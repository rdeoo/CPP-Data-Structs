#pragma once
#include "Node.h"

/*
* Author: Rohan Deo ( A01358820 )
*/

template <typename T>
class Iterator
{
public:
	Iterator(Node<T>*);							// Constructs an iterator with a specified pointer 
	Iterator<T> operator++();					// Obtains the iterator for the next pointer
	T& operator*();								// Returns the element from the node pointed by the iterator
	bool operator==(Iterator<T>&);				// Returns true if this iterator is the same as the iterator itr
	bool operator!=(const Iterator<T>&);  // Returns true if this iterator is different from the iterator itr <-- *** NEEDED TO MAKE CONST TO USE IN LOOPS *** -->
private:
	Node<T>* current; // Current pointer in the iterator
};

#include "Iterator_inc.h"

