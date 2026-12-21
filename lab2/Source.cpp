#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

int n, m;
bool useLetters = false;
vector<vector<int>> a;
vector<vector<int>> adj;

// Класс-помощник для дублирования вывода (и в консоль, и в файл)
class TeeStream {
    ostream& out1;
    ostream& out2;
public:
    TeeStream(ostream& o1, ostream& o2) : out1(o1), out2(o2) {}

    template <typename T>
    TeeStream& operator<<(const T& value) {
        out1 << value;
        out2 << value;
        return *this;
    }

    // Поддержка манипуляторов (например, endl, setw, setprecision, fixed)
    TeeStream& operator<<(ostream& (*func)(ostream&)) {
        func(out1);
        func(out2);
        return *this;
    }
};

// Преобразование индекса вершины в строку (номер или буква)
string nm(int v) {
    if (useLetters) return string(1, char('a' + v));
    return to_string(v + 1);
}

// Парсинг вершины (поддержка чисел и букв)
int parseVertex(const string& s) {
    if (isalpha((unsigned char)s[0])) {
        useLetters = true;
        return tolower(s[0]) - 'a';
    }
    return stoi(s) - 1;
}

// Построение матриц и списков смежности по списку рёбер
void build(const vector<pair<int, int>>& e) {
    a.assign(n, vector<int>(n, 0));
    for (auto& p : e) {
        if (p.first != p.second) {
            a[p.first][p.second] = a[p.second][p.first] = 1;
        }
    }
    adj.assign(n, vector<int>());
    m = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (a[i][j]) {
                adj[i].push_back(j);
                if (i < j) m++;
            }
        }
    }
}

// Чтение графа из файла
bool readGraphFromFile(const string& filename) {
    ifstream f(filename);
    if (!f) return false;

    int k;
    f >> n >> k;
    vector<pair<int, int>> e;
    useLetters = false;

    for (int i = 0; i < k; i++) {
        string x, y;
        f >> x >> y;
        e.push_back({ parseVertex(x), parseVertex(y) });
    }
    f.close();
    build(e);
    return true;
}

// Проверка связности графа
bool connected() {
    vector<bool> seen(n, false);
    vector<int> st = { 0 };
    seen[0] = true;
    int cnt = 1;
    while (!st.empty()) {
        int v = st.back();
        st.pop_back();
        for (int u : adj[v]) {
            if (!seen[u]) {
                seen[u] = true;
                cnt++;
                st.push_back(u);
            }
        }
    }
    return cnt == n;
}

string joinPath(const vector<int>& p, const string& sep) {
    string s;
    for (size_t i = 0; i < p.size(); i++) {
        s += (i ? sep : "") + nm(p[i]);
    }
    return s;
}

// Алгоритм Хиерхольцера для поиска эйлерова цикла/пути
vector<int> hierholzer(int start) {
    vector<vector<int>> b = a;
    vector<int> st = { start }, res;
    while (!st.empty()) {
        int v = st.back();
        int u = -1;
        for (int j = 0; j < n; j++) {
            if (b[v][j]) { u = j; break; }
        }
        if (u != -1) {
            b[v][u] = b[u][v] = 0;
            st.push_back(u);
        }
        else {
            res.push_back(v);
            st.pop_back();
        }
    }
    return res;
}

// Проверка и поиск эйлерова цикла
void euler(TeeStream& out) {
    out << "\n--- СПИСКИ СМЕЖНОСТИ ---\n";
    for (int v = 0; v < n; v++) {
        out << setw(4) << nm(v) << " :";
        for (int u : adj[v]) out << " " << nm(u);
        out << "\n";
    }

    out << "\n--- СТЕПЕНИ ВЕРШИН ---\n";
    int odd = 0;
    vector<int> oddV;
    for (int v = 0; v < n; v++) {
        int d = (int)adj[v].size();
        out << setw(4) << nm(v) << " : " << d << (d % 2 ? " (нечётная)" : " (чётная)") << "\n";
        if (d % 2) { odd++; oddV.push_back(v); }
    }

    bool conn = connected();
    out << "\nГраф связный: " << (conn ? "да" : "нет") << "\n";
    out << "Количество вершин с нечётной степенью: " << odd << "\n";

    if (conn && odd == 0 && n > 1) {
        out << "Критерий выполняется: граф содержит эйлеров цикл.\n";
        vector<int> c = hierholzer(0);
        out << "\nЭйлеров цикл (" << c.size() - 1 << " рёбер):\n" << joinPath(c, " -> ") << "\n";
    }
    else {
        out << "Критерий не выполняется: эйлеров цикл отсутствует.\n";
        if (conn && odd == 2) {
            out << "В графе существует эйлеров путь между вершинами " << nm(oddV[0]) << " и " << nm(oddV[1]) << ":\n";
            vector<int> c = hierholzer(oddV[0]);
            reverse(c.begin(), c.end());
            out << joinPath(c, " -> ") << "\n";
        }
    }
}

// Поиск гамильтонова цикла (перебор с возвратом)
vector<int> hPath;
vector<bool> usedV;

bool hamilton(int pos) {
    if (pos == n) return a[hPath[n - 1]][hPath[0]] == 1;
    int last = hPath[pos - 1];
    for (int v : adj[last]) {
        if (usedV[v]) continue;
        usedV[v] = true;
        hPath[pos] = v;
        if (hamilton(pos + 1)) return true;
        usedV[v] = false;
    }
    return false;
}

void hamiltonCycle(TeeStream& out) {
    out << "\n--- СПИСКИ СМЕЖНОСТИ ---\n";
    for (int v = 0; v < n; v++) {
        out << setw(4) << nm(v) << " :";
        for (int u : adj[v]) out << " " << nm(u);
        out << "\n";
    }

    int mind = n;
    out << "\n--- СТЕПЕНИ ВЕРШИН ---\n";
    for (int v = 0; v < n; v++) {
        out << "deg" << nm(v) << "=" << adj[v].size() << " ";
        mind = min(mind, (int)adj[v].size());
    }
    out << "\n";

    out << "Граф связный: " << (connected() ? "да" : "нет") << "\n";
    out << "Минимальная степень: " << mind << ", n/2 = " << fixed << setprecision(1) << n / 2.0 << "\n";

    if (n >= 3 && 2 * mind >= n) {
        out << "Условие Дирака выполняется: граф гамильтонов.\n";
    }
    else {
        out << "Условие Дирака не выполняется (оно достаточное, но не необходимое, запущен поиск).\n";
    }

    hPath.assign(n, 0);
    usedV.assign(n, false);
    hPath[0] = 0;
    usedV[0] = true;

    bool ok = n >= 3 && hamilton(1);
    if (ok) {
        vector<int> c = hPath;
        c.push_back(hPath[0]);
        out << "\nГамильтонов цикл успешно найден:\n" << joinPath(c, " -> ") << "\n";
    }
    else {
        out << "\nГамильтонов цикл в данном графе не существует.\n";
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
        for (int j = i + 1; j <= 40; j++) {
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
    system("color F0");
    createTestFiles();
    string filename;
    cout << "Введите название файла для чтения: ";
    cin >> filename;

    if (!readGraphFromFile(filename)) {
        cout << "Ошибка: не удалось открыть файл " << filename << "!\n";
        return 1;
    }

    int task;
    cout << "\nВыберите операцию для проверки:\n";
    cout << "1 - Проверить на эйлеров цикл\n";
    cout << "2 - Проверить на гамильтонов цикл\n";
    cout << "Ваш выбор: ";
    cin >> task;

    string taskName = (task == 1) ? "_эйлеров_цикл.txt" : "_гамильтонов_цикл.txt";
    string outFilename = filename + taskName;

    ofstream outFile(outFilename);
    if (!outFile) {
        cout << "Ошибка: не удалось создать файл для записи результатов!\n";
        return 1;
    }

    // Создаем поток, который дублирует вывод в консоль и в файл
    TeeStream log(cout, outFile);

    log << "Результаты анализа графа из файла: " << filename << "\n";

    if (task == 1) {
        euler(log);
    }
    else if (task == 2) {
        hamiltonCycle(log);
    }
    else {
        log << "Неверный выбор операции.\n";
    }

    log << "\nРезультаты успешно сохранены в файл: " << outFilename << "\n";

    outFile.close();
    return 0;
} //большой тест test10.txt 76 вершин