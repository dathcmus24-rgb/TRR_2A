#include <iostream>
#include <queue>
#include <tuple>
#include <vector>
using namespace std;

struct Edge {
    int to;
    long long weight;
};

int main() {
    int n, m, start;
    cout << "Nhap so dinh V: ";
    cin >> n;
    cout << "Nhap so canh E: ";
    cin >> m;

    vector<vector<Edge>> adj(n + 1);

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
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    cout << "Nhap dinh bat dau Prim: ";
    cin >> start;
    if (start < 1 || start > n) {
        cout << "Dinh bat dau khong hop le.\n";
        return 0;
    }

    vector<bool> inTree(n + 1, false);
    vector<tuple<long long, int, int>> treeEdges;
    long long totalWeight = 0;

    priority_queue<tuple<long long, int, int>, vector<tuple<long long, int, int>>, greater<tuple<long long, int, int>>> pq;
    inTree[start] = true;
    for (const Edge& edge : adj[start]) {
        pq.push({edge.weight, start, edge.to});
    }

    while (!pq.empty() && (int)treeEdges.size() < n - 1) {
        long long w;
        int u, v;
        tie(w, u, v) = pq.top();
        pq.pop();

        if (inTree[v]) continue;

        inTree[v] = true;
        treeEdges.push_back({w, u, v});
        totalWeight += w;

        for (const Edge& edge : adj[v]) {
            if (!inTree[edge.to]) {
                pq.push({edge.weight, v, edge.to});
            }
        }
    }

    if ((int)treeEdges.size() < n - 1) {
        cout << "Do thi khong lien thong, khong co cay khung.\n";
        cout << "Cac canh da chon trong thanh phan chua dinh " << start << ":\n";
    } else {
        cout << "Cac canh trong cay khung nho nhat theo Prim:\n";
    }

    for (const auto& item : treeEdges) {
        long long w;
        int u, v;
        tie(w, u, v) = item;
        cout << '(' << u << ',' << v << ") co trong so " << w << '\n';
    }

    if ((int)treeEdges.size() == n - 1) {
        cout << "Tong trong so cay khung nho nhat: " << totalWeight << '\n';
    }

    return 0;
}
