#pragma once

#include <iostream>
#include <stdexcept>
#include <string>
#include "TrieNode.h"
#include "List.h"
#include "ArrayList.h"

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

		delete children;
	}
	void getWordsByLengthAux(TrieNode* current, int length, string prefix, List<string>* words) {
		if (prefix.length() == length) {
			if (current->isFinal)
				words->append(prefix);

			return;
		}

		List<char>* children = current->getChildren();
		children->goToStart();
		while (!children->atEnd()) {
			char c = children->getElement();
			TrieNode* childPointer = current->getChild(c);
			getWordsByLengthAux(childPointer, length, prefix + c, words);
			children->next();
		}

		delete children;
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
	int getFrequency(string word) {
		TrieNode* current = findNode(word);
		return current == nullptr || !current->isFinal ? 0 : current->frequency;
	}
	List<int>* getLineIndexes(string word) {
		TrieNode* current = findNode(word);
		if (current == nullptr || !current->isFinal)
			return new ArrayList<int>(1); //si es nullptr o no es final retorna una lista vacia
		List<int>* indexes = new ArrayList<int>(current->apariciones->getSize());
		List<int>* apariciones = current->apariciones;
		apariciones->goToStart();
		while (!apariciones->atEnd()) {
			indexes->append(apariciones->getElement());
			apariciones->next();
		}

		return indexes;
	}
	List<string>* getWordsByLength(int length) {
		if (length <= 0)
			throw runtime_error("Length must be greater than zero.");
		List<string>* words = new DLinkedList<string>();
		getWordsByLengthAux(root, length, "", words);
		return words;
	}
	void insert(string word, int numeroLinea) {
		if (word.empty())
			throw runtime_error("Empty word");

		bool isNewWord = !containsWord(word);
		TrieNode* current = root;
		for (char c : word) {
			if (isNewWord)
				current->prefixCount++;

			if (!current->contains(c))
				current->addChild(c);

			current = current->getChild(c);
		}
		if (isNewWord)
			current->prefixCount++;
		current->isFinal = true;
		current->addOccurrence(numeroLinea);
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
			if (current->prefixCount == 0 && current != root)
				delete current;
			current = child;
		}
		current->prefixCount--;
		current->isFinal = false;
		if (current->prefixCount == 0)
			delete current;
		else {
			current->frequency = 0;
			current->apariciones->clear();
		}
	}
	void clear() {
		clearAux(root);
		root = new TrieNode();
	}
	List<string>* getMatches(string prefix) {
		List<string>* matches = new DLinkedList<string>();
		TrieNode* current = findNode(prefix);
		if (current != nullptr)
			getMatchesAux(current, prefix, matches);
		return matches;
	}
	int getSize() {
		return root->prefixCount;
	}
	List<string>* getAllWords() {
		return getMatches("");
	}
};