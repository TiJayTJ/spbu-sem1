#include "euclid.h"

int linear_diophantine(const int* a, int* x, const int n, int b)
{
	int* gcds = new int[n - 1];
	int* k = new int[n - 1];
	gcds[0] = euclid_recursion(a[0], a[1]);

	for (int i = 0; i < n - 1; i++)
		gcds[i + 1] = euclid_recursion(gcds[i], a[i + 2]);

	int coefficient = b / gcds[n - 2];

	if (b % gcds[n - 2])
	{
		return 0;
	}

	for (int i = n - 3; i > -1; i--)
	{
		euclid_extended(gcds[i], a[i + 2], &k[i], &x[i + 2]);
		x[i + 2] *= coefficient;
		coefficient *= k[i];
	}

	euclid_extended(a[0], a[1], &x[0], &x[1]);
	x[0] *= coefficient;
	x[1] *= coefficient;

	return 1;
}