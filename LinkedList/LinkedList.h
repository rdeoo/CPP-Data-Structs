#pragma once
#include "Node.h"
#include "Iterator.h"

/*
* Author: Rohan Deo ( A01358820 )
*/

template <typename T>
class LinkedList
{
public:
	LinkedList();              // (no-arg constructor) Creates a default linked list
	LinkedList(LinkedList&);   // (copy constructor) Copies the list to this list
	~LinkedList();             // (deconstructor) Destructs a linked list
	void addFirst(T);		   // Adds the element to the head of the list
	void addLast(T);		   // Adds the element to the tail of the list
	T getFirst() const;		   // Returns the first element in the list
	T getLast() const;		   // Returns the last element in the list
	T removeFirst();		   // Removes the first element from the list 
	T removeLast();			   // Removes the last element from the list
	void add(T);			   // Appends a new element at the end of this list
	void add(int, T);		   // Adds a new element at the specified index in this list
	void clear();			   // Removes all elements from this list
	bool contains(T) const;    // Returns true if this list contains the specified element
	T get(int) const;		   // Returns the element from this list at the specified index
	int indexOf(T) const;	   // Returns the index of the first matching element in this last
	bool isEmpty() const;	   // Returns true if this list contains no elements
	int lastIndexOf(T) const;  // Returns the index of the last matching element in this last
	void remove(T);			   // Removes the specified element from this list
	int getSize() const;       // Returns the number of elements in this list
	T removeAt(int);		   // Removes the element at the specified index and returns the removed element
	T set(int, T);			   // Sets the element at the specified index and returns the element being replaced
	Iterator<T> begin() const; // Returns an iterator for the first element in the list
	Iterator<T> end() const;   // Returns an iterator that passes the last element in the list
	void print() const;		   // Prints elements in list
	
private:
	Node<T>* head; // The head of the list
	Node<T>* tail; // The tail of the list
	int size;	   // The size of the list
};

#include "LinkedList_inc.h"