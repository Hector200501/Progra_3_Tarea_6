#include "BST.h"
#include <algorithm>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

// Estructura para agrupar metricas BFS de un arbol
struct MetricasBFS {
    bool esCompleto;
    int anchoMaximoNodos;      // Maximo numero de nodos presentes en un nivel
    int anchoMaximoPosicional; // Amplitud maxima entre extremos (LeetCode style)
    int profundidadMinimaNodos; // Cantidad de nodos desde raiz hasta hoja mas cercana
    int profundidadMinimaAristas; // Cantidad de aristas (profundidad en nodos - 1)
};

/**
 * Determina si un arbol binario es completo utilizando EXCLUSIVAMENTE std::queue.
 * Un arbol es completo si todos los niveles excepto el ultimo estan llenos,
 * y los nodos del ultimo nivel estan lo mas a la izquierda posible.
 * Enfoque: en un recorrido por niveles con cola, despues de encontrar el primer
 * puntero nulo, NINGUN nodo posterior en la cola puede ser no nulo.
 */
bool esArbolCompleto(Nodo* raiz) {
    if (raiz == nullptr) return true;

    queue<Nodo*> q;
    q.push(raiz);
    bool vistoNulo = false;

    while (!q.empty()) {
        Nodo* actual = q.front();
        q.pop();

        if (actual == nullptr) {
            vistoNulo = true;
        } else {
            // Si ya vimos un espacio vacio (nulo) y aparece un nodo valido,
            // significa que hay un hueco en el arbol por niveles -> NO es completo.
            if (vistoNulo) {
                return false;
            }
            q.push(actual->left);
            q.push(actual->right);
        }
    }

    return true;
}

/**
 * Calcula el ancho maximo del arbol (numero maximo de nodos en un nivel)
 * utilizando EXCLUSIVAMENTE std::queue.
 */
int calcularAnchoMaximo(Nodo* raiz, bool imprimirDetalle = false) {
    if (raiz == nullptr) return 0;

    queue<Nodo*> q;
    q.push(raiz);
    int maxAncho = 0;
    int nivel = 0;

    if (imprimirDetalle) {
        cout << "  [Detalle por niveles (ancho)]:" << endl;
    }

    while (!q.empty()) {
        int nivelSize = static_cast<int>(q.size());
        maxAncho = max(maxAncho, nivelSize);

        if (imprimirDetalle) {
            cout << "    Nivel " << nivel << ": " << nivelSize << " nodo(s) -> [ ";
        }

        for (int i = 0; i < nivelSize; i++) {
            Nodo* actual = q.front();
            q.pop();

            if (imprimirDetalle) {
                cout << actual->dato << " ";
            }

            if (actual->left) q.push(actual->left);
            if (actual->right) q.push(actual->right);
        }

        if (imprimirDetalle) {
            cout << "]" << endl;
        }
        nivel++;
    }

    return maxAncho;
}

/**
 * Calcula el ancho posicional maximo considerando huecos entre el nodo
 * mas a la izquierda y el nodo mas a la derecha por nivel (utilizando std::queue).
 */
int calcularAnchoPosicionalMaximo(Nodo* raiz) {
    if (raiz == nullptr) return 0;

    // std::queue que almacena el nodo y su indice de posicion (1-based en arbol binario completo)
    queue<pair<Nodo*, unsigned long long>> q;
    q.push({raiz, 0});
    unsigned long long maxAncho = 0;

    while (!q.empty()) {
        int nivelSize = static_cast<int>(q.size());
        unsigned long long primerIndice = q.front().second;
        unsigned long long ultimoIndice = primerIndice;

        for (int i = 0; i < nivelSize; i++) {
            auto [actual, idx] = q.front();
            q.pop();
            // Normalizamos restando primerIndice para evitar overflow en arboles profundos
            unsigned long long idxNorm = idx - primerIndice;
            ultimoIndice = idx;

            if (actual->left) q.push({actual->left, 2 * idxNorm});
            if (actual->right) q.push({actual->right, 2 * idxNorm + 1});
        }
        maxAncho = max(maxAncho, ultimoIndice - primerIndice + 1);
    }

    return static_cast<int>(maxAncho);
}

/**
 * Determina la profundidad minima utilizando EXCLUSIVAMENTE std::queue.
 * La profundidad minima es la distancia desde la raiz hasta la hoja mas cercana.
 * BFS garantiza encontrar la hoja mas superficial en tiempo minimo (early-stop).
 */
int calcularProfundidadMinima(Nodo* raiz) {
    if (raiz == nullptr) return 0;

    queue<Nodo*> q;
    q.push(raiz);
    int profundidad = 1; // Medida en cantidad de nodos en el camino

    while (!q.empty()) {
        int nivelSize = static_cast<int>(q.size());
        for (int i = 0; i < nivelSize; i++) {
            Nodo* actual = q.front();
            q.pop();

            // La primera hoja encontrada en BFS garantiza la profundidad minima
            if (actual->left == nullptr && actual->right == nullptr) {
                return profundidad;
            }

            if (actual->left) q.push(actual->left);
            if (actual->right) q.push(actual->right);
        }
        profundidad++;
    }

    return profundidad;
}

/**
 * Ejecuta y agrupa las metricas del Problema 4
 */
MetricasBFS analizarArbol(Nodo* raiz, bool imprimirDetalle = false) {
    MetricasBFS m;
    m.esCompleto = esArbolCompleto(raiz);
    m.anchoMaximoNodos = calcularAnchoMaximo(raiz, imprimirDetalle);
    m.anchoMaximoPosicional = calcularAnchoPosicionalMaximo(raiz);
    m.profundidadMinimaNodos = calcularProfundidadMinima(raiz);
    m.profundidadMinimaAristas = (m.profundidadMinimaNodos > 0) ? m.profundidadMinimaNodos - 1 : 0;
    return m;
}

void imprimirMetricas(const string& nombre, const MetricasBFS& m) {
    cout << "Arbol: " << nombre << endl;
    cout << "  * Es completo:            " << (m.esCompleto ? "SI (Completo)" : "NO (Incompleto)") << endl;
    cout << "  * Ancho maximo (nodos):   " << m.anchoMaximoNodos << endl;
    cout << "  * Ancho maximo (posic.):  " << m.anchoMaximoPosicional << endl;
    cout << "  * Profundidad minima:     " << m.profundidadMinimaNodos << " nodo(s) ("
         << m.profundidadMinimaAristas << " arista(s))" << endl;
    cout << endl;
}

// Helper para liberar memoria
void liberarArbol(Nodo* raiz) {
    if (!raiz) return;
    queue<Nodo*> q;
    q.push(raiz);
    while (!q.empty()) {
        Nodo* n = q.front();
        q.pop();
        if (n->left) q.push(n->left);
        if (n->right) q.push(n->right);
        delete n;
    }
}

int main() {
    cout << "========================================================\n";
    cout << "      PROBLEMA 4: BFS ITERATIVO AVANZADO (std::queue)   \n";
    cout << "========================================================\n\n";

    // ----------------------------------------------------
    // Caso 1: Arbol Binario Completo
    //             1
    //           /   \
    //          2     3
    //         / \   /
    //        4   5 6
    // ----------------------------------------------------
    Nodo* c1 = new Nodo(1);
    c1->left = new Nodo(2);
    c1->right = new Nodo(3);
    c1->left->left = new Nodo(4);
    c1->left->right = new Nodo(5);
    c1->right->left = new Nodo(6);

    MetricasBFS m1 = analizarArbol(c1, true);
    imprimirMetricas("Caso 1 (Arbol Completo: 6 nodos)", m1);
    liberarArbol(c1);

    // ----------------------------------------------------
    // Caso 2: Arbol Binario Incompleto (hueco en el ultimo nivel)
    //             1
    //           /   \
    //          2     3
    //           \   /
    //            5 6
    // ----------------------------------------------------
    Nodo* c2 = new Nodo(1);
    c2->left = new Nodo(2);
    c2->right = new Nodo(3);
    c2->left->right = new Nodo(5); // Falta c2->left->left!
    c2->right->left = new Nodo(6);

    MetricasBFS m2 = analizarArbol(c2, true);
    imprimirMetricas("Caso 2 (Arbol Incompleto con hueco)", m2);
    liberarArbol(c2);

    // ----------------------------------------------------
    // Caso 3: Arbol Desbalanceado con hoja superficial
    //             1
    //           /   \
    //          2     3
    //               / \
    //              4   5
    //                 / \
    //                6   7
    // Hoja mas superficial es 2 (profundidad 2 nodos = 1 arista).
    // Subarbol derecho llega a profundidad 4 nodos.
    // ----------------------------------------------------
    Nodo* c3 = new Nodo(1);
    c3->left = new Nodo(2); // Hoja superficial a nivel 1
    c3->right = new Nodo(3);
    c3->right->left = new Nodo(4);
    c3->right->right = new Nodo(5);
    c3->right->right->left = new Nodo(6);
    c3->right->right->right = new Nodo(7);

    MetricasBFS m3 = analizarArbol(c3, true);
    imprimirMetricas("Caso 3 (Desbalanceado: hoja superficial en nivel 1)", m3);
    liberarArbol(c3);

    // ----------------------------------------------------
    // Caso 4: Arbol Degenerado (Lista Enlazada)
    // 1 -> 2 -> 3 -> 4 -> 5
    // ----------------------------------------------------
    Nodo* c4 = new Nodo(1);
    c4->right = new Nodo(2);
    c4->right->right = new Nodo(3);
    c4->right->right->right = new Nodo(4);
    c4->right->right->right->right = new Nodo(5);

    MetricasBFS m4 = analizarArbol(c4);
    imprimirMetricas("Caso 4 (Degenerado / Lista de 5 nodos)", m4);
    liberarArbol(c4);

    // ----------------------------------------------------
    // Caso 5: BST del Ejercicio 1 (20 elementos)
    // ----------------------------------------------------
    BST bst;
    vector<int> datos = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35,
                         45, 55, 65, 75, 85, 5, 15, 22, 90, 1};
    for (int x : datos) bst.insertarNodo(x);

    MetricasBFS m5 = analizarArbol(bst.getRaiz(), true);
    imprimirMetricas("Caso 5 (BST con 20 elementos)", m5);

    // ----------------------------------------------------
    // Caso 6: Casos Limite
    // ----------------------------------------------------
    MetricasBFS mEmpty = analizarArbol(nullptr);
    imprimirMetricas("Caso 6a (Arbol Vacio nullptr)", mEmpty);

    Nodo* cSolo = new Nodo(99);
    MetricasBFS mSolo = analizarArbol(cSolo);
    imprimirMetricas("Caso 6b (Arbol con unico nodo raiz)", mSolo);
    delete cSolo;

    // ----------------------------------------------------
    // Justificacion formal requerida
    // ----------------------------------------------------
    cout << "========================================================\n";
    cout << "JUSTIFICACION FORMAL: POR QUE BFS ES EL ENFOQUE NATURAL\n";
    cout << "========================================================\n";
    cout << "1. Propiedad metrica de BFS (Distancia geodesica no decreciente):\n";
    cout << "   BFS expande los vertices en orden de distancia d(v) = profundidad(v).\n";
    cout << "   Todos los nodos de nivel k se procesan antes que los de nivel k+1.\n\n";
    cout << "2. Profundidad minima en O(d_min):\n";
    cout << "   Como BFS visita por capas, la PRIMERA hoja encontrada en la cola\n";
    cout << "   es necesariamente la de menor profundidad global.\n";
    cout << "   Se detiene inmediatamente sin explorar niveles inferiores (early exit).\n\n";
    cout << "3. Ancho maximo por particion de capas en O(N):\n";
    cout << "   La cola contiene en cada ronda exactamente los elementos de un nivel.\n";
    cout << "   El ancho de dicho nivel es simplemente q.size(), permitiendo hallar\n";
    cout << "   max_k |Nivel_k| de forma natural sin estructuras adicionales.\n\n";
    cout << "4. Verificacion de completitud en una sola pasada:\n";
    cout << "   En un arbol completo, la indexacion por niveles no permite huecos.\n";
    cout << "   Al encolar hijos izquierdo y derecho (incluso si son nullptr),\n";
    cout << "   la condicion se reduce a verificar que ningun nodo valido aparezca\n";
    cout << "   despues del primer nullptr.\n";

    return 0;
}
