#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Введите размер матрицы N: ";
    cin >> N;

    // Выделение памяти 
    int** a = new int*[N];
    for (int i = 0; i < N; ++i)
        a[i] = new int[N];

    // Автогенерация элементов 
    srand(time(0));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            a[i][j] = rand() % 100;  

    // Вывод исходной матрицы
    cout << "\nИсходная матрица:\n";
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j)
            cout << a[i][j] << "\t";
        cout << "\n";
    }

    // Обнуление диагоналей
    for (int i = 0; i < N; ++i) {
        a[i][i]         = 0;   // главная диагональ (i == j)
        a[i][N - 1 - i] = 0;   // побочная диагональ (i + j == N - 1)
    }

    // Вывод
    cout << "\nРезультат:\n";
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j)
            cout << a[i][j] << "\t";
        cout << "\n";
    }

    // Освобождение памяти
    for (int i = 0; i < N; ++i)
        delete[] a[i];     // сначала строки
    delete[] a;            // потом массив указателей

    return 0;
}