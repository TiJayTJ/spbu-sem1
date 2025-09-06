#include "pow.h"

int legendre_symbol(unsigned long long d, unsigned long long p)
{
	if ((d % p) == 0 || (p % d) == 0)
		return 0;

	if (mod_pow(d, (p - 1) >> 1, p) == 1)
		return 1;
	else
		return -1;
}

int quadratic_law_binary(unsigned long long d, unsigned long long p)
{
	if (!(d % p) || !(p % d))
		return 0;

	int sign = 1;
	if (d < 0)
	{
		d *= -1;
		if ((p & 3) == 3)
			sign *= -1;
	}

	while (d > 1 && p > 1)
	{
		d %= p;
		while ((d & 1) != 0)
		{
			d >>= 1;
			if ((p & 7) == 3 || (p & 7) == 5)
				sign *= -1;
		}

		unsigned long long empty_cell = d;
		d = p;
		p = empty_cell;

		if ((d & 3) == 3 && (p & 3) == 3)
			sign *= -1;
	}

	return sign;
}

int legendre(unsigned long long a, unsigned long long p)
{
	int c = 1;
	while (a > 1)
	{
		if (a & 1)
		{
			if (a > p)
			{
				a = a % p;
			}
			else
			{
				a += p;
				p = a - p;
				a -= p;
				c *= ((p - 1) >> 1 & 1 * ((a - 1) >> 1 & 1)) ? (-1) : 1;
			}
		}
		else
		{
			a >>= 1;
			c *= ((p * p - 1) >> 3) & 1 ? (-1) : 1;
		}
	}
	return c;
}