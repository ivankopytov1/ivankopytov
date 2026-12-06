#define _CRT_SECURE_NO_WARNINGS // Для компиляторов Visual Studio (разрешает fopen)
#include <iostream>
#include <cstdio>
#include <cstring>
#include <clocale>

using namespace std;

const int MAXLINE = 255;

// 1. Функция формирования исходного файла F1 (не менее 10 строк)
void createFile(const char* filename) {
    FILE* f = fopen(filename, "w");
    if (f == NULL) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }

    // Записываем 10 строк текста (используем латиницу или согласуем кодировку с консолью)
    fputs("Apple is a tasty fruit.\n", f);
    fputs("Programming in C++ is interesting.\n", f);
    fputs("Algorithms and data structures.\n", f);
    fputs("Files store information on disk.\n", f);
    fputs("Another line starting with A.\n", f);
    fputs("Hello world from laboratory work.\n", f);
    fputs("Strings are arrays of characters.\n", f);
    fputs("Always check pointers for NULL.\n", f);
    fputs("End of the first file is near.\n", f);
    fputs("Final tenth line of text.\n", f);

    fclose(f);
}

// 2. Функция печати содержимого файла на экран
void printFile(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }

    char buf[MAXLINE];
    while (fgets(buf, MAXLINE, f) != NULL) {
        cout << buf;
    }
    cout << endl;

    fclose(f);
}

// 3. Функция копирования строк из F1 в F2, кроме начинающихся на букву 'A'
void copyLinesWithoutA(const char* sourceFile, const char* destFile) {
    FILE* in = fopen(sourceFile, "r");
    FILE* out = fopen(destFile, "w");

    if (in == NULL || out == NULL) {
        cout << "Ошибка при открытии файлов для копирования!" << endl;
        if (in) fclose(in);
        if (out) fclose(out);
        return;
    }

    char buf[MAXLINE];
    while (fgets(buf, MAXLINE, in) != NULL) {
        // Проверяем первый символ строки (заглавная или строчная 'A'/'a')
        if (buf[0] != 'A' && buf[0] != 'a') {
            fputs(buf, out);
        }
    }

    fclose(in);
    fclose(out);
}

// 4. Функция подсчета количества символов в первом слове файла F2
int countCharsInFirstWord(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        cout << "Ошибка открытия файла для подсчета!" << endl;
        return 0;
    }

    char buf[MAXLINE];
    int count = 0;

    // Считываем первую строку файла F2
    if (fgets(buf, MAXLINE, f) != NULL) {
        int i = 0;
        // Пропускаем возможные пробелы/табуляции в самом начале строки
        while (buf[i] == ' ' || buf[i] == '\t') {
            i++;
        }
        // Считаем символы до первого пробела, переноса строки или конца строки
        while (buf[i] != '\0' && buf[i] != ' ' && buf[i] != '\n' && buf[i] != '\r' && buf[i] != '\t') {
            count++;
            i++;
        }
    }

    fclose(f);
    return count;
}

int main() {
    setlocale(LC_ALL, "Russian");

    const char* file1 = "F1.txt";
    const char* file2 = "F2.txt";

    // Формируем файл F1
    createFile(file1);
    cout << "Содержимое файла F1:\n";
    printFile(file1);

    // Копируем строки без буквы 'A' в F2
    copyLinesWithoutA(file1, file2);
    cout << "Содержимое файла F2 (без строк на букву 'A'):\n";
    printFile(file2);

    // Подсчитываем символы в первом слове файла F2
    int charCount = countCharsInFirstWord(file2);
    cout << "Количество символов в первом слове файла F2: " << charCount << endl;

    return 0;
}
