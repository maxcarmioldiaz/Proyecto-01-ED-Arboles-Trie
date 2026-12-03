#pragma once

#include <stdexcept>
#include <iostream>
#include "Util.h"
#include "ArrayList.h"
#include "Pair.h"

using std::cout;
using std::endl;
using std::runtime_error;

template <typename E>
class MaxHeap {
private:
	E* elements;
	int max;
	int size;

	int parent(int pos) {
		return (pos - 1) / 2;
	}
	int leftChild(int pos) {
		return pos * 2 + 1;
	}
	int rightChild(int pos) {
		return pos * 2 + 2;
	}
	bool isLeaf(int pos) {
		return leftChild(pos) >= size;
	}
	int maxChild(int pos) {
		int right = rightChild(pos);
		if (right < size && elements[right] > elements[leftChild(pos)]) {
			return right;
		}
		return leftChild(pos);
	}
	void siftUp(int pos) {
		while (pos > 0 && elements[pos] > elements[parent(pos)]) {
			swap(pos, parent(pos));
			pos = parent(pos);
		}
	}
	void siftDown(int pos) {
		while (!isLeaf(pos) && elements[maxChild(pos)] > elements[pos]) {
			int maxPos = maxChild(pos);
			swap(maxPos, pos);
			pos = maxPos;
		}
	}
	void swap(int pos1, int pos2) {
		E temp = elements[pos1];
		elements[pos1] = elements[pos2];
		elements[pos2] = temp;
	}

public:
	MaxHeap(const MaxHeap<E>&) = delete;
	void operator=(const MaxHeap<E>&) = delete;

	MaxHeap(int max = DEFAULT_MAX) {
		if (max < 1) {
			throw runtime_error("Invalid max size.");
		}
		elements = new E[max];
		this->max = max;
		size = 0;
	}
	~MaxHeap() {
		delete[] elements;
	}
	void insert(E element) {
		if (size == max) {
			throw runtime_error("Heap is full.");
		}
		elements[size] = element;
		siftUp(size);
		size++;
	}
	E first() {
		if (size == 0) {
			throw runtime_error("Heap is empty.");
		}
		return elements[0];
	}
	E removeFirst() {
		if (size == 0) {
			throw runtime_error("Heap is empty.");
		}
		return remove(0);
	}
	E remove(int pos) {
		if (pos < 0 || pos >= size) {
			throw runtime_error("Index out of bounds.");
		}
		swap(pos, size - 1);
		size--;
		if (pos < size) {
			siftUp(pos);
			siftDown(pos);
		}
		return elements[size];
	}
	void clear() {
		size = 0;
	}
	bool isEmpty() {
		return size == 0;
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
	void heapify(E* arr, int n) {
		if (n < 0 || n > max) {
			throw runtime_error("Array size exceeds heap capacity.");
		}
		for (int i = 0; i < n; i++) {
			elements[i] = arr[i];
		}
		size = n;
		for (int i = size - 1; i >= 0; i--) {
			siftDown(i);
		}
	}
	void merge(MaxHeap<E>* other) {
		if (other == this) {
			throw runtime_error("Cannot merge a heap with itself.");
		}
		if (size + other->size > max) {
			throw runtime_error("Not enough capacity to merge.");
		}
		for (int i = 0; i < other->size; i++) {
			insert(other->elements[i]);
		}
	}
	// Saca los n elementos mayores, de mayor a menor
	List<E>* removeTop(int n) {
		if (n < 1 || n > size) {
			throw runtime_error("Invalid top size.");
		}
		List<E>* result = new ArrayList<E>(n);
		for (int i = 0; i < n; i++) {
			result->append(removeFirst());
		}
		return result;
	}
};
