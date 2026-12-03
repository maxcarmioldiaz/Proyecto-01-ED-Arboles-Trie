#include <iostream>
#include "../src/Logic/TextIndexer.h"

using namespace std;

int aprobadas = 0;
int fallidas = 0;

void comprobar(string nombre, bool resultado) {
    if (resultado) {
        cout << "[OK] " << nombre << endl;
        aprobadas++;
    }
    else {
        cout << "[ERROR] " << nombre << endl;
        fallidas++;
    }
}

int main() {
    TextIndexer indice;

    indice.loadFile("prueba_basica.txt");

    comprobar("Carga tres lineas", indice.getLineCount() == 3);
    comprobar("Perro aparece tres veces", indice.getFrequency("perro") == 3);
    comprobar("Pan aparece una vez", indice.getFrequency("pan") == 1);
    comprobar("Casa no aparece", indice.getFrequency("casa") == 0);

    List<int>* lineas = indice.getLineIndexes("perro");
    comprobar("Perro aparece en dos lineas", lineas->getSize() == 2);
    delete lineas;

    List<string>* palabras = indice.getMatches("pan");
    comprobar("Prefijo pan encuentra dos palabras", palabras->getSize() == 2);
    delete palabras;

    List<string>* longitud = indice.getWordsByLength(3);
    longitud->goToStart();
    comprobar("Longitud tres encuentra pan",
        longitud->getSize() == 1 && longitud->getElement() == "pan");
    delete longitud;

    List<string>* top = indice.getTopWords(1);
    top->goToStart();
    comprobar("Perro es la palabra mas frecuente",
        top->getSize() == 1 && top->getElement() == "perro");
    delete top;

    List<string>* sinPrefijo = indice.getMatches("zzz");
    comprobar("Prefijo inexistente", sinPrefijo->getSize() == 0);
    delete sinPrefijo;

    List<int>* posiciones = indice.getLineIndexes("perro");
    bool lineasCorrectas = posiciones->getSize() == 2;

    if (lineasCorrectas) {
        posiciones->goToStart();
        lineasCorrectas = posiciones->getElement() == 0;
        posiciones->next();
        lineasCorrectas = lineasCorrectas && posiciones->getElement() == 2;
    }

    comprobar("Perro esta en las lineas 1 y 3", lineasCorrectas);
    delete posiciones;

    indice.loadFile("prueba_vacio.txt");
    comprobar("Archivo vacio tiene cero lineas", indice.getLineCount() == 0);
    comprobar("Archivo vacio no tiene perro", indice.getFrequency("perro") == 0);

    indice.loadFile("prueba_basica.txt");
    comprobar("Se puede cargar otro archivo", indice.getFrequency("perro") == 3);

    indice.loadIgnoreList("ignorar.txt");
    comprobar("Perro esta en ignorar", indice.isIgnored("perro"));


    List<string>* topSinPerro = indice.getTopWords(10);
    bool sinPerro = true;

    topSinPerro->goToStart();

    while (!topSinPerro->atEnd()) {
        if (topSinPerro->getElement() == "perro") {
            sinPerro = false;
        }
        topSinPerro->next();
    }

    comprobar("Top no incluye perro", sinPerro);
    delete topSinPerro;

    indice.loadFile("recarga2.txt");
    comprobar("Recarga encuentra gato", indice.getFrequency("gato") == 1);
    comprobar("Recarga elimina perro", indice.getFrequency("perro") == 0);

    bool archivoGrande = false;

    try {
        indice.loadFile("prueba_grande.txt");
        archivoGrande = indice.getLineCount() == 1100;
    }
    catch (runtime_error& error) {
        cout << "Error archivo grande: " << error.what() << endl;
    }

    comprobar("Archivo de 1100 lineas", archivoGrande);

    cout << endl;
    cout << "Aprobadas: " << aprobadas << endl;
    cout << "Fallidas: " << fallidas << endl;

    return 0;
}