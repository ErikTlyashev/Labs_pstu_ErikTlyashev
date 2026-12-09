#include <iostream>
#include <clocale>
using namespace std;

int fib(int n) {
	if (n <= 0) return 0;
	if (n == 1) return 1;
	return fib(n - 1) + fib(n - 2);
}

int fibSum(int n) {

	if (n <= 0) return 0;
	return fib(n - 1) + fibSum(n - 1);
}



int main()
{

	setlocale(LC_ALL, "Russian");

	int count = 10;
	cout << "Сумма первых " << count << " " << "чисел Фиббаначи" << " " << fibSum(count) << "\n";

	return 0;



}