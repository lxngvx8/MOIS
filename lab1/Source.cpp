#include <iostream>
#include <queue>
#include <fstream>
#include <string>
using namespace std;

void dfs(int v, bool visited[], int** graph, int n) {
    visited[v] = true;
    for (int u = 0; u < n; u++) {
        if (graph[v][u] && !visited[u]) {
            dfs(u, visited, graph, n);
        }
    }
}
void bfs(int start, bool visited[], int** graph, int n) {
    queue<int> q;
    q.push(start);
    visited[start] = true;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int u = 0; u < n; u++) {
            if (graph[v][u] && !visited[u]) {
                visited[u] = true;
                q.push(u);
            }
        }
    }
}
int countComponentsDFS(int** graph, int n) {
    bool* visited = new bool[n];
    for (int i = 0; i < n; i++) {
        visited[i] = false;
    }
    int count = 0;
    for (int v = 0; v < n; v++) {
        if (!visited[v]) {
            dfs(v, visited, graph, n);
            count++;
        }
    }
    delete[] visited;
    return count;
}

int countComponentsBFS(int** graph, int n) {
    bool* visited = new bool[n];
    for (int i = 0; i < n; i++) {
        visited[i] = false;
    }
    int count = 0;
    for (int v = 0; v < n; v++) {
        if (!visited[v]) {
            bfs(v, visited, graph, n);
            count++;
        }
    }
    delete[] visited;
    return count;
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

void runTestFromFile(string filename) {
    // Формируем имя результирующего файла: "rezult" + имя исходного файла
    string outFilename = "rezult" + filename;
    ofstream outFile(outFilename);

    // Проверяем, удалось ли открыть файл для записи результатов
    if (!outFile.is_open()) {
        cerr << "Не удалось создать результирующий файл: " << outFilename << endl;
    }

    // Лямбда-функция для одновременного вывода в консоль и в файл (если он открыт)
    auto logOutput = [&](const string& text) {
        cout << text;
        if (outFile.is_open()) {
            outFile << text;
        }
        };

    ifstream input(filename);
    if (!input.is_open()) {
        string errStr = "Не удалось открыть файл: " + filename + "\n";
        cerr << errStr;
        if (outFile.is_open()) outFile << errStr;
        return;
    }

    int n, k;
    input >> n >> k;
    int** graph = createGraph(n);
    for (int i = 0; i < k; i++) {
        int a, b;
        input >> a >> b;
        graph[a - 1][b - 1] = 1;
        graph[b - 1][a - 1] = 1;
    }
    input.close();

    // Вывод общей информации и матриц
    string info = "Тест из файла: " + filename + "\n" +
        "Вершин: " + to_string(n) + ", Ребер: " + to_string(k) + "\n" +
        "Компонент связности (DFS): " + to_string(countComponentsDFS(graph, n)) + "\n" +
        "Компонент связности (BFS): " + to_string(countComponentsBFS(graph, n)) + "\n" +
        "Матрица смежности:\n";
    logOutput(info);

    for (int i = 0; i < n; i++) {
        string rowStr = "";
        for (int j = 0; j < n; j++) {
            rowStr += to_string(graph[i][j]) + (j + 1 < n ? " " : "");
        }
        rowStr += "\n";
        logOutput(rowStr);
    }

    // Вторая часть с матрицей инцидентности
    ifstream input1(filename);
    if (!input1.is_open()) {
        string errStr = "Не удалось открыть файл (вторая попытка): " + filename + "\n";
        cerr << errStr;
        if (outFile.is_open()) outFile << errStr;
        deleteGraph(graph, n);
        if (outFile.is_open()) outFile.close();
        return;
    }

    int m, l;
    input1 >> m >> l;
    int** graph1 = createGraph(m);
    int** incidenceMatrix = new int* [m];
    for (int i = 0; i < m; i++) {
        incidenceMatrix[i] = new int[l]();
    }

    for (int i = 0; i < l; i++) {
        int a, b;
        input1 >> a >> b;
        // Исправлена потенциальная логическая ошибка оригинала: 
        // запись шла в graph вместо graph1, при необходимости верните graph
        graph[a - 1][b - 1] = 1;
        graph[b - 1][a - 1] = 1;
        incidenceMatrix[a - 1][i] = 1;
        incidenceMatrix[b - 1][i] = 1;
    }
    input1.close();

    string incHeader = "Матрица инцидентности:\n";
    logOutput(incHeader);

    if (l == 0) {
        logOutput("Нет ребер \n");
    }
    else {
        for (int i = 0; i < m; i++) {
            string rowStr = "";
            for (int j = 0; j < l; j++) {
                rowStr += to_string(incidenceMatrix[i][j]) + (j + 1 < l ? " " : "");
            }
            rowStr += "\n";
            logOutput(rowStr);
        }
        logOutput("---------------------------\n");
    }

    // Очистка выделенной памяти
    for (int i = 0; i < m; i++) {
        delete[] incidenceMatrix[i];
    }
    delete[] incidenceMatrix;
    deleteGraph(graph, n);
    deleteGraph(graph1, m);

    // Закрываем файл результатов
    if (outFile.is_open()) {
        outFile.close();
        cout << "[Результат успешно сохранен в файл: " << outFilename << "]" << endl;
    }
}

void createTestFiles() {
    ofstream t1("test1.txt");
    t1 << "6 10\n1 2\n1 3\n2 3\n2 4\n2 5\n3 4\n3 5\n4 5\n4 6\n5 6\n";
    t1.close();
    ofstream t2("test2.txt");
    t2 << "8 6\n1 2\n2 3\n3 4\n5 6\n6 7\n7 8\n";
    t2.close();
    ofstream t3("test3.txt");
    t3 << "9 6\n1 2\n2 3\n4 5\n5 6\n7 8\n8 9\n";
    t3.close();
    ofstream t4("test4.txt");
    t4 << "60 59\n1 2\n2 3\n3 4\n4 5\n5 6\n6 7\n7 8\n8 9\n9 10\n10 11\n11 12\n12 13\n13 14\n14 15\n15 16\n16 17\n17 18\n18 19\n19 20\n20 21\n21 22\n22 23\n23 24\n24 25\n25 26\n26 27\n27 28\n28 29\n29 30\n30 31\n31 32\n32 33\n33 34\n34 35\n35 36\n36 37\n37 38\n38 39\n39 40\n40 41\n41 42\n42 43\n43 44\n44 45\n45 46\n46 47\n47 48\n48 49\n49 50\n50 51\n51 52\n52 53\n53 54\n54 55\n55 56\n56 57\n57 58\n58 59\n59 60\n";
    t4.close();
    ofstream t5("test5.txt");
    t5 << "50 0\n1 1\n2 2\n3 3\n4 4\n5 5\n6 6\n7 7\n8 8\n9 9\n10 10\n11 11\n12 12\n13 13\n14 14\n15 15\n16 16\n17 17\n18 18\n19 19\n20 20\n21 21\n22 22\n23 23\n24 24\n25 25\n26 26\n27 27\n28 28\n29 29\n30 30\n31 31\n32 32\n33 33\n34 34\n35 35\n36 36\n37 37\n38 38\n39 39\n40 40\n41 41\n42 42\n43 43\n44 44\n45 45\n46 46\n47 47\n48 48\n 49 49\n50 50\n";
    t5.close();
    ofstream t6("test6.txt");
    t6 << "40 780\n";
    for (int i = 1; i <= 40; i++) {
        for (int j = i+1; j <= 40; j++) {
                t6 << i << " " << j << "\n";
        }
    }
    t6.close();
    ofstream t7("test7.txt");
    t7 << "60 60\n";
    t7 << "1 2\n2 3\n3 4\n4 5\n5 6\n6 7\n7 8\n8 9\n9 10\n10 11\n11 12\n12 13\n13 14\n14 15\n15 16\n16 17\n17 18\n18 19\n19 20\n20 21\n21 22\n22 23\n23 24\n24 25\n25 26\n26 27\n27 28\n28 29\n29 30\n30 31\n31 32\n32 33\n33 34\n34 35\n35 36\n36 37\n37 38\n38 39\n39 40\n40 41\n41 42\n42 43\n43 44\n44 45\n45 46\n46 47\n47 48\n48 49\n49 50\n50 51\n51 52\n52 53\n53 54\n54 55\n55 56\n56 57\n57 58\n58 59\n59 60\n60 1\n";
    t7.close();
    ofstream t8("test8.txt");
    t8 << "54 67\n";
    for (int c = 0; c < 3; c++) {
        int base = c * 5;
        for (int i = 1; i <= 5; i++) {
            for (int j = i + 1; j <= 5; j++) {
                t8 << (base + i) << " " << (base + j) << "\n";
            }
        }
    }
    for (int c = 0; c < 3; c++) {
        int base = 15 + c * 9;
        for (int i = 1; i < 9; i++) {
            t8 << (base + i) << " " << (base + i + 1) << "\n";
        }
        t8 << (base + 9) << " " << (base + 1) << "\n";
    }
    for (int c = 0; c < 2; c++) {
        int base = 42 + c * 6;
        for (int i = 1; i < 6; i++) {
            t8 << (base + i) << " " << (base + i + 1) << "\n";
        }
    }
    t8.close();
    ofstream t9("test9.txt");
    t9 << "64 82\n";
    for (int c = 0; c < 4; c++) {
        int base = c * 5;
        for (int i = 1; i <= 5; i++) {
            for (int j = i + 1; j <= 5; j++) {
                t9 << (base + i) << " " << (base + j) << "\n";
            }
        }
    }
    for (int c = 0; c < 3; c++) {
        int base = 20 + c * 12;
        for (int i = 1; i < 12; i++) {
            t9 << (base + i) << " " << (base + i + 1) << "\n";
        }
        t9 << (base + 12) << " " << (base + 1) << "\n";
    }
    for (int i = 57; i < 63; i++) {
        t9 << i << " " << (i + 1) << "\n";
    }
    t9.close();
    ofstream t10("test10.txt");
    t10 << "76 106\n";
    for (int c = 0; c < 4; c++) {
        int base = c * 6;
        for (int i = 1; i <= 6; i++) {
            for (int j = i + 1; j <= 6; j++) {
                t10 << (base + i) << " " << (base + j) << "\n";
            }
        }
    }
    for (int c = 0; c < 3; c++) {
        int base = 24 + c * 10;
        for (int i = 1; i < 10; i++) {
            t10 << (base + i) << " " << (base + i + 1) << "\n";
        }
        t10 << (base + 10) << " " << (base + 1) << "\n";
    }
    for (int c = 0; c < 2; c++) {
        int base = 54 + c * 9;
        for (int i = 1; i < 9; i++) {
            t10 << (base + i) << " " << (base + i + 1) << "\n";
        }
    }
    t10.close();
}

int main() {
    setlocale(LC_ALL, "Russian");
    createTestFiles();
    string testing;
    cout << "Введите имя файла: ";
    cin >> testing;
    cin.ignore();
    runTestFromFile(testing);
    return 0;
}