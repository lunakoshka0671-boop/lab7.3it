#include <iostream>
#include <iomanip>

using namespace std;

// --- Функції введення та виведення ---

void InputMatrix(int** a, int k, int n) {
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < n; j++) {
            cout << "a[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
        cout << endl;
    }
}

void PrintMatrix(int** a, int k, int n) {
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < n; j++) {
            cout << setw(5) << a[i][j];
        }
        cout << endl;
    }
}

// --- 1. Добуток у рядках без від'ємних елементів (int-функція) ---

int ProductOfRowsWithoutNegatives(int** a, int k, int n, bool& foundAny) {
    int totalProduct = 1;
    foundAny = false;

    for (int i = 0; i < k; i++) {
        bool hasNegative = false;
        int currentRowProduct = 1;

        for (int j = 0; j < n; j++) {
            if (a[i][j] < 0) {
                hasNegative = true;
                break;
            }
            currentRowProduct *= a[i][j];
        }

        if (!hasNegative) {
            totalProduct *= currentRowProduct;
            foundAny = true;
        }
    }
    return foundAny ? totalProduct : 0;
}

// --- 2. Максимум сум паралельних діагоналей (void-функція) ---

void FindMaxDiagonalSum(int** a, int k, int n, int& maxSum) {
    bool isFirst = true;

    // Діагоналі вище головної
    for (int d = 1; d < n; d++) {
        int currentSum = 0;
        for (int i = 0; i < k && (i + d) < n; i++) {
            currentSum += a[i][i + d];
        }
        if (isFirst || currentSum > maxSum) {
            maxSum = currentSum;
            isFirst = false;
        }
    }

    // Діагоналі нижче головної
    for (int d = 1; d < k; d++) {
        int currentSum = 0;
        for (int j = 0; j < n && (j + d) < k; j++) {
            currentSum += a[j + d][j];
        }
        if (isFirst || currentSum > maxSum) {
            maxSum = currentSum;
            isFirst = false;
        }
    }
}

int main() {
    int k, n;
    setlocale(LC_ALL, "ukr");
    cout << "Введіть кількість рядків(k): "; cin >> k;
    cout << "Введіть кількість стовпців (n): "; cin >> n;
    
    // Динамічне виділення пам'яті
    int** a = new int* [k];
    for (int i = 0; i < k; i++) {
        a[i] = new int[n];
    }

    InputMatrix(a, k, n);

    cout << "Matrix:" << endl;
    PrintMatrix(a, k, n);

    // Виклик першої функції
    bool foundAny = false;
    int product = ProductOfRowsWithoutNegatives(a, k, n, foundAny);

    // Виклик другої функції
    int maxDiagSum = 0;
    FindMaxDiagonalSum(a, k, n, maxDiagSum);

    // Виведення результатів
    cout << "\n--- Результати ---" << endl;
    if (foundAny) {
        cout << "1. Добуток в рядках без відємних: " << product << endl;
    }
    else {
        cout << "1. Рядків без відємних елементів немає" << endl;
    }

    cout << "2. Максимум серед сум елементів діагоналей, паралельних до головної діагоналі  : " << maxDiagSum << endl;

    // Звільнення пам'яті
    for (int i = 0; i < k; i++) {
        delete[] a[i];
    }
    delete[] a;

    return 0;
}