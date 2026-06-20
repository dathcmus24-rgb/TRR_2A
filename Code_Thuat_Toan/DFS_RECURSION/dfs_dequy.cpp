#include <iostream>
#include <vector>
using namespace std;

int n, m, startVertex;
vector<vector<int>> adj;
vector<bool> unvisited;

void dfsRecursive(int u) {
    cout << u << ' ';
    unvisited[u] = false;

    for (int v : adj[u]) {
        if (unvisited[v]) dfsRecursive(v);
    }
}

int main() {
    cout << "Nhap so dinh V: ";
    cin >> n;
    cout << "Nhap so canh E: ";
    cin >> m;

    adj.assign(n + 1, {});
    unvisited.assign(n + 1, true);

    cout << "\nNhap cac canh (u v) cua do thi vo huong:\n";
    for (int i = 1; i <= m; ++i) {
        int u, v;
        cout << "Canh thu " << i << ": ";
        cin >> u >> v;
        if (u < 1 || u > n || v < 1 || v > n) {
            cout << "Canh khong hop le, bo qua.\n";
            continue;
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    cout << "Nhap dinh bat dau DFS de quy: ";
    cin >> startVertex;
    if (startVertex < 1 || startVertex > n) {
        cout << "Dinh bat dau khong hop le.\n";
        return 0;
    }

    cout << "\nDFS de quy tu dinh " << startVertex << ": ";
    dfsRecursive(startVertex);
    cout << '\n';

    bool disconnected = false;
    for (int i = 1; i <= n; ++i) {
        if (unvisited[i]) {
            if (!disconnected) {
                cout << "\nDo thi khong lien thong. Cac thanh phan con lai:\n";
                disconnected = true;
            }
            cout << "Thanh phan bat dau tu " << i << ": ";
            dfsRecursive(i);
            cout << '\n';
        }
    }

    return 0;
}
