#include <iostream>
#include <cstring>
#include <windows.h>
#include <algorithm>

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    char s[256];
    cout << "Введите строку: ";
    cin.getline(s, 256); 

    sort(s, s + strlen(s));

    cout << "Результат: " << s << endl;
    return 0;
}