#include <iostream>
#include <cmath>
using namespace std;

unsigned long long Power_recursion(unsigned long long x, unsigned long long y, unsigned long long m)
{
	if (y == 1)
	{
		return x % m;
	}

	if (y % 2 == 0)
	{
		return Power_recursion(x * x, y >> 1, m) % m;
	}
	else
	{
		return (x * Power_recursion(x * x, y >> 1, m)) % m;
	}
}

unsigned long long Power(unsigned long long x, unsigned long long y, unsigned long long m)
{
	unsigned long long result = 1;
	while (y)
	{
		x %= m;
		if (y & 1)
			result *= x;
		x *= x;
		y >>= 1;
	}
	return (result) % m;
}