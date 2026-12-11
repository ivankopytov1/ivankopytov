#include <iostream>
#include <cmath>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;
    cout << "Введите нечетное число n: ";
    cin >> n;

    if (n % 2 == 0 || n <= 0) {
        cout << "Ошибка: n должно быть положительным нечетным числом." << endl;
        return 1;
    }

    // Выделяем память под двумерный динамический массив n x n
    char** grid = new char*[n];
    for (int i = 0; i < n; ++i) {
        grid[i] = new char[n];
    }

    int center = n / 2;

    // Заполняем массив с помощью манхэттенского расстояния
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int dist = abs(i - center) + abs(j - center);

            if (dist == center) {
                grid[i][j] = '1'; // Граница ромба
            } else if (dist < center) {
                grid[i][j] = '0'; // Внутренняя часть ромба
            } else {
                grid[i][j] = ' '; // Внешняя область
            }
        }
    }

    // Вывод массива в консоль
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << grid[i][j] << " ";
        }
        cout << "\n";
    }

    // Освобождаем выделенную динамическую память
    for (int i = 0; i < n; ++i) {
        delete[] grid[i];
    }
    delete[] grid;

    return 0;
}
