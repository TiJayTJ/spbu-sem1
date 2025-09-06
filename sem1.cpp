#include <iostream>
#include "euclid.h"
#include "pow.h"
#include "linear_diophantine.h"
#include "chinese_reminder.h"
#include "quadratic_solution.h"
#include "Degree.h"

using namespace std;

void test_euclid()
{
	int a = 24, b = 56;
	cout << "Cicle:\t\t" << euclid(a, b) << endl;
	cout << "Recursion:\t" << euclid_recursion(a, b) << endl;
	cout << "Binary:\t\t" << euclid_binary(a, b) << endl;
}

void test_pow()
{
	long long x = 5, y = 2, m = 19;
	cout << "Pow library:\t" << long long(pow(x, y)) % m << endl;
	cout << "Pow:\t\t" << mod_pow(x, y, m) << endl;
	cout << "Recursion:\t" << mod_pow(x, y, m) << endl;
}

void test_extended_euclid()
{
	int a = -89, b = 13, x, y, d;
	d = euclid_extended(a, b, &x, &y);
	cout << "x = " << x << ", y = " << y << endl;
	cout << "d = " << d << endl;
}

void test_linear_diophantine()
{
	const int n = 3;
	int a[n] = { -6, 10, -15 }, b = 1, x[n];

	if (linear_diophantine(a, x, n, b))
	{
		for (int i = 0; i < n; i++)
			cout << x[i] << ' ';
		cout << endl;
	}
	else
		cout << "Not solutions" << endl;
}

void test_chinese_reminder()
{
	const int k = 3;
	//const int a[k] = { 2, 15, 5 }, m[k] = { 5, 17, 12 };
	//const int a[k] = { 7, -5, 8 }, m[k] = { 11, 13, 14 };
	//const int a[k] = { 11, 17, 12 }, m[k] = { 8, 9, 7 };
	const int a[k] = { 2, 7, 27 }, m[k] = { 4, 31, 37 };
	//cout << "M: " << chinese_reminder(a, m, k) << endl;
	cout << "M: " << chinese_reminder_iterative(a, m, k) << endl;
}

void test_legendre_time(unsigned long long d, unsigned long long p, int legendre(unsigned long long, unsigned long long))
{
	double time_1 = clock();
	for (int i = 0; i < 10000000; i++)
	{
		legendre(d, p);
	}
	double time_2 = clock();
	cout << "legendre_symbol time: " << (time_2 - time_1) / CLOCKS_PER_SEC << endl;
}

void test_legendre()
{
	long long a, p;
	long long list[5][2] = { {103, 1789},//{47, 107},
							 {27, 109},
							 {12, 433},
							 {246, 983},
							 {42, 653} };
	long long answers[5] = { 0, 71, 331, 492, 85 };

	for (int i = 0; i < 5; i++)
	{
		if (quadratic_solution(list[i][0], list[i][1]) == answers[i])
			cout << "Test " << i + 1 << " True\n";
		else
			cout << "Test " << i + 1 << " False\n";
	}

	while (true)
	{
		cout << "\na = "; cin >> a;
		if (a == 0)
			break;
		cout << "p = "; cin >> p;
		long long solution = quadratic_solution(a, p);
		if (solution == -1)
			cout << "\nNo solution";
		else
			cout << endl << "x^2 = " << quadratic_solution(a, p);
		cout << "\n------------------------------------------------------------------\n" << endl;
	}
}

void test_Power()
{
	unsigned long long x = 5, y = 2, m = 19;

	cout << unsigned long long(pow(x, y)) % m << endl;
	cout << Power_recursion(x, y, m) << endl;
	cout << Power(x, y, m) << endl;
}

int main()
{
	test_euclid();

	return 0;
}