#include "GaussReverse.h"

#include "memoryAllocation.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define EPSILON 1e-9

// Функция для обмена строк в двух матрицах: основной и обратной
int Reverse_matrix(double *matrix, double *inverse, int n)
{
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			inverse[i * n + j] = (i == j) ? 1.0 : 0.0;
		}
	}

	for (int i = 0; i < n; i++)
	{
		int maxRow = i;
		for (int k = i + 1; k < n; k++)
		{
			if (fabs(matrix[k * n + i]) > fabs(matrix[maxRow * n + i]))
			{
				maxRow = k;
			}
		}

		if (fabs(matrix[maxRow * n + i]) < EPSILON)
		{
			return 0;
		}

		if (i != maxRow)
		{
			for (int k = 0; k < n; k++)
			{
				double tmp = matrix[i * n + k];
				matrix[i * n + k] = matrix[maxRow * n + k];
				matrix[maxRow * n + k] = tmp;

				tmp = inverse[i * n + k];
				inverse[i * n + k] = inverse[maxRow * n + k];
				inverse[maxRow * n + k] = tmp;
			}
		}

		double pivot = matrix[i * n + i];
		for (int j = 0; j < n; j++)
		{
			matrix[i * n + j] /= pivot;
			inverse[i * n + j] /= pivot;
		}

		for (int k = 0; k < n; k++)
		{
			if (k != i)
			{
				double factor = matrix[k * n + i];
				for (int j = 0; j < n; j++)
				{
					matrix[k * n + j] -= factor * matrix[i * n + j];
					inverse[k * n + j] -= factor * inverse[i * n + j];
				}
			}
		}
	}

	return 1;
}
