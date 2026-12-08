#include <iostream>
#include <algorithm> 
#include <windows.h>

using namespace std;

// Увеличение 
int* increaseArray(int* arr, int oldSize, int newSize) {
    int* newArr = new int[newSize];                        // новая память
    copy(arr, arr + oldSize, newArr);                      // копируем старые данные
    for (int i = oldSize; i < newSize; ++i)                // новые элементы = 0
        newArr[i] = 0;
    delete[] arr;                                          // освобождаем старую память
    return newArr;
}

// Уменьшение 
int* decreaseArray(int* arr, int newSize) {
    int* newArr = new int[newSize];
    copy(arr, arr + newSize, newArr);                      
    delete[] arr;
    return newArr;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    
    int size = 5;
    int* arr = new int[size]{1, 2, 3, 4, 5};

    // Увеличение 5 -> 8
    arr = increaseArray(arr, size, 8);
    size = 8;

    cout << "После увеличения (" << size << "): ";
    for (int i = 0; i < size; ++i) cout << arr[i] << " ";
    cout << "\n";

    // Уменьшение 8 -> 3
    arr = decreaseArray(arr, 3);
    size = 3;

    cout << "После уменьшения (" << size << "): ";
    for (int i = 0; i < size; ++i) cout << arr[i] << " ";
    cout << "\n";

    delete[] arr; 
    return 0;
}