#include <iostream>
#include <windows.h>

using namespace std;

// Структура для комплексного числа
struct Complex {
    double re;
    double im;
};

// 1. Функция для деления целых чисел
int divide(int a, int b) {
    if (b == 0) {
        cout << "Ошибка: деление на ноль!" << endl;
        return 0;
    }
    return a / b;
}

// 2. Функция для деления комплексных чисел (перегрузка)
Complex divide(Complex a, Complex b) {
    Complex result;
    double denominator = b.re * b.re + b.im * b.im;
    
    if (denominator == 0) {
        cout << "Ошибка: деление на ноль!" << endl;
        result.re = 0; result.im = 0;
        return result;
    }
    
    result.re = (a.re * b.re + a.im * b.im) / denominator;
    result.im = (a.im * b.re - a.re * b.im) / denominator;
    
    return result;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "Демонстрация перегрузки функций" << endl;

    // Тест 1: Целые числа (данные заданы в коде)
    int int_a = 25;
    int int_b = 4;
    cout << "\n1. Деление целых чисел:" << endl;
    cout << int_a << " / " << int_b << " = " << divide(int_a, int_b) << endl;

    // Тест 2: Комплексные числа (данные заданы в коде)
    // Делимое: 10 + 5i, Делитель: 2 - 1i
    Complex c_a = {10.0, 5.0}; 
    Complex c_b = {2.0, -1.0};
    
    cout << "\n2. Деление комплексных чисел:" << endl;
    cout << "Делимое: " << c_a.re << " + " << c_a.im << "i" << endl;
    cout << "Делитель: " << c_b.re << " + (" << c_b.im << ")i" << endl;
    
    Complex c_res = divide(c_a, c_b);
    
    cout << "Результат: " << c_res.re << " + " << c_res.im << "i" << endl;
    // Ожидаемый результат: 3 + 4i

    return 0;
}