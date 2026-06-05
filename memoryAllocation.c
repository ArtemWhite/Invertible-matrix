#include "memoryAllocation.h"

#include <stdio.h>
#include <stdlib.h>

double *MemoryArr(int sizeOFmatrix)
{
	if (sizeOFmatrix <= 0)
	{
		fprintf(stderr, "Error: Invalid matrix size %d\n", sizeOFmatrix);
		return NULL;
	}

	double *arr = (double *)malloc(sizeOFmatrix * sizeof(double));

	if (arr == NULL)
	{
		fprintf(stderr, "Error: Memory allocation failed for array of size %d\n", sizeOFmatrix);
		return NULL;
	}

	return arr;
}
