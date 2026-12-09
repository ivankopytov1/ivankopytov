#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int a = 5, b = 8;
	int &r = a;
	int &s = a;      // r и s - это одна переменная a
	int copy = a;    // copy = 5
	r = b;           // a = 8
	s += 2;          // a = 10
	b = copy;        // b = 5
	cout << a << " " << b << " "
	     << r << " " << s << " " << copy << endl;

	// ответ: 10 5 10 10 5
	// copy не меняется, она не связана с a
	return 0;
}