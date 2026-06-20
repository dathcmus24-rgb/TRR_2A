#include <iostream>
#include <queue>
#include <set>
#include <vector>
using namespace std;

struct Node {
    int data;
    vector<Node*> children;

    explicit Node(int value) : data(value) {}
};

Node* buildGeneralTree() {
    int height;
    cout << "Nhap chieu cao cua cay: ";
    cin >> height;

    if (height <= 0) return nullptr;

    int rootValue;
    cout << "Nhap gia tri nut goc: ";
    cin >> rootValue;

    Node* root = new Node(rootValue);
    queue<Node*> currentLevel;
    currentLevel.push(root);

    for (int level = 2; level <= height; ++level) {
        int nodesInLevel = (int)currentLevel.size();
        if (nodesInLevel == 0) break;

        cout << "Hang thu " << level << ":\n";
        for (int i = 0; i < nodesInLevel; ++i) {
            Node* parent = currentLevel.front();
            currentLevel.pop();

            int numberOfChildren;
            cout << "Nhap so con cua dinh [" << parent->data << "] (nhap 0 neu khong co): ";
            cin >> numberOfChildren;

            if (numberOfChildren < 0) {
                cout << "So con khong hop le, xem nhu bang 0.\n";
                numberOfChildren = 0;
            }

            if (numberOfChildren > 0) {
                cout << "Nhap lan luot " << numberOfChildren << " con cua [" << parent->data << "]: ";
                for (int j = 0; j < numberOfChildren; ++j) {
                    int childValue;
                    cin >> childValue;
                    Node* child = new Node(childValue);
                    parent->children.push_back(child);
                    currentLevel.push(child);
                }
            }
        }
    }

    return root;
}

bool canInOrder(Node* root) {
    if (root == nullptr) return true;
    if (root->children.size() > 2) return false;
    for (Node* child : root->children) {
        if (!canInOrder(child)) return false;
    }
    return true;
}

void preOrder(Node* root) {
    if (root == nullptr) return;
    cout << root->data << ' ';
    for (Node* child : root->children) preOrder(child);
}

void inOrder(Node* root) {
    if (root == nullptr) return;
    if (!root->children.empty()) inOrder(root->children[0]);
    cout << root->data << ' ';
    if (root->children.size() == 2) inOrder(root->children[1]);
}

void postOrder(Node* root) {
    if (root == nullptr) return;
    for (Node* child : root->children) postOrder(child);
    cout << root->data << ' ';
}

void deleteTree(Node* root) {
    if (root == nullptr) return;
    for (Node* child : root->children) deleteTree(child);
    delete root;
}

int main() {
    Node* root = buildGeneralTree();

    if (root == nullptr) {
        cout << "Cay rong.\n";
        return 0;
    }

    cout << "Duyet truoc: ";
    preOrder(root);
    cout << '\n';

    if (canInOrder(root)) {
        cout << "Duyet trong: ";
        inOrder(root);
        cout << '\n';
    } else {
        cout << "Khong the duyet trong vi cay khong phai cay nhi phan.\n";
    }

    cout << "Duyet sau: ";
    postOrder(root);
    cout << '\n';

    deleteTree(root);
    return 0;
}
