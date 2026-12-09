#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int a = 2, b = 5, c = 8;
	int *p = &a;
	int &r = a;          // r - это a
	int copy = *p;       // copy = 2
	*p = b;              // a = 5
	p = &c;
	r = *p;              // a = 8
	*p = b + copy;       // c = 5 + 2 = 7
	p = &b;
	*p = r - copy;       // b = 8 - 2 = 6
	r++;                 // a = 9
	cout << a << " " << b << " " << c << " " << copy << endl;

	if (p == &b)
		cout << "p указывает на b, r - это a" << endl;

	// ответ: 9 6 7 2
	return 0;
}