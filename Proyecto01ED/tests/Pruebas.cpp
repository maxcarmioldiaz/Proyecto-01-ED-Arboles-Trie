#include <iostream>
#include <string>
#include <stdexcept>
#include "../src/Logic/AVLTree.h"
#include "../src/Logic/AVLDictionary.h"
#include "../src/Logic/MaxHeap.h"
#include "../src/Logic/ArrayList.h"
#include "../src/Logic/DLinkedList.h"
#include "../src/Logic/SpanishText.h"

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

void probarAVL() {
    cout << "\n--- PRUEBAS AVL ---\n";

    AVLTree<int> arbol;
    comprobar("AVL empieza vacio", arbol.isEmpty());
    arbol.insert(20);
    arbol.insert(10);
    arbol.insert(30);
    comprobar("AVL contiene 10", arbol.contains(10));
    comprobar("AVL contiene 20", arbol.contains(20));
    comprobar("AVL no contiene 99", !arbol.contains(99));
    comprobar("AVL tiene tres elementos", arbol.getSize() == 3);
    comprobar("AVL encuentra el 30", arbol.find(30) == 30);

    arbol.remove(10);
    comprobar("AVL elimina el 10", !arbol.contains(10));
    comprobar("AVL queda con dos elementos", arbol.getSize() == 2);

    bool duplicado = false;
    try {
        arbol.insert(20);
    }
    catch (runtime_error&) {
        duplicado = true;
    }
    comprobar("AVL rechaza duplicados", duplicado);

    arbol.clear();
    comprobar("AVL se vacia correctamente", arbol.isEmpty());

    AVLTree<int> ll;
    ll.insert(30);
    ll.insert(20);
    ll.insert(10);
    comprobar("AVL insercion LL conserva datos", ll.contains(10) && ll.contains(20) && ll.contains(30));

    AVLTree<int> rr;
    rr.insert(10);
    rr.insert(20);
    rr.insert(30);
    comprobar("AVL insercion RR conserva datos", rr.contains(10) && rr.contains(20) && rr.contains(30));

    AVLTree<int> lr;
    lr.insert(30);
    lr.insert(10);
    lr.insert(20);
    comprobar("AVL insercion LR conserva datos", lr.contains(10) && lr.contains(20) && lr.contains(30));

    AVLTree<int> rl;
    rl.insert(10);
    rl.insert(30);
    rl.insert(20);
    comprobar("AVL insercion RL conserva datos", rl.contains(10) && rl.contains(20) && rl.contains(30));

    AVLTree<int> otro;
    otro.insert(40);
    otro.insert(20);
    otro.insert(60);
    otro.insert(10);
    otro.insert(30);
    otro.insert(50);
    otro.insert(70);
    comprobar("AVL siete elementos", otro.getSize() == 7);

    List<int>* ordenados = otro.getElements();
    int esperado[7] = {10, 20, 30, 40, 50, 60, 70};
    bool ordenCorrecto = ordenados->getSize() == 7;
    ordenados->goToStart();
    for (int i = 0; i < 7 && !ordenados->atEnd(); i++) {
        if (ordenados->getElement() != esperado[i]) {
            ordenCorrecto = false;
        }
        ordenados->next();
    }
    comprobar("AVL recorrido en orden", ordenCorrecto);
    delete ordenados;

    otro.remove(10);
    comprobar("AVL elimina una hoja", !otro.contains(10) && otro.getSize() == 6);
    otro.remove(20);
    comprobar("AVL elimina nodo con un hijo", !otro.contains(20) && otro.contains(30));
    otro.remove(60);
    comprobar("AVL elimina nodo con dos hijos", !otro.contains(60) && otro.contains(50) && otro.contains(70));

    bool inexistente = false;
    try {
        otro.remove(999);
    }
    catch (runtime_error&) {
        inexistente = true;
    }
    comprobar("AVL avisa si no encuentra elemento", inexistente);

    otro.clear();
    otro.insert(8);
    comprobar("AVL se puede reutilizar", otro.contains(8) && otro.getSize() == 1);
}

void probarDiccionario() {
    cout << "\n--- PRUEBAS DICCIONARIO AVL ---\n";

    AVLDictionary<int, string> diccionario;
    comprobar("Diccionario empieza vacio", diccionario.isEmpty());
    diccionario.insert(3, "tres");
    diccionario.insert(1, "uno");
    diccionario.insert(2, "dos");
    comprobar("Diccionario tiene tres claves", diccionario.getSize() == 3);
    comprobar("Diccionario encuentra clave", diccionario.contains(2));
    comprobar("Diccionario no encuentra clave", !diccionario.contains(9));
    comprobar("Diccionario obtiene valor", diccionario.getValue(1) == "uno");

    diccionario.setValue(2, "DOS");
    comprobar("Diccionario cambia valor", diccionario.getValue(2) == "DOS");
    comprobar("Diccionario no duplica al cambiar", diccionario.getSize() == 3);

    List<int>* claves = diccionario.getKeys();
    claves->goToStart();
    bool orden = claves->getSize() == 3;
    if (orden) {
        orden = claves->getElement() == 1;
        claves->next();
        orden = orden && claves->getElement() == 2;
        claves->next();
        orden = orden && claves->getElement() == 3;
    }
    comprobar("Diccionario entrega claves ordenadas", orden);
    delete claves;

    string eliminado = diccionario.remove(3);
    comprobar("Diccionario devuelve valor eliminado", eliminado == "tres");
    comprobar("Diccionario elimina clave", !diccionario.contains(3));
    diccionario.clear();
    comprobar("Diccionario se vacia", diccionario.isEmpty());
}

void probarHeap() {
    cout << "\n--- PRUEBAS MAXHEAP ---\n";

    MaxHeap<int> heap(6);
    comprobar("Heap empieza vacio", heap.isEmpty());
    heap.insert(4);
    heap.insert(12);
    heap.insert(7);
    comprobar("Heap primero es el mayor", heap.first() == 12);
    comprobar("Heap tiene tres elementos", heap.getSize() == 3);
    comprobar("Heap extrae 12", heap.removeFirst() == 12);
    comprobar("Heap extrae 7", heap.removeFirst() == 7);
    comprobar("Heap extrae 4", heap.removeFirst() == 4);
    comprobar("Heap termina vacio", heap.isEmpty());

    bool errorVacio = false;
    try {
        heap.removeFirst();
    }
    catch (runtime_error&) {
        errorVacio = true;
    }
    comprobar("Heap avisa si esta vacio", errorVacio);

    heap.insert(2);
    heap.insert(9);
    heap.clear();
    comprobar("Heap clear elimina elementos", heap.getSize() == 0);

    MaxHeap<int> otro(3);
    otro.insert(1);
    otro.insert(2);
    otro.insert(3);
    bool errorLleno = false;
    try {
        otro.insert(4);
    }
    catch (runtime_error&) {
        errorLleno = true;
    }
    comprobar("Heap avisa cuando esta lleno", errorLleno);

    MaxHeap<int> top(5);
    top.insert(5);
    top.insert(1);
    top.insert(8);
    top.insert(3);
    List<int>* mayores = top.removeTop(3);
    mayores->goToStart();
    bool mayorAMenor = mayores->getSize() == 3;
    if (mayorAMenor) {
        mayorAMenor = mayores->getElement() == 8;
        mayores->next();
        mayorAMenor = mayorAMenor && mayores->getElement() == 5;
        mayores->next();
        mayorAMenor = mayorAMenor && mayores->getElement() == 3;
    }
    comprobar("Heap top tres en orden", mayorAMenor);
    delete mayores;
    comprobar("Heap conserva el elemento restante", top.first() == 1);

    int numeros[4] = {2, 9, 4, 7};
    MaxHeap<int> monticulo(4);
    monticulo.heapify(numeros, 4);
    comprobar("Heapify encuentra el mayor", monticulo.first() == 9);
    comprobar("Heapify conserva cuatro elementos", monticulo.getSize() == 4);

    MaxHeap<Pair<int, string>> frecuencias(3);
    frecuencias.insert(Pair<int, string>(2, "gato"));
    frecuencias.insert(Pair<int, string>(5, "perro"));
    frecuencias.insert(Pair<int, string>(2, "casa"));
    comprobar("Heap por frecuencia primero perro", frecuencias.removeFirst().value == "perro");
    string primera = frecuencias.removeFirst().value;
    string segunda = frecuencias.removeFirst().value;
    comprobar("Heap conserva palabras empatadas", (primera == "gato" && segunda == "casa") || (primera == "casa" && segunda == "gato"));
}

void probarListas() {
    cout << "\n--- PRUEBAS LISTAS ---\n";

    ArrayList<int> lista(3);
    lista.append(5);
    lista.append(8);
    lista.goToStart();
    comprobar("ArrayList primer elemento", lista.getElement() == 5);
    lista.next();
    comprobar("ArrayList segundo elemento", lista.getElement() == 8);
    comprobar("ArrayList tiene dos elementos", lista.getSize() == 2);
    lista.clear();
    comprobar("ArrayList se vacia", lista.getSize() == 0);

    lista.append(10);
    lista.append(30);
    lista.goToPos(1);
    lista.insert(20);
    comprobar("ArrayList inserta en medio", lista.getElement() == 20 && lista.getSize() == 3);
    comprobar("ArrayList elimina del medio", lista.remove() == 20 && lista.getSize() == 2);
    lista.goToPos(1);
    comprobar("ArrayList mantiene ultimo dato", lista.getElement() == 30);

    bool llena = false;
    lista.append(40);
    try {
        lista.append(50);
    }
    catch (runtime_error&) {
        llena = true;
    }
    comprobar("ArrayList avisa si esta llena", llena);

    DLinkedList<int> doble;
    doble.append(3);
    doble.append(6);
    doble.goToStart();
    comprobar("DLinkedList primer elemento", doble.getElement() == 3);
    doble.next();
    comprobar("DLinkedList segundo elemento", doble.getElement() == 6);
    comprobar("DLinkedList tiene dos elementos", doble.getSize() == 2);
    doble.clear();
    comprobar("DLinkedList se vacia", doble.getSize() == 0);

    doble.append(10);
    doble.append(30);
    doble.goToPos(1);
    doble.insert(20);
    comprobar("DLinkedList inserta en medio", doble.getElement() == 20 && doble.getSize() == 3);
    comprobar("DLinkedList elimina del medio", doble.remove() == 20 && doble.getSize() == 2);
    doble.goToPos(1);
    comprobar("DLinkedList mantiene ultimo dato", doble.getElement() == 30);
}

void probarTexto() {
    cout << "\n--- PRUEBAS TEXTO ---\n";

    comprobar("Texto convierte mayusculas", toLowerCase('A') == 'a');
    comprobar("Texto normaliza PERRO", normalizeQuery("PERRO") == "perro");
    comprobar("Texto rechaza numeros", normalizeQuery("casa1") == "");
    comprobar("Texto reconoce letras", isLetter('z'));
    comprobar("Texto ignora signos", !isLetter('!'));
    comprobar("Texto codifica y decodifica", decodeWord(encodeWord("pan")) == "pan");

    string nino = "ni";
    nino += (char)0xF1;
    nino += "o";
    comprobar("Texto conserva la enie", decodeWord(encodeWord(nino)) == nino);
}

int main() {
    cout << "PRUEBAS DEL PROYECTO DE ED" << endl;
    probarAVL();
    probarDiccionario();
    probarHeap();
    probarListas();
    probarTexto();
    cout << "\n--- RESULTADOS ---" << endl;
    cout << "Aprobadas: " << aprobadas << endl;
    cout << "Fallidas: " << fallidas << endl;
    if (fallidas > 0) {
        return 1;
    }
    return 0;
}
