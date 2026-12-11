#include <iostream>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;
    cout << "Введите размер матрицы N: ";
    cin >> n;

    // Выделяем память под двумерный динамический массив n x n
    int** matrix = new int*[n];
    for (int i = 0; i < n; ++i) {
        matrix[i] = new int[n];
    }

    // Заполняем матрицу (песочные часы: верхний и нижний треугольники между диагоналями)
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            bool aboveMain = (i < j);
            bool belowMain = (i > j);

            bool aboveSecondary = (i + j < n - 1);
            bool belowSecondary = (i + j > n - 1);

            if ((aboveMain && aboveSecondary) || (belowMain && belowSecondary)) {
                matrix[i][j] = 1;
            } else {
                matrix[i][j] = 0;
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

    // Освобождаем выделенную динамическую память
    for (int i = 0; i < n; ++i) {
        delete[] matrix[i];
    }
    delete[] matrix;

    return 0;
}
