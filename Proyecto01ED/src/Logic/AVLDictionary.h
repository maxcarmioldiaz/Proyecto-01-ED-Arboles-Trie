#pragma once

#include <stdexcept>
#include "AVLTree.h"
#include "Pair.h"
#include "Dictionary.h"

using std::runtime_error;


template <typename K, typename V>
class AVLDictionary : public Dictionary<K, V> {
private:
	AVLTree<Pair<K, V>>* pairs;

public:
	AVLDictionary() {
		pairs = new AVLTree<Pair<K, V>>();
	}
	~AVLDictionary() {
		delete pairs;
	}
	void insert(K key, V value) {
		Pair<K, V> p(key, value);
		pairs->insert(p);           // lanza excepcion si la llave ya existe
	}
	V remove(K key) {
		Pair<K, V> p(key, V());   // V() evita copiar un valor sin inicializar
		p = pairs->remove(p);       // lanza excepcion si la llave no existe
		return p.value;
	}
	V getValue(K key) {
		Pair<K, V> p(key, V());   // V() evita copiar un valor sin inicializar
		p = pairs->find(p);         // find devuelve el par guardado, con su valor
		return p.value;
	}
	void setValue(K key, V value) {
		remove(key);
		insert(key, value);
	}
	bool contains(K key) {
		Pair<K, V> p(key, V());   // V() evita copiar un valor sin inicializar
		return pairs->contains(p);
	}
	void clear() {
		pairs->clear();
	}
	bool isEmpty() {
		return pairs->isEmpty();
	}
	// Las llaves salen ordenadas porque getElements recorre el AVL en orden
	List<K>* getKeys() {
		List<Pair<K, V>>* elements = pairs->getElements();
		List<K>* keys = new DLinkedList<K>();
		for (elements->goToStart(); !elements->atEnd(); elements->next()) {
			keys->append(elements->getElement().key);
		}
		delete elements;
		return keys;
	}
	List<V>* getValues() {
		List<Pair<K, V>>* elements = pairs->getElements();
		List<V>* values = new DLinkedList<V>();
		for (elements->goToStart(); !elements->atEnd(); elements->next()) {
			values->append(elements->getElement().value);
		}
		delete elements;
		return values;
	}
	int getSize() {
		return pairs->getSize();
	}
	void print() {
		pairs->print();
	}
};
