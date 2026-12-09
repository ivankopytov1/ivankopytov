#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int a = 10;
	int b = 20;
	int &r = a;

	r = b;   // r - это a, значит a = 20
	r++;     // a = 21
	cout << a << " " << b << endl;

	// ответ: 21 20
	// через r всегда меняется a, ссылку нельзя перенаправить на b,
	// r = b просто записывает значение b в a
	return 0;
}