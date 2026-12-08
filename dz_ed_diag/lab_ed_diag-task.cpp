#include <iostream>
#include <vector>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    int n;
    cout << "Введите размер матрицы N: ";
    cin >> n;

    vector<vector<int>> matrix(n, vector<int>(n, 0));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {

            bool aboveMain = (i < j);
            bool belowMain = (i > j);

            bool aboveSecondary = (i + j < n - 1);
            bool belowSecondary = (i + j > n - 1);

            if ((aboveMain && aboveSecondary) || (belowMain && belowSecondary)) {
                matrix[i][j] = 1;
            }
        }
    }

    // Вывод матрицы
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << matrix[i][j] << " ";
        }
        cout << "\n";
    }

    return 0;
}