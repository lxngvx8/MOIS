#include <iostream>
#include <vector>
#include <iomanip>
#include <locale.h>
#include <limits>
#include <string>
#include <chrono>

using namespace std;

// Проверка, является ли матрица магическим квадратом
bool isMagicSquare(const vector<vector<int>>& sq, int n, long long& magicSum) {
    magicSum = 1LL * n * (n * n + 1) / 2;

    // Проверка строк и столбцов
    for (int i = 0; i < n; ++i) {
        long long rowSum = 0;
        long long colSum = 0;
        for (int j = 0; j < n; ++j) {
            rowSum += sq[i][j];
            colSum += sq[j][i];
        }
        if (rowSum != magicSum || colSum != magicSum) {
            return false;
        }
    }

    // Проверка главных диагоналей
    long long diag1 = 0;
    long long diag2 = 0;
    for (int i = 0; i < n; ++i) {
        diag1 += sq[i][i];
        diag2 += sq[i][n - 1 - i];
    }

    return (diag1 == magicSum && diag2 == magicSum);
}

// Сиамский метод для нечётного n
vector<vector<int>> generateOdd(int n) {
    vector<vector<int>> sq(n, vector<int>(n, 0));
    int r = 0;
    int c = n / 2;

    for (int num = 1; num <= n * n; ++num) {
        sq[r][c] = num;
        int nextR = (r - 1 + n) % n;
        int nextC = (c + 1) % n;

        if (sq[nextR][nextC] != 0) {
            r = (r + 1) % n;
        }
        else {
            r = nextR;
            c = nextC;
        }
    }
    return sq;
}

// Метод для n, кратного 4 (дважды чётный порядок)
vector<vector<int>> generateDoublyEven(int n) {
    vector<vector<int>> sq(n, vector<int>(n, 0));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            sq[i][j] = i * n + j + 1;
        }
    }

    // Инвертируем элементы на подблоках 4x4, не лежащих на «крестах»
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            bool cond1 = (i % 4 == j % 4);
            bool cond2 = ((i % 4) + (j % 4) == 3);
            if (cond1 || cond2) {
                sq[i][j] = n * n + 1 - sq[i][j];
            }
        }
    }
    return sq;
}

// Метод Стрэчи для одинарно чётного n (n = 4k + 2, n >= 6)
vector<vector<int>> generateSinglyEven(int n) {
    int half = n / 2;
    vector<vector<int>> sub = generateOdd(half);
    vector<vector<int>> sq(n, vector<int>(n, 0));
    int add = half * half;

    // Заполняем 4 четверти: A, C, D, B
    for (int i = 0; i < half; ++i) {
        for (int j = 0; j < half; ++j) {
            int v = sub[i][j];
            sq[i][j] = v;                     // A
            sq[i + half][j + half] = v + add; // B
            sq[i][j + half] = v + 2 * add;    // C
            sq[i + half][j] = v + 3 * add;    // D
        }
    }

    int k = (n - 2) / 4;

    // Обмен левых столбцов между A и D
    for (int i = 0; i < half; ++i) {
        for (int j = 0; j < k; ++j) {
            int col = j;
            if (i == half / 2) {
                col = j + 1;
            }
            swap(sq[i][col], sq[i + half][col]);
        }
    }

    // Обмен правых столбцов между C и B
    for (int i = 0; i < half; ++i) {
        for (int j = 0; j < k - 1; ++j) {
            int col = n - 1 - j;
            swap(sq[i][col], sq[i + half][col]);
        }
    }

    return sq;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int n = 0;
    while (true) {
        cout << "Введите размер квадрата n (целое число >= 1, кроме 2): ";
        if (!(cin >> n)) {
            cout << "Ошибка ввода: ожидалось целое число.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (n < 1) {
            cout << "Ошибка: n должно быть положительным числом.\n";
            continue;
        }
        if (n == 2) {
            cout << "Магического квадрата порядка 2 не существует. Введите другое n.\n";
            continue;
        }
        break;
    }

    auto t0 = chrono::steady_clock::now();

    vector<vector<int>> sq;
    if (n % 2 == 1) {
        sq = generateOdd(n);
    }
    else if (n % 4 == 0) {
        sq = generateDoublyEven(n);
    }
    else {
        sq = generateSinglyEven(n);
    }

    long long magicSum = 0;
    bool ok = isMagicSquare(sq, n, magicSum);

    auto t1 = chrono::steady_clock::now();
    double elapsed_ms = chrono::duration<double, milli>(t1 - t0).count();
    double elapsed_us = chrono::duration<double, micro>(t1 - t0).count();

    cout << "\nМагический квадрат " << n << "x" << n << ":\n";
    int width = to_string(n * n).length() + 1;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << setw(width) << sq[i][j];
        }
        cout << "\n";
    }

    cout << "\nМагическая константа: " << magicSum << "\n";
    cout << "Проверка сумм: " << (ok ? "успешно (все суммы совпадают)" : "ошибка") << "\n";
    cout << fixed << setprecision(3);
    cout << "Время выполнения алгоритма: " << elapsed_ms << " мс (" << elapsed_us << " мкс)\n";

    return 0;
}