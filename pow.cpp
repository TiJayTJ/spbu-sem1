long long mod_pow(long long x, long long y, long long m)
{
	long long result = 1;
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

unsigned long long mod_pow_recursive(unsigned long long x, unsigned long long y, unsigned long long m)
{
	if (y == 1)
	{
		return x % m;
	}

	if (y % 2 == 0)
	{
		return mod_pow_recursive((x * x) % m, y >> 1, m) % m;
	}
	else
	{
		return (x * mod_pow_recursive((x * x) % m, y >> 1, m)) % m;
	}
}