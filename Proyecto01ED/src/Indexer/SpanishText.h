#pragma once

#include <string>

using std::string;

// Funciones para trabajar con las palabras del archivo (codificacion ANSI).
const string ALPHABET = "a\xE1" "bcde\xE9" "fghi\xED" "jklmn\xF1" "o\xF3" "pqrstu\xFA\xFC" "vwxyz";

// Convierte una letra mayuscula a minuscula
inline unsigned char toLowerCase(unsigned char c) {
	if (c >= 'A' && c <= 'Z') {
		return c + 32;
	}
	if (c == 0xC1) return 0xE1;   // Á -> á
	if (c == 0xC9) return 0xE9;   // É -> é
	if (c == 0xCD) return 0xED;   // Í -> í
	if (c == 0xD3) return 0xF3;   // Ó -> ó
	if (c == 0xDA) return 0xFA;   // Ú -> ú
	if (c == 0xDC) return 0xFC;   // Ü -> ü
	if (c == 0xD1) return 0xF1;   // Ñ -> ñ
	return c;
}

// Devuelve la posicion de la letra en el alfabeto (de 1 a 33).
// Si no es una letra del espanol devuelve 0.
// La letra tiene que venir en minuscula.
inline int letterPosition(unsigned char c) {
	for (int i = 0; i < (int)ALPHABET.length(); i++) {
		if ((unsigned char)ALPHABET[i] == c) {
			return i + 1;
		}
	}
	return 0;
}

// Indica si el caracter es una letra del espanol (mayuscula o minuscula)
inline bool isLetter(unsigned char c) {
	return letterPosition(toLowerCase(c)) != 0;
}

// Cambia cada letra de la palabra por su posicion en el alfabeto.
// La palabra tiene que venir en minuscula y solo con letras.
inline string encodeWord(string word) {
	string result = "";
	for (int i = 0; i < (int)word.length(); i++) {
		result += (char)letterPosition((unsigned char)word[i]);
	}
	return result;
}

// Hace lo contrario de encodeWord: cambia cada posicion por su letra
inline string decodeWord(string code) {
	string result = "";
	for (int i = 0; i < (int)code.length(); i++) {
		int position = code[i];
		result += ALPHABET[position - 1];
	}
	return result;
}

// Prepara a minuscula lo que escribe el usuario para buscar.
// Si esta vacio o tiene algo que no sea letra
// devuelve "", porque esa palabra no puede estar en el indice.
inline string normalizeQuery(string text) {
	string result = "";
	for (int i = 0; i < (int)text.length(); i++) {
		unsigned char c = toLowerCase((unsigned char)text[i]);
		if (letterPosition(c) == 0) {
			return "";
		}
		result += (char)c;
	}
	return result;
}
