#include <iostream>
#include <vector>
#include <string>

// Функция для отрисовки текущего состояния стержней и колец
void printTowers(int n, const std::vector<int> towers[3]) {
    // Отрисовываем сверху вниз (от уровня n-1 до 0)
    for (int level = n - 1; level >= 0; --level) {
        for (int t = 0; t < 3; ++t) {
            int ringSize = 0;
            // Проверяем, есть ли кольцо на данном уровне этого стержня
            if (level < static_cast<int>(towers[t].size())) {
                ringSize = towers[t][level];
            }

            // Формируем визуальное представление: пробелы + левая часть + стержень + правая часть + пробелы
            int spaces = n - ringSize;
            std::string pad(spaces, ' ');
            std::string ringPart(ringSize, '='); // Символ кольца

            std::cout << pad << ringPart << "|" << ringPart << pad << "   ";
        }
        std::cout << '\n';
    }

    // Отрисовка основания и подписей стержней
    int baseWidth = 2 * n + 1;
    for (int t = 0; t < 3; ++t) {
        std::cout << std::string(baseWidth, '-') << "   ";
    }
    std::cout << '\n';

    char names[3] = {'A', 'B', 'C'};
    for (int t = 0; t < 3; ++t) {
        std::cout << std::string(n, ' ') << names[t] << std::string(n, ' ') << "   ";
    }
    std::cout << "\n\n";
}

// Вспомогательная функция для фактического переноса кольца в массиве и вызова отрисовки
void moveRing(int n, int fromIdx, int toIdx, std::vector<int> towers[3], int& stepCount) {
    char names[3] = {'A', 'B', 'C'};
    int ring = towers[fromIdx].back();
    towers[fromIdx].pop_back();
    towers[toIdx].push_back(ring);

    stepCount++;
    std::cout << "Шаг " << stepCount << ". Перенести кольцо " << ring 
              << " со стержня " << names[fromIdx] << " на стержень " << names[toIdx] << ":\n";
    printTowers(n, towers);
}

// Рекурсивная функция решения Ханойской башни
// from, to, aux теперь передаются как индексы: 0 -> A, 1 -> B, 2 -> C
void hanoi(int n, int totalRings, int from, int to, int aux, std::vector<int> towers[3], int& stepCount) {
    if (n == 1) {
        moveRing(totalRings, from, to, towers, stepCount);
        return;
    }

    hanoi(n - 1, totalRings, from, aux, to, towers, stepCount);
    moveRing(totalRings, from, to, towers, stepCount);
    hanoi(n - 1, totalRings, aux, to, from, towers, stepCount);
}

int main() {
    setlocale(LC_ALL, "Russian");

    int rings = 5;     // Установлено 5 колец (потребуется 31 ход)
    int stepCount = 0;

    std::vector<int> towers[3];

    for (int i = rings; i >= 1; --i) {
        towers[0].push_back(i);
    }

    std::cout << "Начальное состояние для " << rings << " колец:\n";
    printTowers(rings, towers);

    hanoi(rings, rings, 0, 2, 1, towers, stepCount);

    std::cout << "Всего выполнено ходов: " << stepCount << '\n';

    return 0;
}
