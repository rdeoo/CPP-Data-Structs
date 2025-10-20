#pragma once

/*
* Author: Rohan Deo ( A01358820 )
*/

template <typename T>
class TreeNode
{
public:
	TreeNode(T element)
		: element(element) , left(nullptr) , right(nullptr)
	{

	};					// Creates a TreeNode with the specified element 

	T element;          // Element contained in the node
	TreeNode<T>* left;  // Pointer to left child
	TreeNode<T>* right; // Pointer to right child
};