#include <iostream>

using namespace std;

const int MAX_N = 100;

long long gcd(long long a, long long b);
long long lcm(long long a, long long b);
bool isValidPermutation(const int perm[], int n);
int findCycles(const int perm[], int n, int cycles[][MAX_N], int cycleLen[]);
void printCycles(const int cycles[][MAX_N], const int cycleLen[], int cycleCount);
long long getOrder(const int cycleLen[], int cycleCount);
int printTranspositions(const int cycles[][MAX_N], const int cycleLen[], int cycleCount);
int countInversions(const int perm[], int n);

int main() {
    setlocale(LC_ALL, "");

    int n;
    int perm[MAX_N + 1];

    while (true) {
        cout << "Введите размер подстановки n (0 для выхода): ";
        if (!(cin >> n) || n == 0) {
            break;
        }
        if (n < 1 || n > MAX_N) {
            cout << "Ошибка: некорректный размер подстановки." << endl;
            continue;
        }

        cout << "Введите элементы нижней строки: ";
        for (int i = 1; i <= n; i++) {
            cin >> perm[i];
        }

        if (!isValidPermutation(perm, n)) {
            cout << "Ошибка: последовательность не является корректной подстановкой." << endl;
            cout << "---------------------------" << endl;
            continue;
        }

        int cycles[MAX_N][MAX_N];
        int cycleLen[MAX_N];
        int cycleCount = findCycles(perm, n, cycles, cycleLen);

        printCycles(cycles, cycleLen, cycleCount);

        long long order = getOrder(cycleLen, cycleCount);
        cout << "Степень подстановки: " << order << endl;

        int transCount = printTranspositions(cycles, cycleLen, cycleCount);
        cout << "Число транспозиций: " << transCount
             << " (подстановка " << (transCount % 2 == 0 ? "четная" : "нечетная") << ")" << endl;

        int invCount = countInversions(perm, n);
        cout << "Число инверсий: " << invCount
             << " (подстановка " << (invCount % 2 == 0 ? "четная" : "нечетная") << ")" << endl;
        cout << "---------------------------" << endl;
    }

    return 0;
}

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

long long lcm(long long a, long long b) {
    return (a / gcd(a, b)) * b;
}

bool isValidPermutation(const int perm[], int n) {
    bool used[MAX_N + 1];
    for (int i = 1; i <= n; i++) {
        used[i] = false;
    }
    for (int i = 1; i <= n; i++) {
        if (perm[i] < 1 || perm[i] > n || used[perm[i]]) {
            return false;
        }
        used[perm[i]] = true;
    }
    return true;
}

int findCycles(const int perm[], int n, int cycles[][MAX_N], int cycleLen[]) {
    bool visited[MAX_N + 1];
    for (int i = 1; i <= n; i++) {
        visited[i] = false;
    }

    int cycleCount = 0;
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            int cur = i;
            int len = 0;
            while (!visited[cur]) {
                visited[cur] = true;
                cycles[cycleCount][len] = cur;
                len++;
                cur = perm[cur];
            }
            cycleLen[cycleCount] = len;
            cycleCount++;
        }
    }
    return cycleCount;
}

void printCycles(const int cycles[][MAX_N], const int cycleLen[], int cycleCount) {
    cout << "Независимые циклы: ";
    bool printed = false;
    for (int c = 0; c < cycleCount; c++) {
        if (cycleLen[c] > 1) {
            cout << "(";
            for (int j = 0; j < cycleLen[c]; j++) {
                cout << cycles[c][j] << (j + 1 < cycleLen[c] ? " " : "");
            }
            cout << ")";
            printed = true;
        }
    }
    if (!printed) {
        cout << "(1)";
    }
    cout << endl;
}

long long getOrder(const int cycleLen[], int cycleCount) {
    long long order = 1;
    for (int c = 0; c < cycleCount; c++) {
        order = lcm(order, cycleLen[c]);
    }
    return order;
}

int printTranspositions(const int cycles[][MAX_N], const int cycleLen[], int cycleCount) {
    int total = 0;
    cout << "Произведение транспозиций: ";
    for (int c = 0; c < cycleCount; c++) {
        if (cycleLen[c] > 1) {
            for (int j = cycleLen[c] - 1; j >= 1; j--) {
                cout << "(" << cycles[c][0] << " " << cycles[c][j] << ")";
                total++;
            }
        }
    }
    if (total == 0) {
        cout << "нет";
    }
    cout << endl;
    return total;
}

int countInversions(const int perm[], int n) {
    int inv = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            if (perm[i] > perm[j]) {
                inv++;
            }
        }
    }
    return inv;
}
