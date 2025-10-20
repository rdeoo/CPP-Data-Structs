#pragma once
#include <stdexcept>
#include <iostream>

/*
* Author: Rohan Deo ( A01358820 )
*/

using namespace std; 

// (no-arg constructor) Creates a default linked list
template <typename T>
LinkedList<T>::LinkedList()
	: head(nullptr) , tail(nullptr) , size(0)
{

}

// (copy constructor) Copies the list to this list
template <typename T>
LinkedList<T>::LinkedList(LinkedList<T>& list)
	: head(nullptr) , tail(nullptr) , size(0)
{
	Node<T>* current = list.head; 

	while(current != nullptr)
	{
		add(current->element); 
		current = current->next; 
	}
}

// (deconstructor) Destructs a linked list
template <typename T>
LinkedList<T>::~LinkedList()
{
	clear(); 
}

// Adds the element to the head of the list
template <typename T>
void LinkedList<T>::addFirst(T element)
{
	Node<T>* newNode = new Node<T>(element); 
	
	newNode->next = head;
	head = newNode; 

	size++; 

	if(tail == nullptr) tail = head; 
}

// Adds the element to the tail of the list
template <typename T>
void LinkedList<T>::addLast(T element)
{
	if(tail == nullptr) head = tail = new Node<T>(element);
	else
	{
		tail->next = new Node<T>(element); 
		tail = tail->next; 
	}

	size++; 
}

// Returns the first element in the list
template <typename T>
T LinkedList<T>::getFirst() const
{
	if(head == nullptr) throw runtime_error("The list is empty"); 
	return head->element; 
}

// Returns the last element in the list
template <typename T>
T LinkedList<T>::getLast() const
{	
	if(tail == nullptr) throw runtime_error("The list is empty");
	return tail->element; 
}

// Removes the first element from the list
template <typename T>
T LinkedList<T>::removeFirst()
{
	if(size == 0) throw runtime_error("The list is empty");

	Node<T>* temp = head; 
	head = head->next; 
	size--; 

	if(head == nullptr) tail = nullptr;

	T element = temp->element; 
	delete temp; 
	return element; 
}

// Removes the last element from the list
template <typename T>
T LinkedList<T>::removeLast()
{
	if(size == 0) throw runtime_error("The list is empty");
	else if(size == 1)
	{
		Node<T>* temp = head; 
		head = tail = nullptr; 
		size = 0; 

		T element = temp->element; 
		delete temp; 
		return element; 
	}
	else
	{
		Node<T>* current = head; 

		for(int i = 0; i < size - 2; i++) current = current->next;

		Node<T>* temp = tail; 
		tail = current; 
		tail->next = nullptr;
		size--; 

		T element = temp->element; 
		delete temp; 
		return element; 
	}
}

// Appends a new element at the end of this list
template <typename T>
void LinkedList<T>::add(T element)
{
	addLast(element); 
}

// Adds a new element at the specified index in this list
template <typename T>
void LinkedList<T>::add(int index, T element)
{
	if(index == 0) addFirst(element);
	else if(index >= size) addLast(element); 
	else
	{
		Node<T>* current = head; 

		for(int i = 1; i < index; i++)
		{
			current = current->next; 
		}

		Node<T>* temp = current->next; 
		current->next = new Node<T>(element);
		(current->next)->next = temp;
		size++;
	}
}

// Removes all elements from this list
template <typename T>
void LinkedList<T>::clear()
{
	Node<T>* current = head; 

	while(current != nullptr)
	{
		Node<T>* temp = current->next; 
		delete current; 
		current = temp; 
	}

	head = tail = nullptr; 
	size = 0; 
}

// Returns true if this list contains the specified element
template <typename T>
bool LinkedList<T>::contains(T element) const
{
	Node<T>* current = head; 

	while(current != nullptr)
	{
		if(current->element == element) return true;
		current = current->next; 
	}

	return false; 
}

// Returns the element from this list at the specified index
template <typename T>
T LinkedList<T>::get(int index) const
{	
	if(index < 0 || index >= size) throw out_of_range("Index out of range");

	Node<T>* current = head; 

	for(int i = 1; i <= index; i++) current = current->next;

	return current->element; 
}

// Returns the index of the first matching element in this last
template <typename T>
int LinkedList<T>::indexOf(T element) const
{
	Node<T>* current = head;
	int index = 0; 

	while(current != nullptr)
	{
		if(current->element == element) return index;

		current = current->next; 
		index++; 
	}

	return -1; 
}

// Returns true if this list contains no elements
template <typename T>
bool LinkedList<T>::isEmpty() const
{
	return size == 0; 
}

// Returns the index of the last matching element in this last
template <typename T>
int LinkedList<T>::lastIndexOf(T element) const
{
	Node<T>* current = head; 
	int loopIndex = 0; 
	int lastIndexOfElement = -1; 

	while(current != nullptr)
	{
		if(current->element == element) lastIndexOfElement = loopIndex;

		current = current->next; 
		loopIndex++; 
	}

	return lastIndexOfElement; 
}

// Removes the specified element from this list
// *** TODO : THIS IS O(N^2), NEED TO MAKE MORE EFFICENT ***
template <typename T>
void LinkedList<T>::remove(T element)
{
	//Node<T>* current = head;
	//int index = 0; 

	//while(current != nullptr)
	//{
	//	if(current->element == element)
	//	{
	//		removeAt(index);
	//		return; // removes at first occurance
	//	}

	//	current = current->next; 
	//	index++; 
	//}
	
	Node<T>* previous = nullptr; 
	Node<T>* current = head; 

	while(current != nullptr)
	{
		if(current->element == element)
		{
			Node<T>* temp = current; 

			// here we repoint our pointers based on where we are removing
			if(previous == nullptr) // we are removing at head
			{
				current = head = current->next; 
			}
			else // at middle or end 
			{
				previous->next = current->next; 
				current = current->next; 
			}

			// if element to remove was tail, we make the one before the new tail
			if(temp == tail) tail = previous; 

			// delete the memory
			delete temp; 
			size--; 
		}
		else
		{	
			// move forward
			previous = current; 
			current = current->next; 
		}
	}
}

// Returns the number of elements in this list
template <typename T>
int LinkedList<T>::getSize() const
{
	return size; 
}

// Removes the element at the specified index and returns the removed element
template <typename T>
T LinkedList<T>::removeAt(int index)
{
	if(index < 0 || index >= size) 
		throw out_of_range("Index out of range");
	else if(index == 0) 
		return removeFirst();
	else if(index == size - 1) 
		return removeLast();
	else
	{
		Node<T>* previous = head; 

		for(int i = 1; i < index; i++)
		{
			previous = previous->next; 
		}

		Node<T>* current = previous->next; 
		previous->next = current->next;
		size--; 

		T element = current->element; 
		delete current; 
		return element; 
	}
}

// Sets the element at the specified index and returns the element being replaced
template <typename T>
T LinkedList<T>::set(int index , T element) 
{	
	if(index < 0 || index >= size) throw out_of_range("Index out of range");

	Node<T>* current = head; 

	for(int i = 0; i < index; i++)	current = current->next; 
	
	T temp = current->element; 
	current->element = element; 
	return temp; 
}

// Returns an iterator for the first element in the list
template <typename T>
Iterator<T> LinkedList<T>::begin() const
{
	return Iterator<T>(head); 
}

// Returns an iterator that passes the last element in the list
template <typename T>
Iterator<T> LinkedList<T>::end() const
{
	return Iterator<T>(nullptr);
}

// Prints the elements in the list
template <typename T>
void LinkedList<T>::print() const
{
	/*Node<T>* current = head; 

	while(current != nullptr)
	{
		cout << endl << current->element << endl;
		current = current->next; 
	}*/

	for(Iterator<T> it = begin(); it != end(); ++it) cout << *it << " ";
	cout << endl;
}



  