#include <iostream>
#include <cstdlib> 
#include <ctime>   

using namespace std;

int main() 
{
    // Настройка локали для корректного вывода кириллицы (опционально)
    const int N = 100; // Максимально возможный размер
    int a[N];          // Сам массив
    int n;             // Реальная длина массива

    // Инициализация генератора случайных чисел
    srand(time(0));

    // Ввод реальной длины массива
    do 
    {
        cout << "Enter the actual length of the array (no more than " << N << "): "; // "Введите реальную длину массива (не более " << N << "): "
        cin >> n;
    } while (n <= 0 || n > N);

    for (int i = 0; i < n; i++) 
    {
        a[i] = rand() % 100; 
    }

    // Полученный массив 
    cout << "Original array: " << endl; // "Исходный массив: "
    for (int i = 0; i < n; i++) 
    {
        cout << a[i] << " ";
    }
    cout << endl;

    // Удаляем последний элемент равный 0
    // Ищем с конца
    int indexToDelete = -1;
    bool f = false; // Флажок

    for (int i = n - 1; i >= 0; i--) 
    {
        // Проверяем, что элемент равен 0 И мы его еще не находили (!f)
        if (a[i] == 0 && !f) 
        {
            indexToDelete = i;
            f = true; // Поднимаем флажок, чтобы больше не перезаписывать индекс
        }
    }

    if (indexToDelete != -1) 
    {
        cout << "Removing the last zero (index " << indexToDelete << ")..." << endl; // "Удаление последнего нуля (индекс " << indexToDelete << ")..."
        // Сдвигаем элементы влево, начиная с найденного индекса
        for (int i = indexToDelete; i < n - 1; i++) 
        {
            a[i] = a[i + 1];
        }
        n--; // Уменьшаем реальную длину
    } 
    else 
    {
        cout << "No elements equal to 0 were found." << endl; // "Элементов, равных 0, не найдено."
    }
    
    // Добавляем после элемента с заданным индексом элемент 100 
    int k;
    cout << "Enter the index of the element AFTER which you need to insert 100 (from 0 to " << n - 1 << "): "; //"Введите индекс элемента, ПОСЛЕ которого нужно вставить 100 (от 0 до " << n - 1 << "): "
    cin >> k;

    // Проверка корректности индекса и возможности вставки (есть ли место в массиве)
    if (k >= 0 && k < n && n < N) 
    {
        // Сдвигаем элементы вправо, чтобы освободить место для вставки
        // Идем с конца текущей длины до индекса k+1
        for (int i = n; i > k + 1; i--) 
        {
            a[i] = a[i - 1];
        }
        a[k + 1] = 100; // Вставляем значение
        n++;            // Увеличиваем реальную длину
        cout << "The element has been added." << endl; // "Элемент добавлен."
    } 
    else 
    {
        cout << "Error: invalid index or array overflow." << endl; // "Ошибка: неверный индекс или массив переполнен."
    }

    // Распечатаем полученный массив 
    cout << "The final array: " << endl; // "Итоговый массив: "
    for (int i = 0; i < n; i++) 
    {
        cout << a[i] << " ";
    }
    cout << endl;

    return 0;
}
