#include <iostream>
#include <stack>
#include <vector>
using namespace std;

int n, m;
vector<vector<int>> g;
vector<int> degreeVertex;

void dfsConnected(int u, vector<bool>& visited) {
    visited[u] = true;
    for (int v = 1; v <= n; ++v) {
        if (g[u][v] > 0 && !visited[v]) dfsConnected(v, visited);
    }
}

bool isConnectedIgnoringIsolated() {
    int start = -1;
    for (int i = 1; i <= n; ++i) {
        if (degreeVertex[i] > 0) {
            start = i;
            break;
        }
    }

    if (start == -1) return true;

    vector<bool> visited(n + 1, false);
    dfsConnected(start, visited);

    for (int i = 1; i <= n; ++i) {
        if (degreeVertex[i] > 0 && !visited[i]) return false;
    }
    return true;
}

vector<int> findEulerTrail(int start) {
    vector<vector<int>> temp = g;
    vector<int> result;
    stack<int> st;
    st.push(start);

    while (!st.empty()) {
        int u = st.top();
        int v = -1;

        for (int i = 1; i <= n; ++i) {
            if (temp[u][i] > 0) {
                v = i;
                break;
            }
        }

        if (v != -1) {
            st.push(v);
            if (u == v) temp[u][v] -= 2;
            else {
                --temp[u][v];
                --temp[v][u];
            }
        } else {
            result.push_back(u);
            st.pop();
        }
    }

    return vector<int>(result.rbegin(), result.rend());
}

void printSequence(const vector<int>& path) {
    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i];
        if (i + 1 < path.size()) cout << " -> ";
    }
    cout << '\n';
}

int main() {
    cout << "Nhap so dinh: ";
    cin >> n;
    cout << "Nhap so canh: ";
    cin >> m;

    g.assign(n + 1, vector<int>(n + 1, 0));
    degreeVertex.assign(n + 1, 0);

    cout << "\nNhap cac canh (u v) cua do thi vo huong:\n";
    for (int i = 1; i <= m; ++i) {
        int u, v;
        cout << "Canh thu " << i << ": ";
        cin >> u >> v;
        if (u < 1 || u > n || v < 1 || v > n) {
            cout << "Canh khong hop le, bo qua.\n";
            continue;
        }

        if (u == v) {
            g[u][v] += 2;
            degreeVertex[u] += 2;
        } else {
            ++g[u][v];
            ++g[v][u];
            ++degreeVertex[u];
            ++degreeVertex[v];
        }
    }

    int start;
    cout << "Nhap dinh bat dau mong muon: ";
    cin >> start;
    if (start < 1 || start > n) {
        cout << "Dinh bat dau khong hop le.\n";
        return 0;
    }

    if (!isConnectedIgnoringIsolated()) {
        cout << "Do thi khong lien thong nen khong co duong di/chu trinh Euler.\n";
        return 0;
    }

    vector<int> oddVertices;
    for (int i = 1; i <= n; ++i) {
        if (degreeVertex[i] % 2 != 0) oddVertices.push_back(i);
    }

    if (m == 0) {
        cout << "Do thi khong co canh. Chu trinh Euler rong tai dinh " << start << ".\n";
        return 0;
    }

    if (oddVertices.empty()) {
        if (degreeVertex[start] == 0) {
            for (int i = 1; i <= n; ++i) {
                if (degreeVertex[i] > 0) {
                    start = i;
                    break;
                }
            }
        }
        cout << "Do thi Euler. Chu trinh Euler:\n";
        printSequence(findEulerTrail(start));
    } else if (oddVertices.size() == 2) {
        if (start != oddVertices[0] && start != oddVertices[1]) start = oddVertices[0];
        cout << "Do thi nua Euler. Duong di Euler:\n";
        printSequence(findEulerTrail(start));
    } else {
        cout << "Do thi khong co duong di Euler va khong co chu trinh Euler.\n";
        cout << "So dinh bac le: " << oddVertices.size() << '\n';
    }

    return 0;
}
