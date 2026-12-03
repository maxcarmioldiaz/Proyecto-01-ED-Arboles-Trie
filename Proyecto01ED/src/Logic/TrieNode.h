#pragma once

#include "AVLDictionary.h"
#include "List.h"
#include "DLinkedList.h"

class TrieNode{
public:
	int prefixCount;
	bool isFinal;
	Dictionary<char, TrieNode*>* children;
	List<int>* apariciones;
	int frequency;

	TrieNode() {
		prefixCount = 0;
		isFinal = false;
		children = new AVLDictionary<char, TrieNode*>();
		apariciones = new DLinkedList<int>();
		frequency = 0;
	}
	~TrieNode() {
		delete children;
		delete apariciones;
	}
	bool contains(char child) {
		return children->contains(child);
	}
	TrieNode* getChild(char child) {
		return children->getValue(child);
	}
	void addChild(char child) {
		children->insert(child, new TrieNode());
	}
	void removeChild(char child) {
		children->remove(child);
	}
	List<char>* getChildren() {
		List<char>* result = children->getKeys();
		return result;
	}
	void addOccurrence(int numeroLinea) {
		if (apariciones->getSize() == 0)
			apariciones->append(numeroLinea);
		else {
			apariciones->goToEnd();
			apariciones->previous();

			if (apariciones->getElement() != numeroLinea)
				apariciones->append(numeroLinea);
		}

		frequency++;
	}
};

