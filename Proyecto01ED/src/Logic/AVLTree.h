#pragma once
#include <iostream>
#include <stdexcept>
#include "BSTNode.h"
#include "DLinkedList.h"

using std::runtime_error;
using std::cout;
using std::endl;

template <typename E>
class AVLTree {
private:
	BSTNode<E>* root;

	BSTNode<E>* insertAux(BSTNode<E>* current, E element) {
		if (current == nullptr)
			return new BSTNode<E>(element);
		if (element == current->element)
			throw runtime_error("Duplicated element.");
		if (element < current->element) {
			current->left = insertAux(current->left, element);
			return rebalanceLeft(current);
		}
		else {
			current->right = insertAux(current->right, element);
			return rebalanceRight(current);
		}
		return current;
	}
	BSTNode<E>* findNode(BSTNode<E>* current, E element) {
		if (current == nullptr)
			return nullptr;
		if (element == current->element)
			return current;
		if (element < current->element)
			return findNode(current->left, element);
		return findNode(current->right, element);
	}
	BSTNode<E>* removeAux(BSTNode<E>* current, E element, E& result) {
		if (current == nullptr)
			throw runtime_error("Element not found.");
		if (element < current->element) {
			current->left = removeAux(current->left, element, result);
			return rebalanceRight(current);
		}
		if (current->element < element) {
			current->right = removeAux(current->right, element, result);
			return rebalanceLeft(current);
		}
		// es igual
		result = current->element;
		if (current->childrenCount() == 0) {
			delete current;
			return nullptr;
		}
		// un hijo
		if (current->childrenCount() == 1) {
			BSTNode<E>* child = current->onlyChild();
			delete current;
			return child;
		}
		// dos hijos
		BSTNode<E>* successor = findMin(current->right);
		swapElements(current, successor);
		E dummy;
		current->right = removeAux(current->right, element, dummy);
		return rebalanceLeft(current); 
	}
	BSTNode<E>* findMin(BSTNode<E>* current) {
		while (current->left != nullptr)
			current = current->left;
		return current;
	}
	void swapElements(BSTNode<E>* n1, BSTNode<E>* n2) {
		E temp = n1->element;
		n1->element = n2->element;
		n2->element = temp;
	}
	void clearAux(BSTNode<E>* current) {
		if (current == nullptr)
			return;
		clearAux(current->left);
		clearAux(current->right);
		delete current;
	}
	void getElementsAux(BSTNode<E>* current, List<E>* elements) {
		if (current == nullptr)
			return;
		getElementsAux(current->left, elements);
		elements->append(current->element);
		getElementsAux(current->right, elements);
	}
	int getSizeAux(BSTNode<E>* current) {
		if (current == nullptr)
			return 0;
		return 1 + getSizeAux(current->left) + getSizeAux(current->right);
	}
	int height(BSTNode<E>* current) {
		if (current == nullptr) 
			return 0;
		int leftHeight = height(current->left);
		int rightHeight = height(current->right);
		return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);

	}
	BSTNode<E>* rotateRight(BSTNode<E>* current) {
		if (current == nullptr)
			throw runtime_error("Can't rotate right on null tree.");
		if (current->left == nullptr)
			throw runtime_error("Can't rotate right with null left child");
		BSTNode<E>* temp = current->left;  
		current->left = temp->right;
		temp->right = current;
		return temp;
	}
	BSTNode<E>* rotateLeft(BSTNode<E>* current) {
		if (current == nullptr)
			throw runtime_error("Can't rotate left on null tree.");
		if (current->right == nullptr)
			throw runtime_error("Can't rotate left with null right child");
		BSTNode<E>* temp = current->right;  
		current->right = temp->left;
		temp->left = current;
		return temp;
	}
	BSTNode<E>* rebalanceLeft(BSTNode<E>* current) {
		int leftHeight = height(current->left);
		int rightHeight = height(current->right);
		if (leftHeight > rightHeight + 1) {
			int leftLeftHeight = height(current->left->left);
			int leftRightHeight = height(current->left->right);  
			if (leftLeftHeight >= leftRightHeight) {
				return rotateRight(current);                      
			}
			else {
				current->left = rotateLeft(current->left);
				return rotateRight(current);                      
			}
		}
		return current;                                           
	}
	BSTNode<E>* rebalanceRight(BSTNode<E>* current) {
		int leftHeight = height(current->left);
		int rightHeight = height(current->right);
		if (rightHeight > leftHeight + 1) {
			int rightRightHeight = height(current->right->right);
			int rightLeftHeight = height(current->right->left);   
			if (rightRightHeight >= rightLeftHeight) {
				return rotateLeft(current);                      
			}
			else {
				current->right = rotateRight(current->right);
				return rotateLeft(current);
			}
		}
		return current;                                           
	}
	
public:
	AVLTree() {
		root = nullptr;
	}
	~AVLTree() {
		clear();
	}
	void insert(E element) {
		root = insertAux(root, element);
	}
	bool contains(E element) {
		return findNode(root, element) != nullptr;
	}
	E find(E element) {
		BSTNode<E>* result = findNode(root, element);
		if (result == nullptr)
			throw runtime_error("Element not found.");
		return result->element;
	}
	E remove(E element) {
		E result;
		root = removeAux(root, element, result);
		return result;
	}
	void clear() {
		clearAux(root);
		root = nullptr;
	}
	List<E>* getElements() {
		List<E>* elements = new DLinkedList<E>();
		getElementsAux(root, elements);
		return elements;
	}
	int getSize() {
		return getSizeAux(root);
	}
	bool isEmpty() {
		return root == nullptr;
	}
	void print() {
		List<E>* elements = getElements();
		elements->print();
		delete elements;
	}
};
