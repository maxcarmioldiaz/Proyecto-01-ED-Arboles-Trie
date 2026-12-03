#pragma once

#include <fstream>
#include <stdexcept>
#include <string>
#include "ArrayList.h"
#include "DLinkedList.h"
#include "AVLDictionary.h"
#include "MaxHeap.h"
#include "Pair.h"
#include "SpanishText.h"
#include "Trie.h"

using std::ifstream;
using std::runtime_error;
using std::string;

// Clase que lee el archivo, guarda las lineas, llena el Trie
// y hace las consultas que pide el menu.
class TextIndexer {
private:
	Trie* trie;                               // palabras del archivo
	ArrayList<string>* lines;                 // lineas originales del archivo
	AVLDictionary<string, bool>* ignored;     // palabras de ignorar.txt

	// Separa una linea en palabras. Cada palabra sale en minuscula y codificada.
	List<string>* getWords(string line) {
		List<string>* words = new DLinkedList<string>();
		string word = "";
		for (int i = 0; i < (int)line.length(); i++) {
			unsigned char c = toLowerCase((unsigned char)line[i]);
			int position = letterPosition(c);
			if (position != 0) {
				// es una letra: se agrega a la palabra
				word += (char)position;
			}
			else {
				// no es letra: si habia una palabra, termina aqui
				if (word != "") {
					words->append(word);
					word = "";
				}
			}
		}
		// la ultima palabra de la linea
		if (word != "") {
			words->append(word);
		}
		return words;
	}

	// Revisa y codifica una palabra o prefijo que escribio el usuario
	string prepareQuery(string text) {
		string normalized = normalizeQuery(text);
		if (normalized == "") {
			throw runtime_error("La busqueda debe tener solo letras.");
		}
		return encodeWord(normalized);
	}

	// Crea una lista nueva con las palabras decodificadas y borra la original
	List<string>* decodeList(List<string>* codes) {
		List<string>* result = new DLinkedList<string>();
		codes->goToStart();
		while (!codes->atEnd()) {
			result->append(decodeWord(codes->getElement()));
			codes->next();
		}
		delete codes;
		return result;
	}

	// Si el archivo tiene saltos de linea de Windows, getline deja un '\r' al final
	string removeCarriageReturn(string line) {
		if (line != "" && line[line.length() - 1] == '\r') {
			line = line.substr(0, line.length() - 1);
		}
		return line;
	}

public:
	TextIndexer() {
		trie = new Trie();
		lines = new ArrayList<string>();
		ignored = new AVLDictionary<string, bool>();
	}
	~TextIndexer() {
		delete trie;
		delete lines;
		delete ignored;
	}

	// Lee el archivo y llena el Trie. Antes borra lo del archivo anterior.
	// Si el archivo no se puede abrir lanza runtime_error.
	void loadFile(string path) {
		ifstream file(path);
		if (!file.is_open()) {
			throw runtime_error("No se pudo abrir el archivo: " + path);
		}
		clear();
		string line;
		int lineNumber = 0;
		while (getline(file, line)) {
			line = removeCarriageReturn(line);
			lines->append(line);   // se guarda aunque este vacia para no perder la numeracion

			List<string>* words = getWords(line);
			words->goToStart();
			while (!words->atEnd()) {
				trie->insert(words->getElement(), lineNumber);
				words->next();
			}
			delete words;

			lineNumber++;
		}
		file.close();
	}

	// Lee las palabras a ignorar (una por linea).
	// Devuelve false si no encuentra el archivo; en ese caso no se ignora nada.
	bool loadIgnoreList(string path = "ignorar.txt") {
		ignored->clear();
		ifstream file(path);
		if (!file.is_open()) {
			return false;
		}
		string line;
		while (getline(file, line)) {
			line = removeCarriageReturn(line);
			List<string>* words = getWords(line);
			words->goToStart();
			while (!words->atEnd()) {
				string word = words->getElement();
				if (!ignored->contains(word)) {
					ignored->insert(word, true);
				}
				words->next();
			}
			delete words;
		}
		file.close();
		return true;
	}

	// Borra las palabras y las lineas del archivo actual.
	// La lista de ignorar.txt no se borra porque no depende del archivo.
	void clear() {
		trie->clear();

		//Libera la memoria utilizada por el ArrayList
		delete lines;
		lines = new ArrayList<string>();
	}

	// Cantidad de lineas del archivo
	int getLineCount() {
		return lines->getSize();
	}

	// Devuelve el texto original de una linea (0 = primera linea)
	string getLine(int index) {
		if (index < 0 || index >= lines->getSize()) {
			throw runtime_error("Numero de linea invalido.");
		}
		lines->goToPos(index);
		return lines->getElement();
	}

	// Cuantas veces aparece la palabra en el archivo (0 si no aparece)
	int getFrequency(string word) {
		return trie->getFrequency(prepareQuery(word));
	}

	// Lineas donde aparece la palabra, sin repetir
	List<int>* getLineIndexes(string word) {
		return trie->getLineIndexes(prepareQuery(word));
	}

	// Palabras que empiezan con el prefijo, en orden alfabetico
	List<string>* getMatches(string prefix) {
		List<string>* codes = trie->getMatches(prepareQuery(prefix));
		return decodeList(codes);
	}

	// Palabras que tienen exactamente esa cantidad de letras, en orden alfabetico
	List<string>* getWordsByLength(int length) {
		if (length < 1) {
			throw runtime_error("La cantidad de letras debe ser mayor que 0.");
		}
		List<string>* codes = trie->getWordsByLength(length);
		return decodeList(codes);
	}

	// Las n palabras mas usadas, de mayor a menor, sin las de ignorar.txt.
	// Si hay menos de n palabras devuelve las que haya.
	// La frecuencia de cada una se pide con getFrequency.
	List<string>* getTopWords(int n) {
		if (n < 1) {
			throw runtime_error("La cantidad de palabras debe ser mayor que 0.");
		}
		List<string>* words = trie->getAllWords();

		// El heap se crea del tamano de la cantidad de palabras para que no se llene
		int capacity = words->getSize();
		if (capacity < 1) {
			capacity = 1;
		}
		MaxHeap<Pair<int, string>> heap(capacity);

		// Se meten al heap los pares (frecuencia, palabra)
		words->goToStart();
		while (!words->atEnd()) {
			string word = words->getElement();
			if (!ignored->contains(word)) {
				Pair<int, string> p(trie->getFrequency(word), word);
				heap.insert(p);
			}
			words->next();
		}
		delete words;

		// Se sacan las n primeras: salen de mayor a menor frecuencia
		List<string>* top = new DLinkedList<string>();
		int count = 0;
		while (count < n && !heap.isEmpty()) {
			Pair<int, string> p = heap.removeFirst();
			top->append(decodeWord(p.value));
			count++;
		}
		return top;
	}

	// Indica si la palabra esta en ignorar.txt
	bool isIgnored(string word) {
		return ignored->contains(prepareQuery(word));
	}
};
