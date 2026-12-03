#pragma once

#include <stdexcept>
#include <iostream>
#include "List.h"
#include "Util.h"

using std::runtime_error;
using std::cout;
using std::endl;

template <typename E>
class ArrayList : public List<E> {
private:
	E* elements;
	int max;
	int size;
	int pos;

	// NUEVO: duplica la capacidad cuando el arreglo se llena.
	// Duplicar (y no sumar de a uno) mantiene append en O(1) amortizado.
	void expand() {
		int newMax = max * 2;
		E* newElements = new E[newMax];
		for (int i = 0; i < size; i++) {
			newElements[i] = elements[i];
		}
		delete[] elements;
		elements = newElements;
		max = newMax;
	}
public:
	ArrayList(int max = DEFAULT_MAX) {
		if (max < 1) {
			throw runtime_error("Invalid max size");
		}
		elements = new E[max];
		this->max = max;
		size = pos = 0;
	}
	~ArrayList() {
		delete[] elements;
	}
	void insert(E element) {
		if (size == max) {
			expand();   // MODIFICADO
		}
		for (int i = size - 1; i >= pos; i--) {
			elements[i + 1] = elements[i];
		}
		elements[pos] = element;
		size++;
	}
	void append(E element) {
		if (size == max) {
			expand();   // MODIFICADO
		}
		elements[size] = element;
		size++;
	}
	void setElement(E element) {
		if (size == 0) {
			throw runtime_error("List is empty");
		}
		if (pos == size) {
			throw runtime_error("No current element");
		}
		elements[pos] = element;
	}
	E remove() {
		if (size == 0) {
			throw runtime_error("List is empty");
		}
		if (pos == size) {
			throw runtime_error("No current element");
		}
		E result = elements[pos];
			for (int i = pos; i < size - 1; i++) {
				elements[i] = elements[i + 1];
			}
		size--;
		return result;
	}
	void clear() {
		size = pos = 0;
	}
	E getElement() {
		if (size == 0) {
			throw runtime_error("List is empty");
		}
		if (pos == size) {
			throw runtime_error("No current element");
		}
		return elements[pos];
	}
	void goToStart() {
		pos = 0;
	}
	void goToEnd() {
		pos = size;
	}
	void goToPos(int pos) {
		if (pos < 0 || pos > size) {
			throw runtime_error("Index out of bounds");
		}
		this->pos = pos;
	}
	void next() {
		if (pos < size) {
			pos++;
		}
	}
	void previous() {
		if (pos > 0) {
			pos--;
		}
	}
	bool atStart() {
		return pos == 0;
	}
	bool atEnd() {
		return pos == size;
	}
	int getPos() {
		return pos;
	}
	int getSize() {
		return size;
	}
	void print() {
		cout << "[ ";
		for (int i = 0; i < size; i++) {
			cout << elements[i];
			if (i < size - 1) {
				cout << ", ";
			}
		}
		cout << " ]" << endl;
	}
};

