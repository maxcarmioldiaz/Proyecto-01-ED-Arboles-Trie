#include <chrono>
#include <ctime>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include "src/Logic/TextIndexer.h"

#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

using std::cin;
using std::cout;
using std::endl;
using std::ifstream;
using std::ofstream;
using std::ostream;
using std::runtime_error;
using std::string;

const int OPTION_PREFIX = 1;
const int OPTION_WORD = 2;
const int OPTION_LENGTH = 3;
const int OPTION_TOP = 4;
const int OPTION_RELOAD = 5;
const int OPTION_EXIT = 6;

// cuando se cierra la entrada (ctrl+z)
class InputClosed : public runtime_error {
public:
	InputClosed() : runtime_error("Entrada cerrada") {}
};

// para que se vean bien las tildes y la ñ (archivos en ANSI)
void configureConsole() {
#ifdef _WIN32
	SetConsoleCP(1252);
	SetConsoleOutputCP(1252);
#endif
}

string trim(string text) {
	int start = 0;
	int end = (int)text.length() - 1;
	while (start <= end && (text[start] == ' ' || text[start] == '\t')) {
		start++;
	}
	while (end >= start && (text[end] == ' ' || text[end] == '\t' || text[end] == '\r')) {
		end--;
	}
	return text.substr(start, end - start + 1);
}

string readLine(string message) {
	cout << message;
	string line;
	if (!getline(cin, line)) {
		throw InputClosed();
	}
	return line;
}

int readInt(string message, int min, int max) {
	while (true) {
		string text = trim(readLine(message));
		bool valid = text != "" && text.length() <= 9;
		for (int i = 0; i < (int)text.length() && valid; i++) {
			if (text[i] < '0' || text[i] > '9') {
				valid = false;
			}
		}
		if (valid) {
			int number = std::stoi(text);
			if (number >= min && number <= max) {
				return number;
			}
		}
		cout << "  Dato invalido. Escriba un numero entre " << min << " y " << max << "." << endl;
	}
}

int readPositiveInt(string message) {
	return readInt(message, 1, 999999999);
}

bool readYesNo(string message) {
	while (true) {
		string text = trim(readLine(message));
		for (int i = 0; i < (int)text.length(); i++) {
			text[i] = (char)toLowerCase((unsigned char)text[i]);
		}
		if (text == "s" || text == "si") {
			return true;
		}
		if (text == "n" || text == "no") {
			return false;
		}
		cout << "  Responda s (si) o n (no)." << endl;
	}
}

// solo acepta letras
string readLetters(string message) {
	while (true) {
		string text = trim(readLine(message));
		string normalized = normalizeQuery(text);
		if (normalized != "") {
			return normalized;
		}
		cout << "  Escriba solo letras, sin espacios, numeros ni signos." << endl;
	}
}

bool fileExists(string name) {
	ifstream file(name);
	return file.is_open();
}

// nombre con fecha y hora, ej: 2026-12-03_09_15_42.txt
string makeOutputFileName() {
	time_t now = time(nullptr);
	tm local;
#ifdef _WIN32
	localtime_s(&local, &now);
#else
	localtime_r(&now, &local);
#endif
	char buffer[32];
	strftime(buffer, sizeof(buffer), "%Y-%m-%d_%H_%M_%S", &local);

	string base = buffer;
	string name = base + ".txt";
	int copy = 2;
	// si ya existe (mismo segundo) se le pone un numero
	while (fileExists(name)) {
		name = base + "_" + std::to_string(copy) + ".txt";
		copy++;
	}
	return name;
}

// out puede ser cout o un archivo

void writeLines(ostream& out, TextIndexer& indexer, string word, bool includeText) {
	List<int>* indexes = indexer.getLineIndexes(word);
	if (includeText) {
		indexes->goToStart();
		while (!indexes->atEnd()) {
			int index = indexes->getElement();
			out << "      Linea " << index + 1 << ": " << indexer.getLine(index) << "\n";
			indexes->next();
		}
	}
	else {
		out << "      Lineas: ";
		indexes->goToStart();
		while (!indexes->atEnd()) {
			out << indexes->getElement() + 1;
			indexes->next();
			if (!indexes->atEnd()) {
				out << ", ";
			}
		}
		out << "\n";
	}
	delete indexes;
}

void writeWordList(ostream& out, TextIndexer& indexer, List<string>* words,
                   bool numbered, bool includeText) {
	int position = 1;
	words->goToStart();
	while (!words->atEnd()) {
		string word = words->getElement();
		int frequency = indexer.getFrequency(word);
		out << "  ";
		if (numbered) {
			out << position << ". ";
		}
		out << word << " - " << frequency << (frequency == 1 ? " vez" : " veces") << "\n";
		if (includeText) {
			writeLines(out, indexer, word, true);
		}
		position++;
		words->next();
	}
}

void writePrefixResults(ostream& out, TextIndexer& indexer, string prefix, bool includeText) {
	out << "Consulta por prefijo: \"" << prefix << "\"\n";
	List<string>* words = indexer.getMatches(prefix);
	if (words->getSize() == 0) {
		out << "  No hay palabras que empiecen con \"" << prefix << "\".\n";
	}
	else {
		out << "  Palabras encontradas: " << words->getSize() << "\n";
		writeWordList(out, indexer, words, false, includeText);
	}
	delete words;
}

void writeWordResults(ostream& out, TextIndexer& indexer, string word, bool includeText) {
	out << "Buscar palabra: \"" << word << "\"\n";
	int frequency = indexer.getFrequency(word);
	if (frequency == 0) {
		out << "  La palabra \"" << word << "\" no aparece en el archivo.\n";
		return;
	}
	out << "  Aparece " << frequency << (frequency == 1 ? " vez" : " veces") << "\n";
	writeLines(out, indexer, word, includeText);
}

void writeLengthResults(ostream& out, TextIndexer& indexer, int length, bool includeText) {
	out << "Palabras de " << length << " letras\n";
	List<string>* words = indexer.getWordsByLength(length);
	if (words->getSize() == 0) {
		out << "  No hay palabras de " << length << " letras.\n";
	}
	else {
		out << "  Palabras encontradas: " << words->getSize() << "\n";
		writeWordList(out, indexer, words, false, includeText);
	}
	delete words;
}

void writeTopResults(ostream& out, TextIndexer& indexer, int n, bool includeText) {
	out << "Top " << n << " de palabras mas utilizadas\n";
	List<string>* words = indexer.getTopWords(n);
	if (words->getSize() == 0) {
		out << "  No hay palabras para mostrar.\n";
	}
	else {
		if (words->getSize() < n) {
			out << "  Solo hay " << words->getSize() << " palabras disponibles.\n";
		}
		writeWordList(out, indexer, words, true, includeText);
	}
	delete words;
}

struct Query {
	int option;
	string text;     // prefijo o palabra
	int number;      // cantidad de letras o tamano del top
	bool includeText;
};

void writeResults(ostream& out, TextIndexer& indexer, Query query) {
	switch (query.option) {
	case OPTION_PREFIX:
		writePrefixResults(out, indexer, query.text, query.includeText);
		break;
	case OPTION_WORD:
		writeWordResults(out, indexer, query.text, query.includeText);
		break;
	case OPTION_LENGTH:
		writeLengthResults(out, indexer, query.number, query.includeText);
		break;
	case OPTION_TOP:
		writeTopResults(out, indexer, query.number, query.includeText);
		break;
	}
}

void askOptionsAndShow(TextIndexer& indexer, Query query, string sourceFile) {
	query.includeText = readYesNo("Desea incluir el texto completo de las lineas? (s/n): ");
	cout << "Donde desea ver los resultados?" << endl;
	cout << "  1. Pantalla" << endl;
	cout << "  2. Archivo de texto" << endl;
	int destination = readInt("Opcion: ", 1, 2);

	if (destination == 1) {
		cout << endl;
		writeResults(cout, indexer, query);
		cout << endl;
		return;
	}

	string fileName = makeOutputFileName();
	ofstream file(fileName);
	if (!file.is_open()) {
		cout << "Error: no se pudo crear el archivo " << fileName << endl;
		return;
	}
	file << "Archivo analizado: " << sourceFile << "\n\n";
	writeResults(file, indexer, query);
	file.close();
	cout << "Resultados guardados en " << fileName << endl << endl;
}

void printWelcome() {
	cout << "==============================================================" << endl;
	cout << "  Indizador de texto con Tries" << endl;
	cout << "  Analiza un archivo de texto y permite buscar palabras por" << endl;
	cout << "  prefijo, por cantidad de letras, ver en que lineas aparecen" << endl;
	cout << "  y cuales son las palabras mas utilizadas." << endl;
	cout << "==============================================================" << endl;
}

int showMainMenu() {
	cout << "------------------ Menu principal ------------------" << endl;
	cout << "  1. Consulta por prefijo" << endl;
	cout << "  2. Buscar palabra" << endl;
	cout << "  3. Buscar por cantidad de letras" << endl;
	cout << "  4. Palabras mas utilizadas" << endl;
	cout << "  5. Cargar otro archivo" << endl;
	cout << "  6. Salir" << endl;
	return readInt("Opcion: ", 1, 6);
}

void topMenu(TextIndexer& indexer, string sourceFile) {
	while (true) {
		cout << "-------------- Palabras mas utilizadas --------------" << endl;
		cout << "  1. Ver top" << endl;
		cout << "  2. Regresar" << endl;
		int option = readInt("Opcion: ", 1, 2);
		if (option == 2) {
			return;
		}
		Query query;
		query.option = OPTION_TOP;
		query.number = readPositiveInt("Cantidad de palabras del top: ");
		askOptionsAndShow(indexer, query, sourceFile);
	}
}

// el nombre se usa tal cual, sin agregar extension
bool loadFromUser(TextIndexer& indexer, string& sourceFile) {
	string name = readLine("Nombre del archivo a analizar (con extension): ");
	if (name == "") {
		cout << "Error: no se escribio ningun nombre de archivo." << endl;
		return false;
	}
	try {
		auto start = std::chrono::steady_clock::now();
		indexer.loadFile(name);
		auto end = std::chrono::steady_clock::now();
		long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

		sourceFile = name;
		cout << "Archivo cargado: " << indexer.getLineCount() << " lineas en "
		     << ms << " ms." << endl << endl;
		return true;
	}
	catch (runtime_error& e) {
		cout << "Error: " << e.what() << endl;
		return false;
	}
}

int main() {
	configureConsole();
	printWelcome();

	TextIndexer indexer;
	string sourceFile;

	try {
		if (!indexer.loadIgnoreList("ignorar.txt")) {
			cout << "Aviso: no se encontro ignorar.txt; el top no excluira palabras." << endl;
		}

		// si no se puede abrir el archivo el programa termina
		if (!loadFromUser(indexer, sourceFile)) {
			return 1;
		}

		bool exit = false;
		while (!exit) {
			int option = showMainMenu();
			Query query;
			query.option = option;

			switch (option) {
			case OPTION_PREFIX:
				query.text = readLetters("Prefijo a buscar: ");
				askOptionsAndShow(indexer, query, sourceFile);
				break;
			case OPTION_WORD:
				query.text = readLetters("Palabra a buscar: ");
				askOptionsAndShow(indexer, query, sourceFile);
				break;
			case OPTION_LENGTH:
				query.number = readPositiveInt("Cantidad de letras: ");
				askOptionsAndShow(indexer, query, sourceFile);
				break;
			case OPTION_TOP:
				topMenu(indexer, sourceFile);
				break;
			case OPTION_RELOAD:
				// loadFile ya limpia lo del archivo anterior
				if (!loadFromUser(indexer, sourceFile)) {
					return 1;
				}
				break;
			case OPTION_EXIT:
				exit = true;
				break;
			}
		}
	}
	catch (InputClosed&) {
		cout << endl << "Se cerro la entrada." << endl;
	}
	catch (runtime_error& e) {
		cout << "Error inesperado: " << e.what() << endl;
		return 1;
	}

	cout << "Hasta luego." << endl;
	return 0;
}
