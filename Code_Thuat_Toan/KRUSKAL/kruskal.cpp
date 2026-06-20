#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct Edge {
    int u, v;
    long long w;
};

struct DSU {
    vector<int> parent, sizeSet;

    DSU(int n = 0) {
        parent.resize(n + 1);
        sizeSet.assign(n + 1, 1);
        for (int i = 1; i <= n; ++i) parent[i] = i;
    }

    int findRoot(int u) {
        if (parent[u] == u) return u;
        parent[u] = findRoot(parent[u]);
        return parent[u];
    }

    bool unite(int u, int v) {
        int rootU = findRoot(u);
        int rootV = findRoot(v);
        if (rootU == rootV) return false;

        if (sizeSet[rootU] < sizeSet[rootV]) swap(rootU, rootV);
        parent[rootV] = rootU;
        sizeSet[rootU] += sizeSet[rootV];
        return true;
    }
};

int main() {
    int n, m;
    cout << "Nhap so dinh V: ";
    cin >> n;
    cout << "Nhap so canh E: ";
    cin >> m;

    vector<Edge> edges;
    cout << "Nhap cac canh (u v w) cua do thi vo huong:\n";
    for (int i = 1; i <= m; ++i) {
        int u, v;
        long long w;
        cout << "Canh thu " << i << ": ";
        cin >> u >> v >> w;
        if (u < 1 || u > n || v < 1 || v > n) {
            cout << "Canh khong hop le, bo qua.\n";
            continue;
        }
        edges.push_back({u, v, w});
    }

    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.w < b.w;
    });

    DSU dsu(n);
    vector<Edge> tree;
    long long totalWeight = 0;

    for (const Edge& edge : edges) {
        if ((int)tree.size() == n - 1) break;
        if (dsu.unite(edge.u, edge.v)) {
            tree.push_back(edge);
            totalWeight += edge.w;
        }
    }

    if ((int)tree.size() < n - 1) {
        cout << "Do thi khong lien thong, khong co cay khung.\n";
        return 0;
    }

    cout << "Cac canh trong cay khung nho nhat theo Kruskal:\n";
    for (const Edge& edge : tree) {
        cout << '(' << edge.u << ',' << edge.v << ") co trong so " << edge.w << '\n';
    }
    cout << "Tong trong so cay khung nho nhat: " << totalWeight << '\n';

    return 0;
}
