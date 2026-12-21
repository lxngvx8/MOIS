#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_V = 300;

int getVertexIndex(const string& name, string names[], int& knownCount);
bool readAndBuildTree(ifstream& fin, int& n, int& root, string names[], int leftChild[], int rightChild[], string& errorMsg);
void preorderTraversal(int root, const int leftChild[], const int rightChild[], int order[], int& count);
void inorderTraversal(int root, const int leftChild[], const int rightChild[], int order[], int& count);
void postorderTraversal(int root, const int leftChild[], const int rightChild[], int order[], int& count);
void calcHeightAndBalance(int root, int n, const int leftChild[], const int rightChild[], int& treeHeight, bool& isBalanced);
string buildCanonicalCode(int root, int n, const int leftChild[], const int rightChild[]);
bool areTreesIsomorphic(int n1, int root1, const int left1[], const int right1[], int n2, int root2, const int left2[], const int right2[]);
void printTraversal(const string& title, const int order[], int count, const string names[]);
void printTreeInfo(const string& treeTitle, int n, int root, const string names[], const int leftChild[], const int rightChild[]);
void runTestFromFile(const string& filename);

int main() {
    setlocale(LC_ALL, "");
    string filename;
    while (true) {
        cout << "Введите имя файла с тестом (или 0 для выхода): ";
        if (!(cin >> filename) || filename == "0") {
            break;
        }
        runTestFromFile(filename);
    }
    return 0;
}

int getVertexIndex(const string& name, string names[], int& knownCount) {
    for (int i = 0; i < knownCount; i++) {
        if (names[i] == name) {
            return i;
        }
    }
    if (knownCount >= MAX_V) {
        return -1;
    }
    names[knownCount] = name;
    knownCount++;
    return knownCount - 1;
}

bool readAndBuildTree(ifstream& fin, int& n, int& root, string names[], int leftChild[], int rightChild[], string& errorMsg) {
    int m;
    if (!(fin >> n >> m)) {
        errorMsg = "не удалось прочитать число вершин и ребер";
        return false;
    }
    if (n < 0 || n > MAX_V || m < 0) {
        errorMsg = "некорректное число вершин или ребер";
        return false;
    }
    for (int i = 0; i < n; i++) {
        leftChild[i] = -1;
        rightChild[i] = -1;
    }
    if (n == 0) {
        if (m != 0) {
            errorMsg = "пустое дерево не может содержать ребра";
            return false;
        }
        root = -1;
        return true;
    }

    string rootName;
    if (!(fin >> rootName)) {
        errorMsg = "не удалось прочитать имя корня";
        return false;
    }

    int knownCount = 0;
    root = getVertexIndex(rootName, names, knownCount);

    int adj[MAX_V][4];
    int deg[MAX_V];
    for (int i = 0; i < MAX_V; i++) {
        deg[i] = 0;
    }

    bool structureError = false;
    for (int i = 0; i < m; i++) {
        string uName, vName;
        if (!(fin >> uName >> vName)) {
            errorMsg = "недостаточно ребер в файле";
            return false;
        }
        if (structureError) {
            continue;
        }
        int u = getVertexIndex(uName, names, knownCount);
        int v = getVertexIndex(vName, names, knownCount);
        if (u == -1 || v == -1 || knownCount > n) {
            errorMsg = "число различных вершин в списке ребер превышает n";
            structureError = true;
            continue;
        }
        if (u == v) {
            errorMsg = "обнаружена петля в вершине " + uName;
            structureError = true;
            continue;
        }
        bool duplicate = false;
        for (int j = 0; j < deg[u]; j++) {
            if (adj[u][j] == v) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            errorMsg = "обнаружено кратное ребро (" + uName + ", " + vName + ")";
            structureError = true;
            continue;
        }
        if (deg[u] >= 4 || deg[v] >= 4) {
            errorMsg = "степень вершины превышает допустимую для бинарного дерева";
            structureError = true;
            continue;
        }
        adj[u][deg[u]++] = v;
        adj[v][deg[v]++] = u;
    }

    if (structureError) {
        return false;
    }
    if (m != n - 1) {
        errorMsg = "число ребер не равно n - 1 (граф не является деревом)";
        return false;
    }

    bool visited[MAX_V];
    int parent[MAX_V];
    int q[MAX_V];
    for (int i = 0; i < n; i++) {
        visited[i] = false;
        parent[i] = -1;
    }

    int head = 0;
    int tail = 0;
    q[tail++] = root;
    visited[root] = true;
    int visitedCount = 1;

    while (head < tail) {
        int u = q[head++];
        for (int i = 0; i < deg[u]; i++) {
            int v = adj[u][i];
            if (v == parent[u]) {
                continue;
            }
            if (visited[v]) {
                errorMsg = "в графе обнаружен цикл";
                return false;
            }
            if (leftChild[u] == -1) {
                leftChild[u] = v;
            } else if (rightChild[u] == -1) {
                rightChild[u] = v;
            } else {
                errorMsg = "у вершины " + names[u] + " более двух потомков (дерево не является бинарным)";
                return false;
            }
            visited[v] = true;
            parent[v] = u;
            q[tail++] = v;
            visitedCount++;
        }
    }

    if (visitedCount != n) {
        errorMsg = "граф не является связным";
        return false;
    }
    return true;
}

void preorderTraversal(int root, const int leftChild[], const int rightChild[], int order[], int& count) {
    count = 0;
    if (root == -1) {
        return;
    }
    int st[MAX_V];
    int top = 0;
    st[top++] = root;
    while (top > 0) {
        int v = st[--top];
        order[count++] = v;
        if (rightChild[v] != -1) {
            st[top++] = rightChild[v];
        }
        if (leftChild[v] != -1) {
            st[top++] = leftChild[v];
        }
    }
}

void inorderTraversal(int root, const int leftChild[], const int rightChild[], int order[], int& count) {
    count = 0;
    if (root == -1) {
        return;
    }
    int st[MAX_V];
    int top = 0;
    int curr = root;
    while (curr != -1 || top > 0) {
        while (curr != -1) {
            st[top++] = curr;
            curr = leftChild[curr];
        }
        curr = st[--top];
        order[count++] = curr;
        curr = rightChild[curr];
    }
}

void postorderTraversal(int root, const int leftChild[], const int rightChild[], int order[], int& count) {
    count = 0;
    if (root == -1) {
        return;
    }
    int st1[MAX_V];
    int st2[MAX_V];
    int top1 = 0;
    int top2 = 0;
    st1[top1++] = root;
    while (top1 > 0) {
        int v = st1[--top1];
        st2[top2++] = v;
        if (leftChild[v] != -1) {
            st1[top1++] = leftChild[v];
        }
        if (rightChild[v] != -1) {
            st1[top1++] = rightChild[v];
        }
    }
    while (top2 > 0) {
        order[count++] = st2[--top2];
    }
}

void calcHeightAndBalance(int root, int n, const int leftChild[], const int rightChild[], int& treeHeight, bool& isBalanced) {
    if (root == -1 || n == 0) {
        treeHeight = -1;
        isBalanced = true;
        return;
    }
    int order[MAX_V];
    int count = 0;
    postorderTraversal(root, leftChild, rightChild, order, count);

    int h[MAX_V];
    for (int i = 0; i < n; i++) {
        h[i] = 0;
    }
    isBalanced = true;

    for (int i = 0; i < count; i++) {
        int v = order[i];
        int hL = (leftChild[v] == -1) ? -1 : h[leftChild[v]];
        int hR = (rightChild[v] == -1) ? -1 : h[rightChild[v]];
        h[v] = (hL > hR ? hL : hR) + 1;
        int diff = hL - hR;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff > 1) {
            isBalanced = false;
        }
    }
    treeHeight = h[root];
}

string buildCanonicalCode(int root, int n, const int leftChild[], const int rightChild[]) {
    if (root == -1 || n == 0) {
        return "";
    }
    int order[MAX_V];
    int count = 0;
    postorderTraversal(root, leftChild, rightChild, order, count);

    string code[MAX_V];
    for (int i = 0; i < count; i++) {
        int v = order[i];
        int l = leftChild[v];
        int r = rightChild[v];
        if (l == -1 && r == -1) {
            code[v] = "()";
        } else if (l != -1 && r == -1) {
            code[v] = "(" + code[l] + ")";
        } else if (l == -1 && r != -1) {
            code[v] = "(" + code[r] + ")";
        } else {
            if (code[l] <= code[r]) {
                code[v] = "(" + code[l] + code[r] + ")";
            } else {
                code[v] = "(" + code[r] + code[l] + ")";
            }
        }
    }
    return code[root];
}

bool areTreesIsomorphic(int n1, int root1, const int left1[], const int right1[], int n2, int root2, const int left2[], const int right2[]) {
    if (n1 != n2) {
        return false;
    }
    if (n1 == 0) {
        return true;
    }
    string code1 = buildCanonicalCode(root1, n1, left1, right1);
    string code2 = buildCanonicalCode(root2, n2, left2, right2);
    return code1 == code2;
}

void printTraversal(const string& title, const int order[], int count, const string names[]) {
    cout << title << ": ";
    if (count == 0) {
        cout << "(пусто)" << endl;
        return;
    }
    for (int i = 0; i < count; i++) {
        cout << names[order[i]];
        if (i + 1 < count) {
            cout << " ";
        }
    }
    cout << endl;
}

void printTreeInfo(const string& treeTitle, int n, int root, const string names[], const int leftChild[], const int rightChild[]) {
    int pre[MAX_V], ino[MAX_V], post[MAX_V];
    int cPre = 0, cIn = 0, cPost = 0;
    preorderTraversal(root, leftChild, rightChild, pre, cPre);
    inorderTraversal(root, leftChild, rightChild, ino, cIn);
    postorderTraversal(root, leftChild, rightChild, post, cPost);

    int height = -1;
    bool balanced = true;
    calcHeightAndBalance(root, n, leftChild, rightChild, height, balanced);

    cout << treeTitle << " (вершин: " << n << "):" << endl;
    printTraversal("  Прямой обход", pre, cPre, names);
    printTraversal("  Симметричный обход", ino, cIn, names);
    printTraversal("  Обратный обход", post, cPost, names);
    cout << "  Высота дерева: " << height << endl;
    cout << "  Сбалансированность: " << (balanced ? "да" : "нет") << endl;
}

void runTestFromFile(const string& filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Ошибка: не удалось открыть файл " << filename << endl;
        cout << "----------------------------------------" << endl;
        return;
    }

    int n1 = 0, root1 = -1;
    string names1[MAX_V];
    int left1[MAX_V], right1[MAX_V];
    string err1;

    int n2 = 0, root2 = -1;
    string names2[MAX_V];
    int left2[MAX_V], right2[MAX_V];
    string err2;

    cout << "Тест из файла: " << filename << endl;

    bool ok1 = readAndBuildTree(fin, n1, root1, names1, left1, right1, err1);
    bool ok2 = false;
    if (ok1) {
        ok2 = readAndBuildTree(fin, n2, root2, names2, left2, right2, err2);
    }
    fin.close();

    if (!ok1) {
        cout << "Ошибка в дереве T1: " << err1 << endl;
        cout << "Проверка на изоморфность невозможна." << endl;
        cout << "----------------------------------------" << endl;
        return;
    }
    if (!ok2) {
        cout << "Ошибка в дереве T2: " << err2 << endl;
        cout << "Проверка на изоморфность невозможна." << endl;
        cout << "----------------------------------------" << endl;
        return;
    }

    printTreeInfo("Дерево T1", n1, root1, names1, left1, right1);
    printTreeInfo("Дерево T2", n2, root2, names2, left2, right2);

    string code1 = buildCanonicalCode(root1, n1, left1, right1);
    string code2 = buildCanonicalCode(root2, n2, left2, right2);
    if (n1 <= 20 && n2 <= 20) {
        cout << "Канонический код T1: " << code1 << endl;
        cout << "Канонический код T2: " << code2 << endl;
    }

    if (areTreesIsomorphic(n1, root1, left1, right1, n2, root2, left2, right2)) {
        cout << "Результат: деревья T1 и T2 изоморфны." << endl;
    } else {
        cout << "Результат: деревья T1 и T2 не изоморфны." << endl;
    }
    cout << "----------------------------------------" << endl;
}
