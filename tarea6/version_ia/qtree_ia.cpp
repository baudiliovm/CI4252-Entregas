#include <algorithm>
#include <climits>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class ArbolMaximos {
    int n;
    vector<int> datos;

public:
    explicit ArbolMaximos(const vector<int>& valores)
        : n(valores.size()), datos(2 * n) {
        copy(valores.begin(), valores.end(), datos.begin() + n);
        for (int i = n - 1; i > 0; i--) {
            datos[i] = max(datos[2 * i], datos[2 * i + 1]);
        }
    }

    void cambiar(int i, int valor) {
        i += n;
        datos[i] = valor;
        for (i /= 2; i > 0; i /= 2) {
            datos[i] = max(datos[2 * i], datos[2 * i + 1]);
        }
    }

    // Intervalo cerrado [izq, der]. Si está vacío, no aporta al máximo.
    int consultar(int izq, int der) const {
        int res = INT_MIN;
        for (izq += n, der += n; izq <= der; izq /= 2, der /= 2) {
            if (izq % 2 == 1) res = max(res, datos[izq++]);
            if (der % 2 == 0) res = max(res, datos[der--]);
        }
        return res;
    }
};

struct Arista {
    int destino, indice, costo;
};

void resolver() {
    int n;
    cin >> n;
    vector<vector<Arista>> grafo(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        grafo[u].push_back({v, i, c});
        grafo[v].push_back({u, i, c});
    }

    vector<int> padre(n + 1), profundidad(n + 1), hijo(n);
    vector<int> peso(n + 1, INT_MIN), orden = {1};
    for (int i = 0; i < n; i++) {
        int u = orden[i];
        for (auto [v, id, c] : grafo[u]) {
            if (v == padre[u]) continue;
            padre[v] = u;
            profundidad[v] = profundidad[u] + 1;
            hijo[id] = v;
            peso[v] = c;
            orden.push_back(v);
        }
    }

    // De las hojas hacia arriba, elegir el hijo con el subárbol más grande.
    vector<int> tam(n + 1, 1), pesado(n + 1, 0);
    tam[0] = 0;
    for (int i = n - 1; i > 0; i--) {
        int v = orden[i], p = padre[v];
        tam[p] += tam[v];
        if (tam[v] > tam[pesado[p]]) pesado[p] = v;
    }

    // Cada hijo ligero inicia una cadena. La raíz inicia la primera.
    vector<int> cabeza(n + 1), pos(n + 1), base(n);
    int siguiente = 0;
    for (int inicio : orden) {
        if (pesado[padre[inicio]] == inicio) continue;
        for (int v = inicio; v != 0; v = pesado[v]) {
            cabeza[v] = inicio;
            pos[v] = siguiente++;
            base[pos[v]] = peso[v];
        }
    }

    ArbolMaximos segmentos(base);
    string op;
    while (cin >> op && op != "DONE") {
        int a, b;
        cin >> a >> b;
        if (op == "CHANGE") {
            segmentos.cambiar(pos[hijo[a]], b);
            continue;
        }

        int res = (a == b ? 0 : INT_MIN);
        while (cabeza[a] != cabeza[b]) {
            if (profundidad[cabeza[a]] < profundidad[cabeza[b]]) swap(a, b);
            // Al salir de la cadena sí se cruza la arista que entra a su cabeza.
            res = max(res, segmentos.consultar(pos[cabeza[a]], pos[a]));
            a = padre[cabeza[a]];
        }
        if (profundidad[a] > profundidad[b]) swap(a, b);
        // La arista que entra al ancestro común queda fuera del camino.
        res = max(res, segmentos.consultar(pos[a] + 1, pos[b]));
        cout << res << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) resolver();
    return 0;
}
