#include <iostream>
#include <string>
#include <clocale>

using namespace std;

// Структура для хранения данных о квартире
struct Flat {
    int price;          // Цена
    int floor;          // Этаж
    double area;        // Площадь
    string address;     // Улица и номер дома
};

int main() {
    setlocale(LC_ALL, "Russian");

    const int COUNT = 3;
    Flat flats[COUNT];

    // Ввод информации о квартирах
    for (int i = 0; i < COUNT; ++i) {
        cout << "Квартира №" << i + 1 << ;
        cout << "Укажите цену: ";
        cin >> flats[i].price;
        
        cout << "Укажите этаж: ";
        cin >> flats[i].floor;
        
        cout << "Укажите площадь: ";
        cin >> flats[i].area;
        
        cout << "Укажите улицу и дом: ";
        cin.ignore(); 
        getline(cin, flats[i].address);
        cout << '\n';
    }

    int targetPrice;
    cout << "Введите искомую стоимость: ";
    cin >> targetPrice;

    // Поиск квартир с заданной ценой
    bool found = false;
    cout << "\nРезультаты поиска:\n";
    for (int i = 0; i < COUNT; ++i) {
        if (flats[i].price == targetPrice) {
            cout << "Адрес: " << flats[i].address 
                 << " | Этаж: " << flats[i].floor 
                 << " | Площадь: " << flats[i].area << " кв.м"
                 << " | Цена: " << flats[i].price << '\n';
            found = true;
        }
    }

    if (!found) {
        cout << "Подходящих вариантов по указанной цене не найдено.\n";
    }

    return 0;
}
