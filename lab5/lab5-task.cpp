#include <iostream>
#include <cstdlib> 

using namespace std;

const int rows = 5;
const int cols = 5;

// Функция обработки матрицы 
void processMatrix(int mat[][cols]) {
    // Массивы флагов: true, если строка/столбец уже участвовали в обмене
    bool rowProcessed[rows] = {false};
    bool colProcessed[cols] = {false};
    bool foundAny = false;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            
            if (mat[i][0] == mat[0][j] && !rowProcessed[i] && !colProcessed[j]) 
            {
                cout << "Match: Row " << i << " and Column " << j // Вывод: "Совпадение: Строка [i] и Столбец [j] (значение [val])"
                     << " (value " << mat[i][0] << ")" << endl;

                // Определяем границу
                int limit;
                if (rows < cols) {
                    limit = rows;
                } else {
                    limit = cols;
                }

                // Обмен строки i и столбца j
                for (int k = 0; k < limit; k++) {
                    int temp = mat[i][k];
                    mat[i][k] = mat[k][j];
                    mat[k][j] = temp;
                }

                // Ставим флаги, что эти строка и столбец уже обработаны
                rowProcessed[i] = true;
                colProcessed[j] = true;
                foundAny = true;
            }
        }
    }

    if (!foundAny) {
        cout << "No matches found." << endl; // Вывод: "Совпадений первых элементов не найдено."
    }
}

int main() {
    int matrix[rows][cols];

    // Заполнение случайными числами
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 10;
        }
    }

    // Вывод исходного массива
    cout << "Source matrix:" << endl; // Вывод: "Исходный массив:"
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;

    // Вызов функции с передачей массива как параметра
    processMatrix(matrix);

    // Вывод массива после преобразований
    cout << "Matrix after transformations:" << endl; // Вывод: "Массив после преобразований:"
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout<< matrix[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}