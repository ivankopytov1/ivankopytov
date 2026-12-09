#include <iostream>
#include <cstdlib>
#include <locale.h>
using namespace std;

const int N = 8;
int q[N];     
int kol = 0;

bool mozhno(int r, int c)
{
	for (int i = 0; i < r; i++)
	{
		if (q[i] == c || abs(q[i] - c) == r - i)
			return false;
	}
	return true;
}

void postavit(int r)
{
	if (r == N)
	{
		kol++;
		cout << kol << ") ";
		for (int i = 0; i < N; i++)
			cout << q[i] + 1 << " ";
		cout << endl;
		return;
	}

	for (int c = 0; c < N; c++)
	{
		if (mozhno(r, c))
		{
			q[r] = c;
			postavit(r + 1);
		}
	}
}

int main()
{
	setlocale(LC_ALL, "Russian");

	cout << "Расстановки 8 ферзей (столбец ферзя в каждой строке):" << endl;
	postavit(0);
	cout << "Всего расстановок: " << kol << endl;

	return 0;
}