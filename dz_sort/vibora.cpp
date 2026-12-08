#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	const int n = 7;
	int A[n] = {5, 4, 8, 7, 1, 9, 7};

	// метод выбора
	for (int i = 0; i < n - 1; ++i)
	{
		int m = i;
		for (int j = i + 1; j < n; ++j)
		{
			if (A[m] > A[j])
			{
				m = j;
			}
		}
		int t = A[i];
		A[i] = A[m];
		A[m] = t;
	}

	cout << "Отсортированный массив: ";
	for (int k = 0; k < n; k++)
		cout << A[k] << " ";
	cout << endl;

	return 0;
}