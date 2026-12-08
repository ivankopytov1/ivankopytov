#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	const int n = 7;
	int A[n] = {5, 4, 8, 6, 7, 2, 9};

	// метод пузырька
	for (int i = 0; i < n - 1; ++i)
	{
		for (int j = n - 1; j > i; j--)
		{
			if (A[j - 1] > A[j])
			{
				int t = A[j - 1];
				A[j - 1] = A[j];
				A[j] = t;
			}
		}
	}

	for (int k = 0; k < n; k++)
		cout << A[k] << " ";
	cout << endl;

	return 0;
}