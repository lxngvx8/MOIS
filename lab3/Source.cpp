#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

typedef long long ll;
const ll INF_VALUE = 1000000000000000LL;    // Условная бесконечность

int vertexCount;                            // Количество вершин
bool isDirectedGraph;                       // Направленность графа
int startVertexIdx;                         // Стартовая вершина (0-based)
int columnWidth = 6;                        // Динамическая ширина столбцов
vector<vector<ll>> weightMatrix;            // Матрица весов рёбер

// Класс для одновременного вывода в консоль и файл
class DualWriter {
    ostream& stream1;
    ostream& stream2;
public:
    DualWriter(ostream& s1, ostream& s2) : stream1(s1), stream2(s2) {}

    template <typename T>
    DualWriter& operator<<(const T& data) {
        stream1 << data;
        stream2 << data;
        return *this;
    }

    DualWriter& operator<<(ostream& (*manipulator)(ostream&)) {
        manipulator(stream1);
        manipulator(stream2);
        return *this;
    }
};

// Автоматический расчет ширины столбцов под размер чисел
void updateColumnWidth() {
    ll totalSum = 0;
    for (int i = 0; i < vertexCount; i++) {
        for (int j = 0; j < vertexCount; j++) {
            if (weightMatrix[i][j] < INF_VALUE / 2) {
                totalSum += (weightMatrix[i][j] < 0 ? -weightMatrix[i][j] : weightMatrix[i][j]);
            }
        }
    }
    if (!isDirectedGraph) totalSum /= 2;
    columnWidth = max(4, (int)to_string(totalSum).size() + 2);
}

string formatVal(ll val) {
    return val >= INF_VALUE / 2 ? "inf" : to_string(val);
}

// Загрузка графа из внешнего текстового файла
bool loadGraphFromFile(istream& fin, bool showPrompts) {
    int m, d, s;
    if (showPrompts) cout << "[Ввод] Укажите число вершин n: ";
    fin >> vertexCount;
    if (showPrompts) cout << "[Ввод] Укажите число ребер m: ";
    fin >> m;
    if (showPrompts) cout << "[Ввод] Ориентированный ли граф? (1 - да, 0 - нет): ";
    fin >> d;
    if (showPrompts) cout << "[Ввод] Начальная вершина (1.." << vertexCount << "): ";
    fin >> s;

    isDirectedGraph = (d == 1);
    startVertexIdx = s - 1;

    weightMatrix.assign(vertexCount, vector<ll>(vertexCount, INF_VALUE));
    for (int i = 0; i < vertexCount; i++) weightMatrix[i][i] = 0;

    if (showPrompts) cout << "[Ввод] Задайте ребра в формате: 'откуда куда вес'\n";
    for (int i = 0; i < m; i++) {
        int u, v; ll w;
        fin >> u >> v >> w;
        u--; v--;
        weightMatrix[u][v] = min(weightMatrix[u][v], w);
        if (!isDirectedGraph) {
            weightMatrix[v][u] = min(weightMatrix[v][u], w);
        }
    }
    return true;
}

// Предоставленный дефолтный пример (Вариант из лабы)
void loadDefaultExample() {
    vertexCount = 7; isDirectedGraph = false; startVertexIdx = 0;
    int sampleEdges[10][3] = { {1,2,5},{1,4,6},{1,5,8},{2,3,6},{2,4,3},
                               {3,4,6},{4,5,4},{4,6,2},{6,7,3},{7,5,5} };
    weightMatrix.assign(vertexCount, vector<ll>(vertexCount, INF_VALUE));
    for (int i = 0; i < vertexCount; i++) weightMatrix[i][i] = 0;
    for (auto& edge : sampleEdges) {
        weightMatrix[edge[0] - 1][edge[1] - 1] = edge[2];
        weightMatrix[edge[1] - 1][edge[0] - 1] = edge[2];
    }
}

// Красивый вывод матриц с уникальной рамкой
void renderMatrix(const vector<vector<ll>>& mat, const string& headerTitle, DualWriter& out) {
    out << "  " << headerTitle << "\n";
    out << setw(6) << "";
    for (int j = 0; j < vertexCount; j++) out << setw(columnWidth) << ("x" + to_string(j + 1));
    out << "\n";
    for (int i = 0; i < vertexCount; i++) {
        out << setw(6) << ("x" + to_string(i + 1));
        for (int j = 0; j < vertexCount; j++) {
            out << setw(columnWidth) << formatVal(mat[i][j]);
        }
        out << "\n";
    }
}

// Восстановление цепочки кратчайшего пути
string getRoutePath(const vector<int>& predecessors, int targetVertex) {
    vector<int> pathChain;
    for (int v = targetVertex; v != startVertexIdx; v = predecessors[v]) {
        pathChain.push_back(v);
    }
    pathChain.push_back(startVertexIdx);
    reverse(pathChain.begin(), pathChain.end());

    string resultStr = "";
    for (size_t i = 0; i < pathChain.size(); i++) {
        resultStr += (i ? " -> x" : "x") + to_string(pathChain[i] + 1);
    }
    return resultStr;
}

// ---------------- Алгоритм Дейкстры (модифицированная реализация) ----------------
vector<ll> runDijkstraAlgorithm(DualWriter& out) {
    vector<ll> shortestDist(vertexCount, INF_VALUE);
    vector<int> predecessors(vertexCount, -1);
    vector<bool> visitedNodes(vertexCount, false);

    shortestDist[startVertexIdx] = 0;
    predecessors[startVertexIdx] = startVertexIdx;
    visitedNodes[startVertexIdx] = true;
    int activeVertex = startVertexIdx;

    out << " >> РАБОТА АЛГОРИТМА ДЕЙКСТРЫ (Старт из вершины x" << startVertexIdx + 1 << ")\n";
    out << setw(6) << "iter";
    for (int j = 0; j < vertexCount; j++) out << setw(columnWidth) << ("x" + to_string(j + 1));
    out << "   выбрана\n";

    for (int step = 1; step < vertexCount; step++) {
        for (int v = 0; v < vertexCount; v++) {
            if (!visitedNodes[v] && weightMatrix[activeVertex][v] < INF_VALUE &&
                shortestDist[activeVertex] + weightMatrix[activeVertex][v] < shortestDist[v]) {
                shortestDist[v] = shortestDist[activeVertex] + weightMatrix[activeVertex][v];
                predecessors[v] = activeVertex;
            }
        }

        int nextNode = -1;
        for (int v = 0; v < vertexCount; v++) {
            if (!visitedNodes[v] && shortestDist[v] < INF_VALUE && (nextNode == -1 || shortestDist[v] < shortestDist[nextNode])) {
                nextNode = v;
            }
        }
        if (nextNode == -1) break;

        out << setw(6) << step;
        for (int v = 0; v < vertexCount; v++) {
            string statusStr = "";
            if (v == startVertexIdx) statusStr = (step == 1 ? "0*" : "");
            else if (visitedNodes[v]) statusStr = "";
            else if (v == nextNode) statusStr = formatVal(shortestDist[v]) + "*";
            else statusStr = formatVal(shortestDist[v]);
            out << setw(columnWidth) << statusStr;
        }
        out << "   x" << nextNode + 1 << "=" << shortestDist[nextNode] << "\n";

        visitedNodes[nextNode] = true;
        activeVertex = nextNode;
    }

    out << setw(6) << "pred";
    for (int v = 0; v < vertexCount; v++) {
        out << setw(columnWidth) << (predecessors[v] < 0 ? "-" : "x" + to_string(predecessors[v] + 1));
    }
    out << "\n\nИтоговые пути из вершины x" << startVertexIdx + 1 << ":\n";
    for (int v = 0; v < vertexCount; v++) {
        if (v == startVertexIdx) continue;
        out << "  • x" << startVertexIdx + 1 << " -> x" << v + 1 << ": ";
        if (shortestDist[v] >= INF_VALUE) out << "путь отсутствует\n";
        else out << shortestDist[v] << "   (" << getRoutePath(predecessors, v) << ")\n";
    }
    return shortestDist;
}

vector<ll> runFloydWarshallAlgorithm(DualWriter& out) {
    vector<vector<ll>> distMatrix = weightMatrix;
    out << " >> РАБОТА АЛГОРИТМА ФЛОЙДА–УОРШОЛЛА\n";

    bool detailedLogs = (vertexCount <= 10);
    if (detailedLogs) renderMatrix(distMatrix, "Исходная матрица D0", out);

    for (int k = 0; k < vertexCount; k++) {
        for (int i = 0; i < vertexCount; i++) {
            for (int j = 0; j < vertexCount; j++) {
                if (distMatrix[i][k] < INF_VALUE && distMatrix[k][j] < INF_VALUE &&
                    distMatrix[i][k] + distMatrix[k][j] < distMatrix[i][j]) {
                    distMatrix[i][j] = distMatrix[i][k] + distMatrix[k][j];
                }
            }
        }
        if (detailedLogs) {
            renderMatrix(distMatrix, "Матрица D" + to_string(k + 1) + " (через x" + to_string(k + 1) + ")", out);
        }
    }

    if (!detailedLogs) {
        renderMatrix(distMatrix, "Финальная матрица расстояний D" + to_string(vertexCount), out);
    }

    for (int i = 0; i < vertexCount; i++) {
        if (distMatrix[i][i] < 0) {
            out << "\n[ВНИМАНИЕ] Обнаружен цикл отрицательного веса!\n";
        }
    }
    return distMatrix[startVertexIdx];
}

int main() {
    // Установка локализации для корректного отображения кириллицы
    setlocale(LC_ALL, "Russian");
    system("color F0");

    int modeChoice;
    cout << "1 - Ввести граф вручную\n";
    cout << "2 - Загрузить стандартный пример (Вариант)\n";
    cout << "3 - Прочитать граф из текстового файла\n";
    cout << "Ваш выбор: ";
    cin >> modeChoice;

    if (modeChoice == 1) {
        loadGraphFromFile(cin, true);
    }
    else if (modeChoice == 3) {
        string sourceFilename;
        cout << "Введите имя файла с графом: ";
        cin >> sourceFilename;
        ifstream fin(sourceFilename);
        if (!fin) {
            cout << "[Ошибка] Не удалось открыть указанный файл!\n";
            return 1;
        }
        loadGraphFromFile(fin, false);
    }
    else {
        loadDefaultExample();
    }

    string outputResultFilename = "graf_results_out.txt";
    ofstream fout(outputResultFilename);
    if (!fout) {
        cout << "[Ошибка] Не удалось создать файл для отчета!\n";
        return 1;
    }

    DualWriter terminalAndFile(cout, fout);

    updateColumnWidth();
    renderMatrix(weightMatrix, "Матрица весов исходного графа", terminalAndFile);

    vector<ll> dijkstraResults = runDijkstraAlgorithm(terminalAndFile);
    vector<ll> floydResults = runFloydWarshallAlgorithm(terminalAndFile);

    terminalAndFile << " >> СРАВНЕНИЕ РЕЗУЛЬТАТОВ ОБЕИХ АЛГОРИТМОВ\n";
    terminalAndFile << setw(12) << "Метод";
    for (int j = 0; j < vertexCount; j++) terminalAndFile << setw(columnWidth) << ("x" + to_string(j + 1));
    terminalAndFile << "\n" << setw(12) << "Дейкстра";
    for (int j = 0; j < vertexCount; j++) terminalAndFile << setw(columnWidth) << formatVal(dijkstraResults[j]);
    terminalAndFile << "\n" << setw(12) << "Флойд";
    for (int j = 0; j < vertexCount; j++) terminalAndFile << setw(columnWidth) << formatVal(floydResults[j]);
    terminalAndFile << "\n";

    if (dijkstraResults == floydResults) {
        terminalAndFile << "\n[УСПЕХ] Результаты алгоритмов полностью совпали!\n";
    }
    else {
        terminalAndFile << "\n[ОШИБКА] Результаты алгоритмов отличаются!\n";
    }

    terminalAndFile << "\nОтчет успешно записан в файл: " << outputResultFilename << "\n";

    fout.close();
    return 0;
} //большой тест test7.txt на 100 вершин