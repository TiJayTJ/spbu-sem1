#include "legendre.h"
#include "pow.h"
#include "cmath"

bool primality_test(long long n) {
	for (long long i = 2; i <= sqrt(n); i++)
		if (n % i == 0)
			return false;
	return true;
}

long long non_res(long long p)
{
	int i = 2;
	while (legendre(i, p) >= 0)
	{
		++i;
	}
	return i;
}
long long quadratic_solution(long long a, long long p)
{
	if (legendre((unsigned long long)a, (unsigned long long)p) < 0)
		return -1;
	if (!primality_test(p))
		return -1;

	long long c = non_res(p);
	long long b = 1, h = p - 1;
	int r, k = 0;

	while ((h & 1) == 0)
	{
		k++;
		h >>= 1;
	}

	if (k == 0)
		return mod_pow(a, ((h + 1) >> 1), p) % p;
	r = k - 1;
	while (r > 0)
	{
		for (int r_sh = 0; r_sh < r; r_sh++)
		{
			if ((mod_pow(a, (1 << r_sh) * h, p) * mod_pow(b, (1 << (r_sh + 1)), p)) % p == 1)
			{
				r = r_sh;
				break;
			}
		}
		b *= mod_pow(c, (1 << (k - 1 - r)) * h, p);
		r--;
	}

	return (mod_pow(a, ((h + 1) >> 1), p) * b) % p;
}

