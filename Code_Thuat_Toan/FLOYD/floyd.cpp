#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

const long long INF = 4000000000000000000LL;

int n, m;
vector<vector<long long>> distValue;
vector<vector<int>> nextVertex;

vector<int> buildPath(int u, int v) {
    vector<int> path;
    if (nextVertex[u][v] == -1) return path;

    path.push_back(u);
    while (u != v) {
        u = nextVertex[u][v];
        path.push_back(u);
    }
    return path;
}

void printPath(int u, int v) {
    vector<int> path = buildPath(u, v);
    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i];
        if (i + 1 < path.size()) cout << " -> ";
    }
}

bool input() {
    cout << "Nhap so dinh va so canh: ";
    cin >> n >> m;

    int directed;
    cout << "Do thi co huong? (1: co, 0: vo huong): ";
    cin >> directed;

    distValue.assign(n + 1, vector<long long>(n + 1, INF));
    nextVertex.assign(n + 1, vector<int>(n + 1, -1));

    for (int i = 1; i <= n; ++i) {
        distValue[i][i] = 0;
        nextVertex[i][i] = i;
    }

    cout << "Nhap lan luot dinh dau, dinh cuoi, trong so:\n";
    for (int i = 1; i <= m; ++i) {
        int u, v;
        long long w;
        cout << "Canh thu " << i << ": ";
        cin >> u >> v >> w;
        if (u < 1 || u > n || v < 1 || v > n) {
            cout << "Canh khong hop le, bo qua.\n";
            continue;
        }

        if (w < distValue[u][v]) {
            distValue[u][v] = w;
            nextVertex[u][v] = v;
        }
        if (!directed && w < distValue[v][u]) {
            distValue[v][u] = w;
            nextVertex[v][u] = u;
        }
    }

    return true;
}

void floydWarshall() {
    for (int k = 1; k <= n; ++k) {
        for (int i = 1; i <= n; ++i) {
            if (distValue[i][k] == INF) continue;
            for (int j = 1; j <= n; ++j) {
                if (distValue[k][j] == INF) continue;
                if (distValue[i][k] + distValue[k][j] < distValue[i][j]) {
                    distValue[i][j] = distValue[i][k] + distValue[k][j];
                    nextVertex[i][j] = nextVertex[i][k];
                }
            }
        }
    }
}

bool hasNegativeCycle() {
    for (int i = 1; i <= n; ++i) {
        if (distValue[i][i] < 0) return true;
    }
    return false;
}

int main() {
    if (!input()) return 0;

    floydWarshall();

    if (hasNegativeCycle()) {
        cout << "Do thi co chu trinh am. Ket qua duong di ngan nhat khong xac dinh.\n";
        return 0;
    }

    cout << "Ma tran khoang cach ngan nhat:\n";
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (distValue[i][j] == INF) cout << "INF\t";
            else cout << distValue[i][j] << '\t';
        }
        cout << '\n';
    }

    int u, v;
    cout << "\nNhap hai dinh can in duong di ngan nhat (u v), nhap 0 0 de bo qua: ";
    cin >> u >> v;
    if (u == 0 && v == 0) return 0;

    if (u < 1 || u > n || v < 1 || v > n) {
        cout << "Hai dinh khong hop le.\n";
    } else if (distValue[u][v] == INF) {
        cout << "Khong co duong di tu " << u << " den " << v << ".\n";
    } else {
        cout << "Duong di ngan nhat tu " << u << " den " << v << ": ";
        printPath(u, v);
        cout << ", do dai = " << distValue[u][v] << '\n';
    }

    return 0;
}
