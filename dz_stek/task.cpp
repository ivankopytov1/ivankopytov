#include <iostream>
#include <stack>
#include <string>
#include <windows.h>

using namespace std;

bool isCorrect(const string& s) {
    stack<char> st;

    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c); // Открывающая — в стек
        } else {
            // Если стек пуст или скобки не совпадают — ошибка
            if (st.empty()) return false;
            
            char top = st.top(); 
            st.pop();

            if ((c == ')' && top != '(') || 
                (c == ']' && top != '[') || 
                (c == '}' && top != '{')) return false;
        }
    }
    return st.empty(); // В конце стек должен быть пуст
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string s = "{[{}]}{([])}";
    cout << (isCorrect(s) ? "Верно" : "Неверно");
    return 0;
}