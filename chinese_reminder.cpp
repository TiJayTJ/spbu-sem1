#include "euclid.h"

int mul_inv(int a, int m) {
	int x, y;
	if (euclid_extended(a, m, &x, &y) != 1)
	{
		return -1;
	}
	return (x % m + m) % m;
}

bool coprimeness_check(const int table[], int k)
{
	for (int i = 0; i < k - 1; i++)
	{
		for (int j = i + 1; j < k; j++)
		{
			if (euclid(table[i], table[j]) != 1)
			{
				return false;
			}
		}
	}
	return true;
}

int chinese_reminder(const int a[], const int m[], int k)
{
	if (!coprimeness_check(m, k))
	{
		return -1;
	}

	int M = 1;
	int Mi, x = 0;

	for (int i = 0; i < k; i++)
		M *= m[i];

	for (int i = 0; i < k; i++)
	{
		Mi = (M / m[i]);
		x += mul_inv(Mi, m[i]) * Mi * a[i];
	}

	x %= M;

	if (x < 0)
		x += M;

	return x;
}

int chinese_reminder_iterative(const int a[], const int m[], int k)
{
	int c, d, x = a[0], m_general = m[0];

	for (int i = 1; i < k; i++)
	{
		if (euclid_extended(m_general, m[i], &c, &d) != 1)
		{
			return -1;
		}
		x = a[i] * m_general * c + x * m[i] * d;
		m_general *= m[i];
	}

	x %= m_general;
	if (x < 0)
		x += m_general;

	return x;
}