
#include <iostream>
#include <chrono>
#include "../src/Logic/TextIndexer.h"

using namespace std;

int main() {
    string archivos[4] = {
        "carga_100.txt",
        "carga_1100.txt",
        "carga_5000.txt",
        "carga_10000.txt"
    };

    for (int i = 0; i < 4; i++) {
        TextIndexer indice;

        auto inicio = chrono::steady_clock::now();

        indice.loadFile(archivos[i]);

        auto fin = chrono::steady_clock::now();

        double tiempo = chrono::duration<double, milli>(fin - inicio).count();

        cout << "Archivo: " << archivos[i] << endl;
        cout << "Lineas: " << indice.getLineCount() << endl;
        cout << "Frecuencia de perro: " << indice.getFrequency("perro") << endl;
        cout << "Tiempo de carga: " << tiempo << " ms" << endl << endl;
    }

    return 0;
}
