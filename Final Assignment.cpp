#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
using namespace std;

/////////////////////////////////////////////
// GOODS ADT
/////////////////////////////////////////////
class Goods {
private:
    string name;
    string type;
    float weight;

public:
    Goods(string n, string t, float w) {
        if (w <= 0) {
            throw invalid_argument("Weight must be positive");
        }
        name = n;
        type = t;
        weight = w;
    }

    void updateWeight(float w) {
        if (w <= 0) {
            throw invalid_argument("Invalid weight update");
        }
        weight = w;
    }

    void display() {
        cout << "Name: " << name
            << ", Type: " << type
            << ", Weight: " << weight << endl;
    }

    float getWeight() {
        return weight;
    }
};

/////////////////////////////////////////////
// QUEUE (FIFO) - TRUCK MANAGEMENT
/////////////////////////////////////////////
void queueExample() {
    queue<string> trucks;

    trucks.push("Truck A");
    trucks.push("Truck B");
    trucks.push("Truck C");

    cout << "\nTruck Processing Order (FIFO):\n";
    while (!trucks.empty()) {
        cout << trucks.front() << " is loading...\n";
        trucks.pop();
    }
}

/////////////////////////////////////////////
// STACK (LIFO) - FUNCTION CALL SIMULATION
/////////////////////////////////////////////
void stackExample() {
    stack<string> calls;

    calls.push("main()");
    calls.push("loadTruck()");
    calls.push("validateCargo()");

    cout << "\nFunction Call Stack (LIFO):\n";
    while (!calls.empty()) {
        cout << "Returning from: " << calls.top() << endl;
        calls.pop();
    }
}

/////////////////////////////////////////////
// SORTING ALGORITHMS
/////////////////////////////////////////////

// Bubble Sort
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] < arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// QuickSort
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] > pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void sortingExample() {
    vector<int> weights = { 120, 450, 300, 200, 150, 600, 700, 250, 100, 350, 400, 500 };

    vector<int> bubble = weights;
    vector<int> quick = weights;

    bubbleSort(bubble);
    quickSort(quick, 0, quick.size() - 1);

    cout << "\nBubble Sort Result:\n";
    for (int w : bubble) cout << w << " ";

    cout << "\nQuickSort Result:\n";
    for (int w : quick) cout << w << " ";
    cout << endl;
}

/////////////////////////////////////////////
// AVL TREE IMPLEMENTATION
/////////////////////////////////////////////
struct Node {
    int key;
    Node* left;
    Node* right;
    int height;
};

int height(Node* n) {
    return (n == NULL) ? 0 : n->height;
}

int getBalance(Node* n) {
    return (n == NULL) ? 0 : height(n->left) - height(n->right);
}

Node* newNode(int key) {
    Node* node = new Node();
    node->key = key;
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

Node* insert(Node* node, int key) {
    if (node == NULL)
        return newNode(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node;

    node->height = 1 + max(height(node->left), height(node->right));

    int balance = getBalance(node);

    // Rotations
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        cout << root->key << " ";
        inorder(root->right);
    }
}

/////////////////////////////////////////////
// MAIN PROGRAM
/////////////////////////////////////////////
int main() {

    cout << "=== GOODS SYSTEM ===\n";
    Goods g1("Laptop", "Electronics", 2.5);
    g1.display();

    queueExample();
    stackExample();
    sortingExample();

    cout << "\nAVL Tree (Inventory System):\n";
    Node* root = NULL;

    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 10);
    root = insert(root, 25);

    cout << "Inorder Traversal: ";
    inorder(root);
    cout << endl;

    return 0;
}