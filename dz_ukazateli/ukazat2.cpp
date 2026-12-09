#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int a = 12;
	int *ptr = &a;
	int copy = *ptr;   // copy - отдельная переменная, в ней 12

	(*ptr)++;          // меняется a, a = 13
	cout << a << " " << copy << endl;

	// ответ: 13 12
	// *ptr - это сама переменная a, а copy - копия ее значения,
	// поэтому copy не изменилась
	return 0;
}