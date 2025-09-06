#include "euclid.h"
#include <iostream>
using namespace std;

int euclid(int x, int y)
{
	while (x != 0 && y != 0)
	{
		(x > y) ? x %= y : y %= x;
	}
	return max(x, y);
}

int euclid_recursion(int x, int y)
{
	return y ? euclid_recursion(y, x % y) : x;
}

int euclid_binary(int x, int y)
{
	if (x != 1 && y != 1)
	{
		if (not (x & 1) && not (y & 1))
			return 2 * euclid_binary(x >> 1, y >> 1);
		else if ((x & 1) == 0)
			return euclid_binary(x >> 1, y);
		else if ((y & 1) == 0)
			return euclid_binary(x, y >> 1);
		else if (x > y)
			return euclid_binary(((x - y) >> 1), y);
		else
			return euclid_binary(((y - x) >> 1), x);
	}
	else
		return x;
}

int euclid_extended(int a, int b, int* x, int* y)
{
	int M1 = 1, M2 = 0, M3 = 0, M4 = 1, q, r, free_cell, sign = -1;

	if (a < 0)
	{
		a = -a;
		*x = -1;
	}
	else
		*x = 1;

	if (b < 0)
	{
		b = -b;
		*y = -1;
	}
	else
		*y = 1;

	while (b)
	{
		q = a / b;
		r = a % b;
		a = b;
		b = r;
		sign *= -1;

		free_cell = M1;
		M1 = M1 * q + M2;
		M2 = free_cell;
		free_cell = M3;
		M3 = M3 * q + M4;
		M4 = free_cell;
	}

	if (sign < 0)
	{
		*y *= M2 * -1;
		*x *= M4;
	}
	else
	{
		*y *= M2;
		*x *= M4 * -1;
	}
	return a;
}