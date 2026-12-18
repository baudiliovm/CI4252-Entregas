# Programación competitiva

## Tarea 5

- [P1 · POLYMUL](tarea5/p1/polymul.cpp) — Multiplicación de polinomios con FFT en C++.

## Tarea 6

[QTREE · Query on a tree](https://www.spoj.com/problems/QTREE/) pide el costo máximo entre dos nodos de un árbol cuyos pesos pueden cambiar.

| Solución | Preparación | CHANGE | QUERY | Memoria |
| --- | --- | --- | --- | --- |
| [Bloques por niveles](tarea6/p1/qtree.cpp) | O(N) | O(√N) | O(√N) | O(N) |
| [Heavy-Light Decomposition y árbol de segmentos](tarea6/version_ia/qtree_ia.cpp) | O(N) | O(log N) | O(log² N) | O(N) |

[Conversación con ChatGPT y reflexión](tarea6/conversacion.txt)

### Cómo funcionan los bloques

Se recorre el árbol desde el nodo 1 por niveles y se divide el orden obtenido en bloques de ⌊√N⌋ nodos. Cada nodo guarda el costo de la arista que lo une a su padre. Dentro de su bloque también guarda el ancestro más alto al que puede llegar sin salir del bloque, llamado *tope*, y el máximo hasta el padre de ese tope.

Mientras los topes sean distintos, se elige el más profundo y se salta hasta su padre. Ese salto no se pasa del ancestro común. Si ambos caminos ya se hubieran unido dentro del tramo elegido, el otro camino tendría que haber llegado al mismo tope o haber salido antes de su propio bloque por un tope más profundo.

Cada salto lleva a un bloque anterior. Cuando los topes coinciden, se sube arista por arista hasta que los nodos se encuentran. Comparar solo los números de bloque sería un error, porque un bloque puede contener ramas separadas.

En total se hacen O(√N) saltos y el tramo final cabe en un bloque. Un cambio solo obliga a recalcular el bloque del hijo de la arista, ya que cada máximo termina justo al salir de su bloque.

### Pruebas locales

Desde la raíz del repositorio, con C++17 y Bash, se pueden comparar ambas salidas con las [respuestas esperadas](tarea6/pruebas/casos.out). La [entrada](tarea6/pruebas/casos.in) incluye el ejemplo de SPOJ, el árbol del ejemplo paso a paso y una cadena con varios cambios sobre la misma arista.

```bash
g++ -std=c++17 -O2 tarea6/p1/qtree.cpp -o /tmp/qtree
g++ -std=c++17 -O2 tarea6/version_ia/qtree_ia.cpp -o /tmp/qtree_ia
/tmp/qtree < tarea6/pruebas/casos.in | diff -u tarea6/pruebas/casos.out -
/tmp/qtree_ia < tarea6/pruebas/casos.in | diff -u tarea6/pruebas/casos.out -
```

Si las salidas coinciden, `diff` no imprime nada.
