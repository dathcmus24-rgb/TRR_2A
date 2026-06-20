#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

const long long INF = 4000000000000000000LL;

struct Edge {
    int u, v;
    long long w;
};

int n, m, source;
vector<Edge> edges;
vector<long long> distValue;
vector<int> previousVertex;

vector<int> buildPath(int target) {
    vector<int> path;
    if (distValue[target] == INF) return path;

    for (int v = target; v != -1; v = previousVertex[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());
    return path;
}

void printPath(int target) {
    vector<int> path = buildPath(target);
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
        edges.push_back({u, v, w});
        if (!directed) edges.push_back({v, u, w});
    }

    cout << "Nhap dinh bat dau: ";
    cin >> source;
    if (source < 1 || source > n) {
        cout << "Dinh bat dau khong hop le.\n";
        return false;
    }

    return true;
}

bool bellmanFord() {
    distValue.assign(n + 1, INF);
    previousVertex.assign(n + 1, -1);
    distValue[source] = 0;

    for (int i = 1; i <= n - 1; ++i) {
        bool updated = false;
        for (const Edge& edge : edges) {
            if (distValue[edge.u] != INF && distValue[edge.u] + edge.w < distValue[edge.v]) {
                distValue[edge.v] = distValue[edge.u] + edge.w;
                previousVertex[edge.v] = edge.u;
                updated = true;
            }
        }
        if (!updated) break;
    }

    for (const Edge& edge : edges) {
        if (distValue[edge.u] != INF && distValue[edge.u] + edge.w < distValue[edge.v]) {
            return false;
        }
    }
    return true;
}

int main() {
    if (!input()) return 0;

    if (!bellmanFord()) {
        cout << "Co chu trinh am di duoc tu dinh nguon " << source << ".\n";
        cout << "Khong xac dinh duoc duong di ngan nhat.\n";
        return 0;
    }

    cout << "Duong di ngan nhat tu dinh " << source << ":\n";
    for (int i = 1; i <= n; ++i) {
        cout << "Den dinh " << i << ": ";
        if (distValue[i] == INF) {
            cout << "Khong den duoc\n";
        } else {
            cout << "do dai = " << distValue[i] << ", duong di = ";
            printPath(i);
            cout << '\n';
        }
    }

    return 0;
}
