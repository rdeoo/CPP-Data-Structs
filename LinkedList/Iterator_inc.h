#pragma once

/*
* Author: Rohan Deo ( A01358820 )
*/

// Constructs an iterator with a specified pointer 
template <typename T>
Iterator<T>::Iterator(Node<T>* p)
	: current(p)
{

}

// Obtains the iterator for the next pointer
template <typename T>
Iterator<T> Iterator<T>::operator++()
{
	if(current != nullptr) current = current->next;
	return *this; 
}

// Returns the element from the node pointed by the iterator
template <typename T>
T& Iterator<T>::operator*()
{
	return current->element; 
}

// Returns true if this iterator is the same as the iterator itr
template <typename T>
bool Iterator<T>::operator==(Iterator<T>& itr)
{
	return current == itr.current; 
}

// Returns true if this iterator is different from the iterator itr
template <typename T>
bool Iterator<T>::operator!=(const Iterator<T>& itr)
{
	return current != itr.current; 
}

