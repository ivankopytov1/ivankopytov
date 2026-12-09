#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int n;
	cout << "Введите размер массива: ";
	cin >> n;
	int *a = new int[n];
	cout << "Введите элементы: ";
	for (int i = 0; i < n; i++)
		cin >> a[i];

	// ищем первый четный элемент
	int k = -1;
	for (int i = 0; i < n && k == -1; i++)
	{
		if (a[i] % 2 == 0)
			k = i;
	}

	if (k == -1)
	{
		cout << "Четных элементов нет" << endl;
	}
	else
	{
		if (k == 0 || k == n - 1)
			a[k] = 0;
		else
			a[k] = a[k - 1] + a[k + 1];

		cout << "Массив после замены: ";
		for (int i = 0; i < n; i++)
			cout << a[i] << " ";
		cout << endl;
	}

	delete[] a;
	return 0;
}