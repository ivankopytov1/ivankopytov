#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <windows.h>

using namespace std;

// Структура "Студент" согласно варианту 7
struct Student {
    char fio[100];       
    char address[100];   
    char group[20];      
    int rating;          
};

// Функция для очистки потока ввода (чтобы избежать пропуска ввода из-за \n)
void clearInput() {
    while (cin.peek() == '\n') cin.ignore();
}

// 1. Функция формирования файла
void createFile(const char* filename) {
    FILE* f = fopen(filename, "wb");
    if (!f) {
        perror("Ошибка при создании файла");
        return;
    }

    Student s;
    int count;
    cout << "Сколько студентов вы хотите добавить? ";
    cin >> count;
    cin.ignore(); // очистка буфера после ввода числа

    for (int i = 0; i < count; i++) {
        cout << "\nСтудент #" << i + 1 << ":\n";
        cout << "Введите ФИО: ";
        cin.getline(s.fio, 100);
        
        cout << "Введите адрес: ";
        cin.getline(s.address, 100);
        
        cout << "Введите группу: ";
        cin.getline(s.group, 20);
        
        cout << "Введите рейтинг: ";
        cin >> s.rating;
        cin.ignore(); // очистка буфера после ввода числа

        // Блоковая запись структуры в файл
        fwrite(&s, sizeof(Student), 1, f);
    }
    
    fclose(f);
    cout << "Файл успешно создан.\n";
}

// 2. Функция печати файла
void printFile(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        perror("Ошибка при открытии файла для чтения");
        return;
    }

    Student s;
    cout << "\nСодержимое файла\n";
    // Читаем, пока не достигнем конца файла
    while (fread(&s, sizeof(Student), 1, f)) {
        cout << "ФИО: " << s.fio << "\n";
        cout << "Адрес: " << s.address << "\n";
        cout << "Группа: " << s.group << "\n";
        cout << "Рейтинг: " << s.rating << "\n";
        cout << "\n";
    }
    
    fclose(f);
}

// 3. Функция удаления элементов с рейтингом меньше заданного
void deleteLowRating(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        perror("Ошибка при открытии исходного файла");
        return;
    }

    FILE* temp = fopen("temp.dat", "wb");
    if (!temp) {
        perror("Ошибка при создании временного файла");
        fclose(f);
        return;
    }

    int threshold;
    cout << "Введите минимальный порог рейтинга (удалить элементы меньше этого значения): ";
    cin >> threshold;

    Student s;
    int deletedCount = 0;

    // Читаем из исходного, пишем подходящие во временный
    while (fread(&s, sizeof(Student), 1, f)) {
        if (s.rating >= threshold) {
            fwrite(&s, sizeof(Student), 1, temp);
        } else {
            deletedCount++;
        }
    }

    fclose(f);
    fclose(temp);

    // Удаляем старый файл и переименовываем временный
    remove(filename);
    rename("temp.dat", filename);

    cout << "Удалено записей: " << deletedCount << "\n";
}

// 4. Функция добавления одного элемента в конец файла
void addStudent(const char* filename) {
    // Открываем в режиме "ab" (append binary) - добавление в конец
    FILE* f = fopen(filename, "ab");
    if (!f) {
        perror("Ошибка при открытии файла для добавления");
        return;
    }

    Student s;
    cout << "\nДобавление нового студента\n";
    cin.ignore(); // Очистка буфера перед getline

    cout << "Введите ФИО: ";
    cin.getline(s.fio, 100);

    cout << "Введите адрес: ";
    cin.getline(s.address, 100);

    cout << "Введите группу: ";
    cin.getline(s.group, 20);

    cout << "Введите рейтинг: ";
    cin >> s.rating;

    fwrite(&s, sizeof(Student), 1, f);
    fclose(f);
    cout << "Студент добавлен в конец файла.\n";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    
    setlocale(LC_ALL, "Russian");

    const char* filename = "students.dat";
    int choice;

    do {
        cout << "\nМЕНЮ\n";
        cout << "1. Сформировать файл (ввод с клавиатуры)\n";
        cout << "2. Просмотреть содержимое файла\n";
        cout << "3. Удалить студентов с рейтингом ниже заданного\n";
        cout << "4. Добавить 1 студента в конец файла\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";
        cin >> choice;

        switch (choice) {
            case 1: createFile(filename); break;
            case 2: printFile(filename); break;
            case 3: deleteLowRating(filename); break;
            case 4: addStudent(filename); break;
            case 0: cout << "Выход...\n"; break;
            default: cout << "Неверный выбор.\n";
        }
    } while (choice != 0);

    return 0;
}