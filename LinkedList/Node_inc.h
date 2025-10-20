#pragma once

/*
* Author: Rohan Deo ( A01358820 )
*/

using namespace std;

// Creates an empty Node 
template <typename T>
Node<T>::Node()
	: element(), next(nullptr)
{

}

// Creates a Node with the specified element
template <typename T>
Node<T>::Node(T element)
	: element(element), next(nullptr)
{

}