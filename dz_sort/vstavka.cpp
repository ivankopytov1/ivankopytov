#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int arr[] = {4, 5, 3, 10, 92, 8, 7};
	const int n = sizeof(arr) / sizeof(arr[0]);

	cout << "Массив до сортировки: ";
	for (int i = 0; i < n; i++)
		cout << arr[i] << " ";
	cout << endl;

	// метод вставки
	for (int i = 1; i < n; i++)
	{
		for (int j = i; j > 0; j--)
		{
			if (arr[j] < arr[j - 1])
			{
				int temp = arr[j];
				arr[j] = arr[j - 1];
				arr[j - 1] = temp;
			}
		}
	}

	cout << "Массив после сортировки: ";
	for (int i = 0; i < n; i++)
		cout << arr[i] << " ";
	cout << endl;

	return 0;
}