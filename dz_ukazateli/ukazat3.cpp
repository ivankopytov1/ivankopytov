#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int a = 4, b = 9;
	int *p = &a;
	int *q = p;      // q тоже на a
	int &r = *p;     // r - это a
	p = &b;          // p теперь на b
	*q += *p;        // a = 4 + 9 = 13
	*p = r - 3;      // b = 13 - 3 = 10
	q = p;           // q теперь на b
	*q += r;         // b = 10 + 13 = 23
	cout << a << " " << b << " " << r << endl;

	if (p == &b && q == &b)
		cout << "p и q указывают на b, r - это a" << endl;

	// ответ: 13 23 13
	return 0;
}