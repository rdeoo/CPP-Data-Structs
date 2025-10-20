#pragma once

/*
* Author: Rohan Deo ( A01358820 )
*/

#include <stack>

using namespace std;

// Constructs an iterator with a specified pointer
template <typename T>
Iterator<T>::Iterator(TreeNode<T>* p)
{	
	stack<TreeNode<T>*> treeNodeStack;

	TreeNode<T>* currentNode = p;

	while(currentNode != nullptr || !treeNodeStack.empty())
	{
		// visit left side
		while(currentNode != nullptr)
		{
			treeNodeStack.push(currentNode);
			currentNode = currentNode->left;
		}

		TreeNode<T>* topTreeNode = treeNodeStack.top();
		treeNodeStack.pop();

		v.push_back(topTreeNode->element);

		// visit right side
		currentNode = topTreeNode->right;
	}

	// set to first element
	current = 0; 
}

// Obtains the iterator for the next pointer
template <typename T>
Iterator<T> Iterator<T>::operator++()
{
	current++; 
	return *this; 
}

// Returns the element pointed by the iterator
template <typename T>
T Iterator<T>::operator*()
{
	return v[current]; 
}

// Returns true if this iterator is the same as itr
template <typename T>
bool Iterator<T>::operator==(const Iterator<T>& itr)
{
	return current == itr.current; 
}

// Returns true if this iterator is different from itr
template <typename T>
bool Iterator<T>::operator!=(const Iterator<T>& itr)
{
	return current != itr.current;
}

