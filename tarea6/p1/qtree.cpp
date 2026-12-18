#include <algorithm>
#include <climits>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Arista {
    int destino;
    int indice;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vector<Arista>> arbol(n + 1);
        vector<int> costo(n);
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v >> costo[i];
            arbol[u].push_back({v, i});
            arbol[v].push_back({u, i});
        }

        // En el recorrido por niveles cada padre aparece antes que sus hijos.
        int tam = sqrt(n);
        vector<int> orden = {1};
        vector<int> padre(n + 1), profundidad(n + 1), bloque(n + 1);
        vector<int> hijo(n), peso(n + 1);
        for (int i = 0; i < n; i++) {
            int u = orden[i];
            bloque[u] = i / tam;
            for (Arista e : arbol[u]) {
                int v = e.destino;
                if (v == padre[u]) continue;
                padre[v] = u;
                profundidad[v] = profundidad[u] + 1;
                hijo[e.indice] = v;
                peso[v] = costo[e.indice];
                orden.push_back(v);
            }
        }

        // Tope es el último nodo que alcanzo sin salir del bloque.
        // El máximo incluye la arista que va del tope a su padre.
        vector<int> tope(n + 1), maximo(n + 1);
        peso[1] = INT_MIN;
        auto recalcular = [&](int b) {
            int fin = min(n, (b + 1) * tam);
            for (int i = b * tam; i < fin; i++) {
                int u = orden[i];
                int p = padre[u];
                if (p == 0 || bloque[u] != bloque[p]) {
                    tope[u] = u;
                    maximo[u] = peso[u];
                } else {
                    tope[u] = tope[p];
                    maximo[u] = max(peso[u], maximo[p]);
                }
            }
        };

        for (int b = 0; b * tam < n; b++) {
            recalcular(b);
        }

        string op;
        while (cin >> op && op != "DONE") {
            int a, b;
            cin >> a >> b;
            if (op == "CHANGE") {
                int v = hijo[a];
                peso[v] = b;
                recalcular(bloque[v]);
                continue;
            }

            int respuesta = (a == b ? 0 : INT_MIN);
            while (tope[a] != tope[b]) {
                if (profundidad[tope[a]] < profundidad[tope[b]]) swap(a, b);
                respuesta = max(respuesta, maximo[a]);
                a = padre[tope[a]];
            }

            // Con el mismo tope, otro salto podría pasar por encima del ancestro común.
            while (a != b) {
                if (profundidad[a] < profundidad[b]) swap(a, b);
                respuesta = max(respuesta, peso[a]);
                a = padre[a];
            }
            cout << respuesta << '\n';
        }
    }
    return 0;
}
