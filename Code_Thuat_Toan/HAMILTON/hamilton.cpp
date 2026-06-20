#include <iostream>
#include <vector>
using namespace std;

int n, m, startVertex;
vector<vector<int>> adj;
vector<bool> visited;
vector<int> path;
bool foundCycle = false;

void printCycle() {
    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i] << " -> ";
    }
    cout << startVertex << '\n';
}

void hamilton(int u) {
    if ((int)path.size() == n) {
        if (adj[u][startVertex] > 0) {
            foundCycle = true;
            printCycle();
        }
        return;
    }

    for (int v = 1; v <= n; ++v) {
        if (adj[u][v] > 0 && !visited[v]) {
            visited[v] = true;
            path.push_back(v);
            hamilton(v);
            path.pop_back();
            visited[v] = false;
        }
    }
}

int main() {
    cout << "Nhap so dinh va so canh: ";
    cin >> n >> m;

    adj.assign(n + 1, vector<int>(n + 1, 0));
    visited.assign(n + 1, false);

    cout << "Nhap cac canh (u v) cua do thi vo huong:\n";
    for (int i = 1; i <= m; ++i) {
        int u, v;
        cout << "Canh thu " << i << ": ";
        cin >> u >> v;
        if (u < 1 || u > n || v < 1 || v > n) {
            cout << "Canh khong hop le, bo qua.\n";
            continue;
        }
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    cout << "Nhap dinh bat dau: ";
    cin >> startVertex;
    if (startVertex < 1 || startVertex > n) {
        cout << "Dinh bat dau khong hop le.\n";
        return 0;
    }

    cout << "Cac chu trinh Hamilton tim duoc:\n";
    visited[startVertex] = true;
    path.push_back(startVertex);
    hamilton(startVertex);

    if (!foundCycle) {
        cout << "Khong tim thay chu trinh Hamilton.\n";
    }

    return 0;
}
