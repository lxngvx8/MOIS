#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
using namespace std;

int** createGraph(int n);
void deleteGraph(int** graph, int n);
int** transposeGraph(int** graph, int n);
void sortArray(int* arr, int len);
void sortEdges(int* uArr, int* vArr, int len);
void printVertex(int v, bool useLetters);
void findSCC(int** graph, int n, bool useLetters);
void findBiconnected(int** graph, int n, int m, bool useLetters);
void runTestFromFile(const char* filename);

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    string filename;
    while (true) {
        cout << "Введите имя файла (или 0 для выхода): ";
        if (!(cin >> filename) || filename == "0") {
            break;
        }
        runTestFromFile(filename.c_str());
    }
    return 0;
}

int** createGraph(int n) {
    int** graph = new int* [n];
    for (int i = 0; i < n; i++) {
        graph[i] = new int[n];
        for (int j = 0; j < n; j++) {
            graph[i][j] = 0;
        }
    }
    return graph;
}

void deleteGraph(int** graph, int n) {
    for (int i = 0; i < n; i++) {
        delete[] graph[i];
    }
    delete[] graph;
}

int** transposeGraph(int** graph, int n) {
    int** trans = createGraph(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            trans[j][i] = graph[i][j];
        }
    }
    return trans;
}

void sortArray(int* arr, int len) {
    for (int i = 0; i < len - 1; i++) {
        for (int j = 0; j < len - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
}

void sortEdges(int* uArr, int* vArr, int len) {
    for (int i = 0; i < len; i++) {
        if (uArr[i] > vArr[i]) {
            int tmp = uArr[i];
            uArr[i] = vArr[i];
            vArr[i] = tmp;
        }
    }
    for (int i = 0; i < len - 1; i++) {
        for (int j = 0; j < len - 1 - i; j++) {
            if (uArr[j] > uArr[j + 1] || (uArr[j] == uArr[j + 1] && vArr[j] > vArr[j + 1])) {
                int tu = uArr[j];
                int tv = vArr[j];
                uArr[j] = uArr[j + 1];
                vArr[j] = vArr[j + 1];
                uArr[j + 1] = tu;
                vArr[j + 1] = tv;
            }
        }
    }
}

void printVertex(int v, bool useLetters) {
    if (useLetters) {
        cout << (char)('a' + v);
    }
    else {
        cout << (v + 1);
    }
}

void findSCC(int** graph, int n, bool useLetters) {
    bool* visited = new bool[n];
    int* stackV = new int[n];
    int* nextNbr = new int[n];
    int* order = new int[n];
    int orderLen = 0;
    for (int i = 0; i < n; i++) {
        visited[i] = false;
    }
    for (int start = 0; start < n; start++) {
        if (visited[start]) {
            continue;
        }
        int top = 0;
        stackV[0] = start;
        nextNbr[0] = 0;
        visited[start] = true;
        while (top >= 0) {
            int u = stackV[top];
            bool found = false;
            while (nextNbr[top] < n) {
                int v = nextNbr[top]++;
                if (graph[u][v] > 0 && !visited[v]) {
                    visited[v] = true;
                    top++;
                    stackV[top] = v;
                    nextNbr[top] = 0;
                    found = true;
                    break;
                }
            }
            if (!found) {
                order[orderLen++] = u;
                top--;
            }
        }
    }
    int** trans = transposeGraph(graph, n);
    for (int i = 0; i < n; i++) {
        visited[i] = false;
    }
    int* comp = new int[n];
    int* compId = new int[n];
    int compCount = 0;
    cout << "Компоненты сильной связности (алгоритм Косарайю):" << endl;
    for (int i = orderLen - 1; i >= 0; i--) {
        int start = order[i];
        if (visited[start]) {
            continue;
        }
        compCount++;
        int compLen = 0;
        int top = 0;
        stackV[0] = start;
        visited[start] = true;
        while (top >= 0) {
            int u = stackV[top--];
            comp[compLen++] = u;
            compId[u] = compCount;
            for (int v = 0; v < n; v++) {
                if (trans[u][v] > 0 && !visited[v]) {
                    visited[v] = true;
                    stackV[++top] = v;
                }
            }
        }
        sortArray(comp, compLen);
        cout << "КСС " << compCount << ": { ";
        for (int j = 0; j < compLen; j++) {
            printVertex(comp[j], useLetters);
            if (j + 1 < compLen) cout << ", ";
        }
        cout << " }" << endl;
    }
    cout << "Всего компонент сильной связности: " << compCount << endl;
    cout << "Дуги между компонентами: ";
    bool hasCross = false;
    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            if (graph[u][v] > 0 && compId[u] != compId[v]) {
                if (hasCross) cout << ", ";
                cout << "(";
                printVertex(u, useLetters);
                cout << ",";
                printVertex(v, useLetters);
                cout << ")";
                hasCross = true;
            }
        }
    }
    if (!hasCross) {
        cout << "нет";
    }
    cout << endl;
    delete[] visited;
    delete[] stackV;
    delete[] nextNbr;
    delete[] order;
    delete[] comp;
    delete[] compId;
    deleteGraph(trans, n);
}

void findBiconnected(int** graph, int n, int m, bool useLetters) {
    int* tin = new int[n];
    int* low = new int[n];
    int* parent = new int[n];
    bool* isArt = new bool[n];
    int* stackV = new int[n];
    int* nextNbr = new int[n];
    int maxEdges = m + n + 5;
    if (maxEdges < n * n) {
        maxEdges = n * n;
    }
    int* edgeU = new int[maxEdges];
    int* edgeV = new int[maxEdges];
    int edgeTop = 0;
    int* bridgeU = new int[n + 1];
    int* bridgeV = new int[n + 1];
    int bridgeCount = 0;
    bool* inBlock = new bool[n];
    int* blockVerts = new int[n];
    for (int i = 0; i < n; i++) {
        tin[i] = -1;
        low[i] = 0;
        parent[i] = -1;
        isArt[i] = false;
    }
    int timer = 0;
    int blockCount = 0;
    cout << "Компоненты двусвязности (алгоритм Тарьяна):" << endl;
    for (int start = 0; start < n; start++) {
        if (tin[start] != -1) {
            continue;
        }
        bool isolated = true;
        for (int v = 0; v < n; v++) {
            if (v != start && graph[start][v] > 0) {
                isolated = false;
                break;
            }
        }
        if (isolated) {
            tin[start] = low[start] = timer++;
            blockCount++;
            cout << "Блок " << blockCount << ": вершины { ";
            printVertex(start, useLetters);
            cout << " }, ребра: нет (изолированная вершина)" << endl;
            continue;
        }
        int top = 0;
        stackV[0] = start;
        nextNbr[0] = 0;
        tin[start] = low[start] = timer++;
        int rootChildren = 0;
        while (top >= 0) {
            int u = stackV[top];
            bool descended = false;
            while (nextNbr[top] < n) {
                int v = nextNbr[top]++;
                if (v == u || graph[u][v] == 0) {
                    continue;
                }
                if (tin[v] == -1) {
                    parent[v] = u;
                    if (u == start) {
                        rootChildren++;
                    }
                    edgeU[edgeTop] = u;
                    edgeV[edgeTop] = v;
                    edgeTop++;
                    tin[v] = low[v] = timer++;
                    top++;
                    stackV[top] = v;
                    nextNbr[top] = 0;
                    descended = true;
                    break;
                }
                else if (v != parent[u] && tin[v] < tin[u]) {
                    edgeU[edgeTop] = u;
                    edgeV[edgeTop] = v;
                    edgeTop++;
                    if (tin[v] < low[u]) {
                        low[u] = tin[v];
                    }
                }
            }
            if (!descended) {
                top--;
                int p = parent[u];
                if (p != -1) {
                    if (low[u] < low[p]) {
                        low[p] = low[u];
                    }
                    if (low[u] > tin[p]) {
                        bridgeU[bridgeCount] = p;
                        bridgeV[bridgeCount] = u;
                        bridgeCount++;
                    }
                    if ((p == start && rootChildren > 1) || (p != start && low[u] >= tin[p])) {
                        isArt[p] = true;
                    }
                    if (low[u] >= tin[p]) {
                        blockCount++;
                        for (int k = 0; k < n; k++) {
                            inBlock[k] = false;
                        }
                        int bVertLen = 0;
                        int bEdgeCount = 0;
                        int* tmpU = new int[edgeTop + 1];
                        int* tmpV = new int[edgeTop + 1];
                        while (edgeTop > 0) {
                            edgeTop--;
                            int eu = edgeU[edgeTop];
                            int ev = edgeV[edgeTop];
                            tmpU[bEdgeCount] = eu;
                            tmpV[bEdgeCount] = ev;
                            bEdgeCount++;
                            if (!inBlock[eu]) {
                                inBlock[eu] = true;
                                blockVerts[bVertLen++] = eu;
                            }
                            if (!inBlock[ev]) {
                                inBlock[ev] = true;
                                blockVerts[bVertLen++] = ev;
                            }
                            if (eu == p && ev == u) {
                                break;
                            }
                        }
                        sortArray(blockVerts, bVertLen);
                        sortEdges(tmpU, tmpV, bEdgeCount);
                        cout << "Блок " << blockCount << ": вершины { ";
                        for (int j = 0; j < bVertLen; j++) {
                            printVertex(blockVerts[j], useLetters);
                            if (j + 1 < bVertLen) cout << ", ";
                        }
                        cout << " }, ребра: ";
                        for (int j = 0; j < bEdgeCount; j++) {
                            cout << "(";
                            printVertex(tmpU[j], useLetters);
                            cout << ",";
                            printVertex(tmpV[j], useLetters);
                            cout << ")";
                            if (j + 1 < bEdgeCount) cout << ", ";
                        }
                        cout << endl;
                        delete[] tmpU;
                        delete[] tmpV;
                    }
                }
            }
        }
    }
    cout << "Всего компонент двусвязности: " << blockCount << endl;
    cout << "Точки сочленения: ";
    bool hasArt = false;
    for (int i = 0; i < n; i++) {
        if (isArt[i]) {
            if (hasArt) cout << ", ";
            printVertex(i, useLetters);
            hasArt = true;
        }
    }
    if (!hasArt) {
        cout << "нет";
    }
    cout << endl;
    sortEdges(bridgeU, bridgeV, bridgeCount);
    cout << "Мосты: ";
    if (bridgeCount == 0) {
        cout << "нет";
    }
    else {
        for (int i = 0; i < bridgeCount; i++) {
            if (i > 0) cout << ", ";
            cout << "(";
            printVertex(bridgeU[i], useLetters);
            cout << ",";
            printVertex(bridgeV[i], useLetters);
            cout << ")";
        }
    }
    cout << endl;
    delete[] tin;
    delete[] low;
    delete[] parent;
    delete[] isArt;
    delete[] stackV;
    delete[] nextNbr;
    delete[] edgeU;
    delete[] edgeV;
    delete[] bridgeU;
    delete[] bridgeV;
    delete[] inBlock;
    delete[] blockVerts;
}

void runTestFromFile(const char* filename) {
    ifstream input(filename);
    if (!input.is_open()) {
        cerr << "Ошибка: не удалось открыть файл: " << filename << endl;
        return;
    }
    int graphType, n, m;
    if (!(input >> graphType >> n >> m)) {
        cerr << "Ошибка: некорректный формат файла: " << filename << endl;
        input.close();
        return;
    }
    if (n <= 0) {
        cout << "Тест из файла: " << filename << endl;
        cout << "Граф пуст (0 вершин)." << endl;
        cout << "---------------------------" << endl;
        input.close();
        return;
    }
    int** graph = createGraph(n);
    bool useLetters = false;
    for (int i = 0; i < m; i++) {
        string s1, s2;
        input >> s1 >> s2;
        int a, b;
        if (s1[0] >= 'a' && s1[0] <= 'z') {
            a = s1[0] - 'a';
            useLetters = true;
        }
        else {
            a = stoi(s1) - 1;
        }
        if (s2[0] >= 'a' && s2[0] <= 'z') {
            b = s2[0] - 'a';
            useLetters = true;
        }
        else {
            b = stoi(s2) - 1;
        }
        if (a >= 0 && a < n && b >= 0 && b < n) {
            graph[a][b] = 1;
            if (graphType == 2) {
                graph[b][a] = 1;
            }
        }
    }
    input.close();
    cout << "Тест из файла: " << filename << endl;
    if (graphType == 1) {
        cout << "Тип графа: ориентированный (орграф)" << endl;
        cout << "Вершин: " << n << ", Дуг: " << m << endl;
        findSCC(graph, n, useLetters);
    }
    else {
        cout << "Тип графа: неориентированный" << endl;
        cout << "Вершин: " << n << ", Ребер: " << m << endl;
        findBiconnected(graph, n, m, useLetters);
    }
    cout << "Матрица смежности:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << graph[i][j] << (j + 1 < n ? " " : "");
        }
        cout << endl;
    }
    cout << "---------------------------" << endl;
    deleteGraph(graph, n);
}
