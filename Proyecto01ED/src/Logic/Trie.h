#pragma once

#include <iostream>
#include <stdexcept>
#include <string>
#include "TrieNode.h"

using std::runtime_error;
using std::string;

class Trie{
private:
	TrieNode* root;

	TrieNode* findNode(string prefix) {
		TrieNode* current = root;
		for (char c : prefix) {
			if (!current->contains(c)) {
				return nullptr;
			}
			current = current->getChild(c);
		}
		return current;
	}
	void clearAux(TrieNode* current) {
		List<char>* children = current->getChildren();
		children->goToStart();
		while (!children->atEnd()) {
			clearAux(current->getChild(children->getElement()));
			children->next();
		}
		delete children;
		delete current;
	}
	void getMatchesAux(TrieNode* current, string prefix, List<string>* matches) {
		if (current->isFinal)
			matches->append(prefix);
		List<char>* children = current->getChildren();
		children->goToStart();
		while (!children->atEnd()) {
			char c = children->getElement();
			TrieNode* childPointer = current->getChild(c);
			getMatchesAux(childPointer, prefix + c, matches);
			children->next();
		}
	}
public:
	Trie() {
		root = new TrieNode();
	}
	~Trie() {
		clear();
		delete root;
	}
	bool containsPrefix(string prefix) {
		TrieNode* current = findNode(prefix);
		return current != nullptr;
	}
	bool containsWord(string word) {
		TrieNode* current = findNode(word);
		return current != nullptr && current->isFinal;
	}
	int prefixCount(string prefix) {
		TrieNode* current = findNode(prefix);
		return current == nullptr ? 0 : current->prefixCount;
	}
	void insert(string word) {
		if (containsWord(word))
			throw runtime_error("Duplicated word");
		TrieNode* current = root;
		for (char c : word) {
			current->prefixCount++;
			if (!current->contains(c))
				current->addChild(c);
			current = current->getChild(c);
		}
		current->prefixCount++;
		current->isFinal = true;
	}
	void remove(string word) {
		if (!containsWord(word))
			throw runtime_error("Word not found");
		TrieNode* current = root;
		for (char c : word) {
			TrieNode* child = current->getChild(c);
			current->prefixCount--;
			if (child->prefixCount == 1)
				current->removeChild(c);
			if (current->prefixCount == 0)
				delete current;
			current = child;
		}
		current->prefixCount--;
		current->isFinal = false;
		if (current->prefixCount == 0)
			delete current;
	}
	void clear() {
		clearAux(root);
		root = new TrieNode();
	}
	List<string>* getmatches(string prefix) {
		List<string>* matches = new DLinkedList<string>();
		TrieNode* current = findNode(prefix);
		if (current != nullptr)
			getMachesAux(current, prefix, matches);
		return matches;
	}
	int getSize() {
		return root->prefixCount;
	}
};

