#include "BST.h"
#include <algorithm>
#include <iostream>
#include <stack>
#include <vector>

using namespace std;

// Estructura para retornar el resultado del camino
struct ResultadoCamino {
    bool existe;
    vector<int> camino;
    int sumaObjetivo;
};

/**
 * Problema 3: DFS Iterativo Avanzado
 * Determina si existe un camino raiz-hoja cuya suma sea igual a K,
 * y devuelve dicho camino utilizando EXCLUSIVAMENTE std::stack.
 * Sin recursion.
 */
ResultadoCamino dfsCaminoSumaK(Nodo* raiz, int K) {
    if (raiz == nullptr) {
        return {false, {}, K};
    }

    // std::stack utilizado para el recorrido iterativo post-order
    stack<Nodo*> pila;
    Nodo* actual = raiz;
    Nodo* ultimoVisitado = nullptr;
    int sumaActual = 0;

    while (actual != nullptr || !pila.empty()) {
        if (actual != nullptr) {
            // Avanzar hacia la izquierda acumulando la suma
            pila.push(actual);
            sumaActual += actual->dato;
            actual = actual->left;
        } else {
            Nodo* tope = pila.top();
            // Si el subarbol derecho existe y aun no ha sido procesado
            if (tope->right != nullptr && ultimoVisitado != tope->right) {
                actual = tope->right;
            } else {
                // Llegamos al nodo en post-order: comprobamos si es hoja
                if (tope->left == nullptr && tope->right == nullptr) {
                    if (sumaActual == K) {
                        // En la pila residen exactamente los nodos del camino raiz -> hoja
                        vector<int> camino;
                        stack<Nodo*> temp = pila;
                        while (!temp.empty()) {
                            camino.push_back(temp.top()->dato);
                            temp.pop();
                        }
                        reverse(camino.begin(), camino.end());
                        return {true, camino, K};
                    }
                }
                // Backtracking: desapilar y restar el valor del acumulador
                ultimoVisitado = tope;
                sumaActual -= tope->dato;
                pila.pop();
            }
        }
    }

    return {false, {}, K};
}

/**
 * Variante que encuentra todos los caminos raiz-hoja cuya suma sea igual a K
 * utilizando exclusivamente std::stack.
 */
vector<vector<int>> dfsTodosLosCaminosSumaK(Nodo* raiz, int K) {
    vector<vector<int>> todosLosCaminos;
    if (raiz == nullptr) return todosLosCaminos;

    stack<Nodo*> pila;
    Nodo* actual = raiz;
    Nodo* ultimoVisitado = nullptr;
    int sumaActual = 0;

    while (actual != nullptr || !pila.empty()) {
        if (actual != nullptr) {
            pila.push(actual);
            sumaActual += actual->dato;
            actual = actual->left;
        } else {
            Nodo* tope = pila.top();
            if (tope->right != nullptr && ultimoVisitado != tope->right) {
                actual = tope->right;
            } else {
                if (tope->left == nullptr && tope->right == nullptr) {
                    if (sumaActual == K) {
                        vector<int> camino;
                        stack<Nodo*> temp = pila;
                        while (!temp.empty()) {
                            camino.push_back(temp.top()->dato);
                            temp.pop();
                        }
                        reverse(camino.begin(), camino.end());
                        todosLosCaminos.push_back(camino);
                    }
                }
                ultimoVisitado = tope;
                sumaActual -= tope->dato;
                pila.pop();
            }
        }
    }
    return todosLosCaminos;
}

// Helper para liberar memoria de arboles binarios generales de prueba
void liberarArbol(Nodo* raiz) {
    if (!raiz) return;
    stack<Nodo*> pila;
    pila.push(raiz);
    while (!pila.empty()) {
        Nodo* n = pila.top();
        pila.pop();
        if (n->left) pila.push(n->left);
        if (n->right) pila.push(n->right);
        delete n;
    }
}

void imprimirResultado(const ResultadoCamino& res) {
    cout << "Buscando suma K = " << res.sumaObjetivo << ": ";
    if (res.existe) {
        cout << "[ENCONTRADO] Camino: ";
        int sumaVerif = 0;
        for (size_t i = 0; i < res.camino.size(); ++i) {
            cout << res.camino[i];
            sumaVerif += res.camino[i];
            if (i + 1 < res.camino.size()) cout << " -> ";
        }
        cout << " | Suma acumulada = " << sumaVerif << endl;
    } else {
        cout << "[NO EXISTE] No existe camino raiz-hoja con dicha suma." << endl;
    }
}

int main() {
    cout << "========================================================\n";
    cout << "      PROBLEMA 3: DFS ITERATIVO AVANZADO (std::stack)   \n";
    cout << "========================================================\n\n";

    // ----------------------------------------------------
    // Caso de Prueba 1: Arbol binario general
    //                 5
    //               /   \
    //              4     8
    //             /     / \
    //            11    13  4
    //           /  \        \
    //          7    2        1
    // Caminos raiz-hoja:
    // 5 -> 4 -> 11 -> 7 = 27
    // 5 -> 4 -> 11 -> 2 = 22
    // 5 -> 8 -> 13 = 26
    // 5 -> 8 -> 4 -> 1 = 18
    // ----------------------------------------------------
    cout << "--- Caso de Prueba 1: Arbol Binario con multiples caminos ---\n";
    Nodo* raiz1 = new Nodo(5);
    raiz1->left = new Nodo(4);
    raiz1->right = new Nodo(8);

    raiz1->left->left = new Nodo(11);
    raiz1->left->left->left = new Nodo(7);
    raiz1->left->left->right = new Nodo(2);

    raiz1->right->left = new Nodo(13);
    raiz1->right->right = new Nodo(4);
    raiz1->right->right->right = new Nodo(1);

    imprimirResultado(dfsCaminoSumaK(raiz1, 22));  // Debe encontrar: 5 -> 4 -> 11 -> 2
    imprimirResultado(dfsCaminoSumaK(raiz1, 26));  // Debe encontrar: 5 -> 8 -> 13
    imprimirResultado(dfsCaminoSumaK(raiz1, 18));  // Debe encontrar: 5 -> 8 -> 4 -> 1
    imprimirResultado(dfsCaminoSumaK(raiz1, 27));  // Debe encontrar: 5 -> 4 -> 11 -> 7
    imprimirResultado(dfsCaminoSumaK(raiz1, 99));  // No existe
    imprimirResultado(dfsCaminoSumaK(raiz1, 9));   // 5 + 4 = 9 pero el nodo 4 NO es hoja (debe retornar false)

    liberarArbol(raiz1);

    // ----------------------------------------------------
    // Caso de Prueba 2: BST del Ejercicio 1 (20 elementos)
    // ----------------------------------------------------
    cout << "\n--- Caso de Prueba 2: Evaluacion sobre BST (20 elementos) ---\n";
    BST bst;
    vector<int> datos = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35,
                         45, 55, 65, 75, 85, 5, 15, 22, 90, 1};
    for (int x : datos) bst.insertarNodo(x);

    // Camino 50 -> 30 -> 20 -> 10 -> 5 -> 1 = 116
    imprimirResultado(dfsCaminoSumaK(bst.getRaiz(), 116));
    // Camino 50 -> 70 -> 80 -> 85 -> 90 = 375
    imprimirResultado(dfsCaminoSumaK(bst.getRaiz(), 375));
    // Camino 50 -> 30 -> 20 -> 25 -> 22 = 147
    imprimirResultado(dfsCaminoSumaK(bst.getRaiz(), 147));
    // Suma inexistente
    imprimirResultado(dfsCaminoSumaK(bst.getRaiz(), 500));

    // ----------------------------------------------------
    // Caso de Prueba 3: Casos Limite / Borde
    // ----------------------------------------------------
    cout << "\n--- Caso de Prueba 3: Casos Borde ---\n";
    // Arbol vacio
    imprimirResultado(dfsCaminoSumaK(nullptr, 0));

    // Arbol de un solo nodo (hoja)
    Nodo* raizUnica = new Nodo(42);
    imprimirResultado(dfsCaminoSumaK(raizUnica, 42)); // Coincide exactamente con la hoja
    imprimirResultado(dfsCaminoSumaK(raizUnica, 10)); // No coincide
    delete raizUnica;

    // ----------------------------------------------------
    // Explicacion teorica requerida
    // ----------------------------------------------------
    cout << "\n========================================================\n";
    cout << "JUSTIFICACION: POR QUE DFS ES ADECUADO PARA ESTE PROBLEMA\n";
    cout << "========================================================\n";
    cout << "1. Correspondencia estructural con caminos raiz-hoja:\n";
    cout << "   DFS explora ramas completas hasta las hojas antes de retroceder.\n";
    cout << "   En cualquier instante, la pila contiene exactamente el camino\n";
    cout << "   desde la raiz hasta el nodo en evaluacion.\n\n";
    cout << "2. Eficiencia en memoria O(H) vs O(W * H):\n";
    cout << "   DFS solo mantiene O(H) nodos en la pila (donde H es la altura).\n";
    cout << "   En BFS se requeriria almacenar todos los caminos activos a traves\n";
    cout << "   del ancho W del arbol (hasta O(N) caminos parciales simultaneos).\n\n";
    cout << "3. Acumulacion incremental en O(1):\n";
    cout << "   La suma se actualiza sumando al descender y restando al hacer\n";
    cout << "   backtracking, sin clonar vectores en cada paso.\n\n";
    cout << "4. Terminacion temprana (Early exit):\n";
    cout << "   Tan pronto se detecta una hoja con suma K, el algoritmo retorna\n";
    cout << "   el camino inmediatamente sin explorar el resto del arbol.\n";

    return 0;
}
