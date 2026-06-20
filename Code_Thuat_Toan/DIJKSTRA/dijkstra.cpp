#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

const long long INF = 4000000000000000000LL;

struct Edge {
    int to;
    long long weight;
};

int n, m, source;
vector<vector<Edge>> adj;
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

    adj.assign(n + 1, {});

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
        if (w < 0) {
            cout << "Dijkstra khong ap dung cho canh co trong so am: " << w << '\n';
            return false;
        }

        adj[u].push_back({v, w});
        if (!directed) adj[v].push_back({u, w});
    }

    cout << "Nhap dinh bat dau: ";
    cin >> source;
    if (source < 1 || source > n) {
        cout << "Dinh bat dau khong hop le.\n";
        return false;
    }

    return true;
}

void dijkstra() {
    distValue.assign(n + 1, INF);
    previousVertex.assign(n + 1, -1);

    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    distValue[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        long long currentDistance = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (currentDistance != distValue[u]) continue;

        for (const Edge& edge : adj[u]) {
            int v = edge.to;
            long long w = edge.weight;
            if (distValue[u] != INF && distValue[u] + w < distValue[v]) {
                distValue[v] = distValue[u] + w;
                previousVertex[v] = u;
                pq.push({distValue[v], v});
            }
        }
    }
}

int main() {
    if (!input()) return 0;

    dijkstra();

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
