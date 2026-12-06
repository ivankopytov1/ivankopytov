#include <iostream>
#include <stdlib>   
#include <time>
#include <windows.h>

// Формирование двумерного динамического массива n x m 
int** make_matr(int n, int m)
{
    int **matr = new int*[n];
    for (int i = 0; i < n; i++)
    {
        matr[i] = new int[m];
        for (int j = 0; j < m; j++)
            matr[i][j] = rand() % 100;
    }
    return matr;
}

// Печать массива 
void print_matr(int **matr, int n, int m)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            cout << matr[i][j] << "\t";
        cout << endl;
    }
}

// Удаление столбца с номером k (новый массив n x (m-1)) 
int** delete_col(int **matr, int n, int m, int k)
{
    int **res = new int*[n];
    for (int i = 0; i < n; i++)
    {
        res[i] = new int[m - 1];
        int nj = 0;
        for (int j = 0; j < m; j++)
        {
            if (j == k) {
                continue;
            }
            else {
            res[i][nj] = matr[i][j];
            nj++;
            }
        }
    }
    return res;
}

// Освобождение памяти 
void free_matr(int **matr, int n)
{
    for (int i = 0; i < n; i++)
        delete[] matr[i];
    delete[] matr;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    
    srand(time(0));

    int n, m, k;
    cout << "n = "; cin >> n;
    cout << "m = "; cin >> m;

    int **A = make_matr(n, m);

    cout << "\nИсходный массив:\n";
    print_matr(A, n, m);

    cout << "\nУдалить столбец k = "; cin >> k;

    if (k < 0 || k >= m)
    {
        cout << "Неверный номер столбца!\n";
        free_matr(A, n);
        return;
    }

    int **B = delete_col(A, n, m, k);

    cout << "\nПосле удаления столбца " << k << ":\n";
    print_matr(B, n, m - 1);

    free_matr(A, n);
    free_matr(B, n);
    return 0;
}