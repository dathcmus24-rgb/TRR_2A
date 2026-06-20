#include <iostream>
#include <stack>
#include <utility>
#include <vector>
using namespace std;

int n, m, root;
vector<vector<int>> adj;
vector<bool> unvisited;
vector<pair<int, int>> treeEdges;

void dfsSpanningTree(int s) {
    stack<int> st;
    st.push(s);
    unvisited[s] = false;

    while (!st.empty()) {
        int u = st.top();
        bool found = false;

        for (int v : adj[u]) {
            if (unvisited[v]) {
                unvisited[v] = false;
                treeEdges.push_back({u, v});
                st.push(v);
                found = true;
                break;
            }
        }

        if (!found) st.pop();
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

    cout << "Nhap dinh goc cua cay khung DFS: ";
    cin >> root;
    if (root < 1 || root > n) {
        cout << "Dinh goc khong hop le.\n";
        return 0;
    }

    dfsSpanningTree(root);

    if ((int)treeEdges.size() < n - 1) {
        cout << "Do thi khong lien thong, khong co cay khung.\n";
        cout << "Cac canh cay DFS cua thanh phan chua dinh " << root << ": ";
    } else {
        cout << "Cay khung DFS: ";
    }

    for (auto edge : treeEdges) {
        cout << '(' << edge.first << ',' << edge.second << ") ";
    }
    cout << '\n';

    return 0;
}
