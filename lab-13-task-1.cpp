#include <iostream>
#include <vector>
#include <queue>
using namespace std;
struct Edge {
    int u, v, w;
};
struct Cmp {
    bool operator()(const pair<int, pair<int, int>>& a, const pair<int, pair<int, int>>& b) {
        return a.first > b.first;
    }
};
int par[100], r[100];
int get(int i) {
    if (par[i] == i) return i;
    return par[i] = get(par[i]);
}
bool link(int i, int j) {
    int ri = get(i), rj = get(j);
    if (ri == rj) return false;
    if (r[ri] < rj) { int t = ri; ri = rj; rj = t; }
    par[rj] = ri;
    if (r[ri] == rj) r[ri]++;
    return true;
}
void prim(vector<vector<pair<int, int>>>& g, int n, vector<Edge>& pE, int& pC) {
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, Cmp> q;
    vector<bool> in(n, false);
    q.push({0, {0, -1}});
    pC = 0;
    while (!q.empty()) {
        int u = q.top().second.first;
        int w = q.top().first;
        int p = q.top().second.second;
        q.pop();
        if (in[u]) continue;
        in[u] = true;
        pC += w;
        if (p != -1) pE.push_back({p, u, w});
        for (auto& e : g[u]) {
            int v = e.first;
            int wt = e.second;
            if (!in[v]) q.push({wt, {v, u}});
        }
    }
}
void sortE(vector<Edge>& e) {
    for (size_t i = 0; i < e.size(); i++) {
        for (size_t j = 0; j < e.size() - i - 1; j++) {
            if (e[j].w > e[j + 1].w) {
                Edge t = e[j]; e[j] = e[j + 1]; e[j + 1] = t;
            }
        }
    }
}
void kruskal(vector<Edge> e, int n, vector<Edge>& kE, int& kC) {
    sortE(e);
    for (int i = 0; i < n; i++) { par[i] = i; r[i] = 0; }
    kC = 0;
    for (auto& ed : e) {
        if (link(ed.u, ed.v)) {
            kE.push_back(ed);
            kC += ed.w;
        }
    }
}
void sortP(vector<pair<int, int>>& p) {
    for (size_t i = 0; i < p.size(); i++) {
        for (size_t j = 0; j < p.size() - i - 1; j++) {
            if (p[j] > p[j + 1]) {
                pair<int, int> t = p[j]; p[j] = p[j + 1]; p[j + 1] = t;
            }
        }
    }
}
int main() {
    int n, m;
    cout << "Enter number of vertices: ";
    cin >> n;
    cout << "Enter number of edges: ";
    cin >> m;
    vector<vector<pair<int, int>>> g(n);
    vector<Edge> E;
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cout << "Enter edge " << i + 1 << " (u v w): ";
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
        E.push_back({u, v, w});
    }
    vector<Edge> pE, kE;
    int pC = 0, kC = 0;
    prim(g, n, pE, pC);
    kruskal(E, n, kE, kC);
    cout << "\nPrim's MST Edges:\n";
    for (auto& e : pE) cout << e.u << " - " << e.v << " [" << e.w << "]\n";
    cout << "Total Cost: " << pC << "\n\n";
    cout << "Kruskal's MST Edges:\n";
    for (auto& e : kE) cout << e.u << " - " << e.v << " [" << e.w << "]\n";
    cout << "Total Cost: " << kC << "\n\n";
    cout << "Comparison:\n";
    cout << "Costs are " << (pC == kC ? "the same" : "different") << "\n";
    vector<pair<int, int>> pS, kS;
    for (auto& e : pE) {
        int u = e.u < e.v ? e.u : e.v;
        int v = e.u > e.v ? e.u : e.v;
        pS.push_back({u, v});
    }
    for (auto& e : kE) {
        int u = e.u < e.v ? e.u : e.v;
        int v = e.u > e.v ? e.u : e.v;
        kS.push_back({u, v});
    }
    sortP(pS);
    sortP(kS);
    cout << "Edge sets are " << (pS == kS ? "identical" : "different") << "\n";
    return 0;
}