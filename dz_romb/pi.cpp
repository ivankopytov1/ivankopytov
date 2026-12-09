#include <iostream>
#include <vector>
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

    // Создаем двумерный массив n x n, заполненный пробелами
    vector<vector<char>> grid(n, vector<char>(n, ' '));
    int center = n / 2;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            // Считаем расстояние от текущей клетки до центра
            int dist = abs(i - center) + abs(j - center);

            if (dist == center) {
                grid[i][j] = '1'; // Граница ромба
            } else if (dist < center) {
                grid[i][j] = '0'; // Внутренняя часть ромба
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

    return 0;
}
