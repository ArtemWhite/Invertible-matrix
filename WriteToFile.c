#include "WriteToFile.h"

#include <stdio.h>
#include <stdlib.h>

void write_to_file(FILE *file, double *arrInverseMatrix, int sizeOFmatrix)
{
	for (int i = 0; i < sizeOFmatrix; ++i)
	{
		for (int j = 0; j < sizeOFmatrix; ++j)
		{
			fprintf(file, "%g ", arrInverseMatrix[i * sizeOFmatrix + j]);
		}
		fprintf(file, "\n");
	}
}
