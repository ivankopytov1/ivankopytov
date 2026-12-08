#include <iostream>
#include <cmath>

using namespace std;

int main() {

    double a = 0.1;
    double b = 1.0;
    int k_steps = 10;
    int n_fixed = 10;
    double e = 0.0001;

    // Шаг
    double h = (b - a) / k_steps;

    // Цикл по x от a до b с шагом h

    for (double x = a; x <= b + 1e-9; x += h) 
    {
        
        // а)

        double SN = 0.0;
        for (int k = 0; k <= n_fixed; ++k) {

            //(2k)!

            double fact = 1.0;
            for (int i = 2; i <= 2 * k; ++i) 
            {
                fact *= i;
            }
            
            double term = pow(-1, k) * pow(x, 2 * k) / fact;
        SN += term;
        }
        
        // б)
        
        double SE = 0.0;
        double term = 1.0;
        int k = 0;
        while (abs(term) >= e) 
        {
            double fact = 1.0;
            for (int i = 2; i <= 2 * k; ++i) 
            {
                fact *= i;
            }
            
            term = pow(-1, k) * pow(x, 2 * k) / fact;
            SE += term;
            k++;
        }
        
        // Точное значение
        double Y = cos(x);
        
        // Вывод строки таблицы
        cout << fixed;
        cout << "|X = " << x << " |SN = " << SN << " |SE = " << SE <<  " |Y = " << Y << " |" << endl;
        //X - значение параметра; 
        //SN - значение суммы для заданного n; 
        //SE - значение суммы для заданной точности; 
        //Y - точное значение функции.
    }

    return 0;
}

//Вывод:
// |X = 0.100000 |SN = 0.995004 |SE = 0.995004 |Y = 0.995004 |
// |X = 0.190000 |SN = 0.982004 |SE = 0.982004 |Y = 0.982004 |
// |X = 0.280000 |SN = 0.961055 |SE = 0.961055 |Y = 0.961055 |
// |X = 0.370000 |SN = 0.932327 |SE = 0.932327 |Y = 0.932327 |
// |X = 0.460000 |SN = 0.896052 |SE = 0.896052 |Y = 0.896052 |
// |X = 0.550000 |SN = 0.852525 |SE = 0.852524 |Y = 0.852525 |
// |X = 0.640000 |SN = 0.802096 |SE = 0.802095 |Y = 0.802096 |
// |X = 0.730000 |SN = 0.745174 |SE = 0.745174 |Y = 0.745174 |
// |X = 0.820000 |SN = 0.682221 |SE = 0.682221 |Y = 0.682221 |
// |X = 0.910000 |SN = 0.613746 |SE = 0.613746 |Y = 0.613746 |
// |X = 1.000000 |SN = 0.540302 |SE = 0.540303 |Y = 0.540302 |