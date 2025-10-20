#pragma once

/*
* Author: Rohan Deo ( A01358820 )
*/

#include <iostream>
#include <stack>
#include <stdexcept>

using namespace std;

// Creates a default binary tree
template <typename T>
BST<T>::BST()
	: root(nullptr) , size(0)
{

}

// Creates a binary tree from an array of objects
template <typename T>
BST<T>::BST(T elements[], int arraySize)
	: root(nullptr) , size(0)
{
	if(arraySize == 0) throw invalid_argument("Array is empty"); 
	
	for(int i = 0; i < arraySize; i++)
	{
		insert(elements[i]); 
	}
}

// (copy constructor) Copies tree to this tree
template <typename T>
BST<T>::BST(const BST<T>& tree)
	: root(nullptr) , size(0)
{	
	if(tree.root == nullptr) throw invalid_argument("Tree to copy from has no root"); 

	stack<TreeNode<T>*> treeNodeStack;

	treeNodeStack.push(tree.root);

	while(!treeNodeStack.empty())
	{
		TreeNode<T>* current = treeNodeStack.top();
		treeNodeStack.pop();

		insert(current->element); 

		// push right first in order to vist left then right due to stack ordering
		if(current->right != nullptr) treeNodeStack.push(current->right);

		if(current->left != nullptr) treeNodeStack.push(current->left);
	}
}

// (destructor) // destructs this tree
template <typename T>
BST<T>::~BST()
{
	clear(); 
}

// Returns true if the element is in the tree
template <typename T>
bool BST<T>::search(T element) const
{
	TreeNode<T>* current = root; 

	while(current != nullptr)
	{
		if(current->element == element)
			return true;
		else if(current->element > element)
			current = current->left;
		else
			current = current->right; 
	}

	return false; 
}

// Returns true if the element is inserted successfully
template <typename T>
bool BST<T>::insert(T element)
{
	if(root == nullptr)
	{
		root = createNewNode(element);
		size++; 
		return true; 
	}
	
	// Locate the parent node
	TreeNode<T>* parent = nullptr; 
	TreeNode<T>* current = root;

	while(current != nullptr)
	{
		if(element < current->element)
		{
			parent = current;
			current = current->left;
		}
		else if(element > current->element)
		{
			parent = current;
			current = current->right;
		}
		else
			return false; // Duplicate node not inserted
	}

	// Create the new node and attach it to the parent node
	if(element < parent->element)
		parent->left = createNewNode(element);
	else
		parent->right = createNewNode(element);

	size++;
	return true; // Element inserted
}

// Returns true if element is removed successfully
template <typename T>
bool BST<T>::remove(T element)
{
	// Locate the parent node
	TreeNode<T>* parent = nullptr;
	TreeNode<T>* current = root;

	while(current != nullptr)
	{	
		if(element == current->element)
		{
			// Case 1: current has no left child
			if(current->left == nullptr)
			{
				TreeNode<T>* currentRightChild = current->right; 

				if(parent == nullptr) root = currentRightChild;
				else
				{
					if(parent->left == current)
						parent->left = currentRightChild;
					else
						parent->right = currentRightChild;
				}

				delete current; 
				size--; 

				return true; 
			}
			else // Case 2: current has left child
			{	
				TreeNode<T>* parentOfRightMost = nullptr; 
				TreeNode<T>* rightMost = current->left; 
				
				// Find rightMost node and parentOfRightMost node
				while(rightMost->right != nullptr)
				{
					parentOfRightMost = rightMost; 
					rightMost = rightMost->right;
				}

				current->element = rightMost->element; 

				if(rightMost == current->left)
					current->left = rightMost->left;
				else if(rightMost->left != nullptr)
					parentOfRightMost->right = rightMost->left;
				else
					parentOfRightMost->right = nullptr; 

				delete rightMost; 
				size--; 

				return true; 
			}
		}
		else if(element < current->element)
		{
			parent = current;
			current = current->left;
		}
		else if(element > current->element)
		{
			parent = current;
			current = current->right;
		}
	}

	return false; // element not found
}

// Prints the nodes in inorder traversal
template <typename T>
void BST<T>::inorder() const
{	
	if(root == nullptr) return;

	stack<TreeNode<T>*> treeNodeStack; 

	TreeNode<T>* current = root;

	while(current != nullptr || !treeNodeStack.empty())
	{	
		// visit left side
		while(current != nullptr)
		{
			treeNodeStack.push(current); 
			current = current->left; 
		}

		TreeNode<T>* topTreeNode = treeNodeStack.top(); 
		treeNodeStack.pop(); 

		cout << topTreeNode->element << " ";

		// visit right side
		current = topTreeNode->right;
	}
}

// Prints the nodes in preorder traversal
template <typename T>
void BST<T>::preorder() const
{	
	if(root == nullptr) return;

	stack<TreeNode<T>*> treeNodeStack;

	treeNodeStack.push(root); 

	while(!treeNodeStack.empty())
	{
		TreeNode<T>* current = treeNodeStack.top(); 
		treeNodeStack.pop(); 

		cout << current->element << " ";

		// push right first in order to vist left then right due to stack ordering
		if(current->right != nullptr) treeNodeStack.push(current->right);

		if(current->left != nullptr) treeNodeStack.push(current->left);
	}
}

// Prints the nodes in postorder traversal
template <typename T>
void BST<T>::postorder() const
{	
	if(root == nullptr) return;

	stack<TreeNode<T>*> treeNodeStack;
	stack<TreeNode<T>*> reversedTreeNodeStack;

	treeNodeStack.push(root);

	while(!treeNodeStack.empty())
	{
		TreeNode<T>* current = treeNodeStack.top();
		treeNodeStack.pop();

		reversedTreeNodeStack.push(current); 

		// push left first, then right, so that when popped we get root -> right -> left
		if(current->left != nullptr) treeNodeStack.push(current->left);

		if(current->right != nullptr) treeNodeStack.push(current->right);
	}

	// printing out in postorder
	while(!reversedTreeNodeStack.empty())
	{
		TreeNode<T>* current = reversedTreeNodeStack.top(); 

		cout << current->element << " "; 

		reversedTreeNodeStack.pop(); 
	}
}

// Returns the number of nodes in the tree 
template <typename T>
int BST<T>::getSize() const
{
	return size; 
}

// Removes all nodes from the tree
template <typename T>
void BST<T>::clear()
{	
	if(root == nullptr) return;

	stack<TreeNode<T>*> treeNodeStack;
	stack<TreeNode<T>*> reversedTreeNodeStack;

	treeNodeStack.push(root);

	while(!treeNodeStack.empty())
	{
		TreeNode<T>* current = treeNodeStack.top();
		treeNodeStack.pop();

		reversedTreeNodeStack.push(current);

		// push left first, then right, so that when popped we get root -> right -> left
		if(current->left != nullptr) treeNodeStack.push(current->left);

		if(current->right != nullptr) treeNodeStack.push(current->right);
	}

	// deleting in postorder
	while(!reversedTreeNodeStack.empty())
	{
		TreeNode<T>* current = reversedTreeNodeStack.top();

		delete current; 

		reversedTreeNodeStack.pop();
	}

	root = nullptr;
	size = 0; 
}

// Returns the path of nodes from the root leading to the node that contains the element. The element may not be in the tree
template <typename T>
vector<TreeNode<T>*>* BST<T>::path(T element)
{	
	vector<TreeNode<T>*>* pathList = new vector<TreeNode<T>*>();

	TreeNode<T>* current = root; 

	while(current != nullptr)
	{
		if(current->element == element)
		{	
			pathList->push_back(current);
			return pathList;
		}
		else if(current->element < element)
		{
			pathList->push_back(current); 
			current = current->right; 
		}
		else if(current->element > element)
		{
			pathList->push_back(current); 
			current = current->left; 
		}
	}

	// if not found clear list and return it empty
	pathList->clear(); 
	return pathList; 
}

// Returns an iterator for the first element in the list
template <typename T>
Iterator<T> BST<T>::begin() const 
{
	return Iterator<T>(root);
}

// Returns an iterator that passes the last element in the list
template <typename T>
Iterator<T> BST<T>::end() const 
{
	Iterator<T> itr(root);
	itr.current = itr.v.size();  // move past the last element
	return itr;
}

// Returns the count of nodes in binary tree
template <typename T>
int BST<T>::count()
{
	stack<TreeNode<T>*> treeNodeStack;

	TreeNode<T>* current = root;

	int count = 0; 

	while(current != nullptr || !treeNodeStack.empty())
	{
		// visit left side
		while(current != nullptr)
		{
			treeNodeStack.push(current);
			current = current->left;
		}

		TreeNode<T>* topTreeNode = treeNodeStack.top();
		treeNodeStack.pop();

		count++; 

		// visit right side
		current = topTreeNode->right;
	}

	return count; 
}

// Creates a new TreeNode for the specific element
template <typename T>
TreeNode<T>* BST<T>::createNewNode(T element)
{
	TreeNode<T>* newNode = new TreeNode<T>(element);
	return newNode; 
}
