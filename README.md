# Integrantes:
- Hector Sebastian Choque Dueñas
- John Dayron Blas Huete

---

# Explicaciones:

## Pregunta 1: Análisis Matemático de Degradación de un BST a $O(n)$

Un Árbol Binario de Búsqueda (BST) satisface la propiedad de orden: para todo nodo $x$, si $y$ pertenece al subárbol izquierdo de $x$, entonces $\text{dato}(y) < \text{dato}(x)$; y si $z$ pertenece al subárbol derecho de $x$, entonces $\text{dato}(z) > \text{dato}(x)$.

### 1. Demostración de la estructura degenerada por inducción:
Sea una secuencia de inserción ordenada de $n$ elementos distintos:
$$S = \langle x_1, x_2, \dots, x_n \rangle \quad \text{tal que} \quad x_1 < x_2 < \dots < x_n$$

- **Caso Base ($k = 1$):**
  Se inserta $x_1$ en el árbol vacío. Se crea el nodo raíz a profundidad $d(x_1) = 0$.

- **Paso Inductivo:**
  Supongamos que tras insertar $x_1, \dots, x_{k-1}$ ($k \le n$), el árbol es un camino simple donde cada nodo $x_i$ ($1 \le i \le k-1$) se encuentra a profundidad $i - 1$, con su subárbol izquierdo vacío y su hijo derecho apuntando a $x_{i+1}$ (para $i < k-1$).
  Al insertar $x_k$: dado que $x_k > x_i$ para todo $1 \le i \le k-1$, el algoritmo de inserción recorre secuencialmente:
  $$x_1 \xrightarrow{\text{derecha}} x_2 \xrightarrow{\text{derecha}} \dots \xrightarrow{\text{derecha}} x_{k-1}$$
  Al llegar a $x_{k-1}$, su hijo derecho es `nullptr`. Por tanto, $x_k$ se inserta como hijo derecho de $x_{k-1}$ a profundidad $(k - 1) + 1 - 1 = k - 1$, con ambos hijos nulos.

Por el principio de inducción matemática, tras insertar los $n$ elementos, el árbol resultante tiene forma de lista enlazada (árbol degenerado) con altura:
$$H = n - 1 = \Theta(n)$$

### 2. Análisis formal de la complejidad:
- **Costo de inserción total:**
  La inserción del elemento $k$-ésimo requiere exactamente $k$ comparaciones (recorrer los $k-1$ nodos precedentes más 1 comparación para asignar el puntero).
  El número total de operaciones de comparación es:
  $$T(n) = \sum_{k=1}^n k = \frac{n(n + 1)}{2} = \frac{n^2 + n}{2} = \Theta(n^2)$$
  El costo promedio por inserción es:
  $$\bar{T}(n) = \frac{T(n)}{n} = \frac{n + 1}{2} = \Theta(n)$$

- **Costo de búsqueda en el peor caso:**
  Para buscar el elemento $x_n$ (o un elemento mayor que $x_n$), se deben recorrer los $n$ nodos:
  $$C_{\text{peor}}(n) = n = \Theta(n)$$

**Conclusión:** La complejidad temporal de las operaciones básicas (búsqueda, inserción y eliminación) se degrada formalmente de $O(\log n)$ en el caso balanceado a $O(n)$ en el peor caso.

---

## Pregunta 2: Demostración Matemática de la Cota $O(\log n)$ en Red-Black Trees

Un Red-Black Tree (RBT) es un BST que satisface las siguientes 5 propiedades:
1. Cada nodo es rojo o negro.
2. La raíz es negra.
3. Si un nodo es rojo, sus dos hijos son negros (no hay dos nodos rojos consecutivos en ningún camino).
4. Todo camino simple desde un nodo hasta cualquiera de sus hojas nulas (`nullptr`) contiene el mismo número de nodos negros.
5. Las hojas nulas (`nullptr`) se consideran negras.

Definimos la **altura negra** de un nodo $x$, denotada como $bh(x)$, como el número de nodos negros en cualquier camino simple desde $x$ (sin incluir a $x$) hasta una hoja nula.

### Lema 1:
El subárbol con raíz en cualquier nodo $x$ contiene al menos $2^{bh(x)} - 1$ nodos internos.

**Demostración por inducción sobre la altura $h(x)$ de $x$:**
- **Caso base ($h(x) = 0$):**
  $x$ es una hoja nula (`nullptr`). Su altura negra es $bh(x) = 0$. El número de nodos internos en su subárbol es $0$, y se cumple:
  $$2^{bh(x)} - 1 = 2^0 - 1 = 0$$

- **Paso inductivo ($h(x) > 0$):**
  Consideremos un nodo interno $x$. Sus hijos izquierdo $x_{\text{left}}$ y derecho $x_{\text{right}}$ tienen altura estrictamente menor que $h(x)$.
  Por las reglas de color:
  - Si un hijo es negro, su altura negra es $bh(x) - 1$.
  - Si un hijo es rojo, su altura negra es $bh(x)$ (ya que el nodo rojo no suma a la altura negra de su camino).
  En cualquier caso, la altura negra de cada hijo es al menos $bh(x) - 1$.
  Por hipótesis de inducción, cada hijo contiene al menos $2^{bh(x)-1} - 1$ nodos internos.
  Sumando ambos subárboles más el nodo $x$:
  $$\text{size}(x) \ge (2^{bh(x)-1} - 1) + (2^{bh(x)-1} - 1) + 1 = 2 \cdot 2^{bh(x)-1} - 1 = 2^{bh(x)} - 1$$
Q.E.D.

### Lema 2:
Para la raíz del árbol, su altura total $h$ satisface:
$$bh(\text{raíz}) \ge \frac{h}{2}$$

**Demostración:**
Por la Propiedad 3, ningún nodo rojo puede tener un hijo rojo. Por ende, a lo largo de cualquier camino simple desde la raíz hasta una hoja nula, a lo sumo la mitad de los nodos pueden ser rojos. En consecuencia, al menos la mitad de los nodos del camino deben ser negros:
$$bh(\text{raíz}) \ge \frac{h}{2}$$

### Teorema Principal:
Un Red-Black Tree con $n$ nodos internos tiene una altura acotada por:
$$h \le 2 \log_2(n + 1) = O(\log n)$$

**Demostración:**
Aplicando el Lema 1 a la raíz con $n$ nodos internos:
$$n \ge 2^{bh(\text{raíz})} - 1$$
Sustituyendo el Lema 2 ($bh(\text{raíz}) \ge h/2$):
$$n \ge 2^{h/2} - 1$$
$$n + 1 \ge 2^{h/2}$$
Tomando logaritmo en base 2 a ambos lados:
$$\log_2(n + 1) \ge \frac{h}{2}$$
$$h \le 2 \log_2(n + 1)$$

Por lo tanto, la altura del Red-Black Tree está matemáticamente acotada por $O(\log n)$, lo cual garantiza que las operaciones de inserción, búsqueda y eliminación operen en tiempo $O(\log n)$ en el peor de los casos, independientemente del orden de llegada de los datos.

---

## Pregunta 3: Idoneidad de DFS para Caminos Raíz-Hoja con Suma $K$

La búsqueda en profundidad (DFS) es el enfoque óptimo y natural para resolver el problema de encontrar caminos raíz-hoja cuya suma sea igual a $K$ por las siguientes razones formales:

1. **Correspondencia topológica biunívoca con caminos raíz-hoja:**
   DFS opera explorando exhaustivamente un camino vertical desde la raíz hacia las hojas antes de retroceder (backtracking). En una implementación iterativa con `std::stack`, el contenido de la pila en cualquier momento en que se alcanza un nodo hoja representa de forma exacta y ordenada la secuencia de nodos que componen el camino raíz-hoja actual.

2. **Complejidad espacial acotada $O(H)$ vs $O(W \cdot H)$ en BFS:**
   - En DFS, la memoria máxima utilizada por la pila es proporcional a la altura del árbol $O(H)$ (que es $O(\log n)$ en árboles balanceados y $O(n)$ en el peor caso degenerado).
   - En contraste, una búsqueda por niveles (BFS) mantiene una frontera horizontal de nodos. Para reconstruir el camino hacia una hoja en BFS, se deben mantener en memoria todos los caminos parciales activos hacia el nivel actual. En el nivel de mayor ancho ($W \le \lceil n/2 \rceil$), esto requeriría almacenar simultáneamente hasta $O(W \cdot H) = O(n \log n)$ nodos, lo cual es ineficiente en memoria.

3. **Mantenimiento incremental del acumulador de suma en $O(1)$:**
   Al descender por un nodo, la suma acumulada se actualiza en $O(1)$ mediante:
   $$\text{sumaActual} \leftarrow \text{sumaActual} + \text{nodo}\to\text{dato}$$
   Al retroceder tras procesar completamente ambos subárboles (post-order backtracking), se resta en $O(1)$:
   $$\text{sumaActual} \leftarrow \text{sumaActual} - \text{nodo}\to\text{dato}$$
   No se requiere clonar vectores ni mantener historiales independientes para cada nodo.

4. **Poda y terminación temprana (Early Exit):**
   Tan pronto como se alcanza una hoja tal que $\text{sumaActual} = K$, el algoritmo finaliza inmediatamente en tiempo óptimo y extrae el camino directamente de la pila en $O(H)$, sin necesidad de explorar los subárboles restantes.

---

## Pregunta 4: Justificación Formal de BFS para Completitud, Ancho Máximo y Profundidad Mínima

Breadth-First Search (BFS) es el enfoque canónico y natural para estas tres métricas debido a su propiedad fundamental de expansión métrica por capas concéntricas (orden de distancia geodésica):

### 1. Propiedad métrica fundamental de BFS:
Sea $d(u) = \text{distancia}(\text{raíz}, u)$ la profundidad medida en número de aristas. Una cola FIFO garantiza formalmente que:
$$\forall u, v \in V, \quad \text{si } u \text{ se desencola antes que } v \implies d(u) \le d(v)$$
Los nodos se procesan en bloques contiguos particionados por nivel métrico $L_k = \{v \in V \mid d(v) = k\}$.

### 2. Profundidad Mínima ($d_{\min} = \min_{v \in \text{Hojas}} d(v)$):
- **Justificación:** Dado que BFS visita los nodos en orden monótono no decreciente de profundidad, la **primera hoja** que es desencolada tiene necesariamente la mínima profundidad global entre todas las hojas del árbol:
  $$\text{primera\_hoja } v \implies d(v) \le d(w), \quad \forall w \in \text{Hojas}$$
- **Complejidad:** Se logra una terminación temprana en $O(d_{\min})$ pasos sin recorrer subárboles profundos. En contraste, DFS podría descender por ramas de profundidad $\Theta(n)$ antes de inspeccionar una hoja superficial situada en el nivel 1.

### 3. Ancho Máximo ($W_{\max} = \max_k |L_k|$):
- **Justificación:** El ancho de un árbol binario se define formalmente como la máxima cardinalidad de un nivel métrico:
  $$W_{\max} = \max_{k \ge 0} |\{v \in V \mid d(v) = k\}|$$
  En BFS, al terminar de procesar el nivel $k-1$, la cola `std::queue` contiene exactamente todos los vértices del nivel $k$. Por tanto, la cardinalidad $|L_k|$ se obtiene directamente mediante `q.size()` en $O(1)$.
- **Complejidad:** El cálculo se realiza en una sola pasada de tiempo lineal $O(n)$ y espacio proporcional al ancho máximo $O(W_{\max})$.

### 4. Determinación de Árbol Binario Completo:
- **Definición formal:** Un árbol binario es completo si y solo si en la indexación canónica por niveles (nivel 0 a $h$), todos los niveles hasta $h-1$ tienen $2^k$ nodos y en el nivel $h$ los nodos están compactados a la izquierda sin huecos intermedios.
- **Justificación formal con BFS:** En una representación de vector por niveles (como en un heap binario), la condición de completitud equivale a que **no exista ninguna posición nula precediendo a un elemento no nulo**.
  Al encolar secuencialmente el hijo izquierdo y el hijo derecho de cada nodo (incluso punteros `nullptr`), BFS produce la secuencia exacta del recorrido por niveles. Basta con registrar mediante un indicador booleano `vistoNulo` el momento en que se extrae el primer `nullptr`: si con posterioridad se extrae cualquier nodo válido no nulo, se concluye formalmente que el árbol posee un hueco interno y **no es completo**.
  Esta verificación es óptima en tiempo $O(n)$ y espacio $O(W_{\max})$.
