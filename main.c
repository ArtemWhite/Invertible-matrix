#include "GaussReverse.h"
#include "ReadFromFile.h"
#include "WriteToFile.h"
#include "memoryAllocation.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
		return 1;
	}

	FILE *input_file = fopen(argv[1], "r");
	if (input_file == NULL)
	{
		fprintf(stderr, "Error: Cannot open input file.\n");
		return 1;
	}

	FILE *output_file = fopen(argv[2], "w");
	if (output_file == NULL)
	{
		fprintf(stderr, "Error: Cannot open output file.\n");
		fclose(input_file);
		fclose(output_file);
		return 1;
	}

	int R, C;
	if (fscanf(input_file, "%d %d", &R, &C) != 2)
	{
		fprintf(stderr, "Error: Invalid input format.\n");
		fclose(input_file);
		fclose(output_file);
		return 1;
	}

	// Промежуточная отладка
	// fprintf(stderr, "Matrix dimensions: R = %d, C = %d\n", R, C);

	if (R != C)
	{
		fprintf(output_file, "no_solution\n");
		fclose(input_file);
		fclose(output_file);
		return 0;
	}

	int sizeOFmatrix = R;	 // Размер матрицы
	double *arrMatrix = MemoryArr(sizeOFmatrix * sizeOFmatrix);
	double *arrInverseMatrix = MemoryArr(sizeOFmatrix * sizeOFmatrix);

	if (!arrMatrix || !arrInverseMatrix)
	{
		fprintf(stderr, "Error: Memory allocation failed.\n");
		fclose(input_file);
		fclose(output_file);
		free(arrMatrix);
		free(arrInverseMatrix);
		return 1;
	}

	if (!read_from_file(input_file, arrMatrix, sizeOFmatrix))
	{
		fprintf(stderr, "Error: Invalid input format.\n");
		fclose(input_file);
		fclose(output_file);
		free(arrMatrix);
		free(arrInverseMatrix);
		return 1;
	}

	fclose(input_file);

	// Обратная матрица
	int result = Reverse_matrix(arrMatrix, arrInverseMatrix, sizeOFmatrix);

	if (result == 1)
	{
		fprintf(output_file, "%d %d\n", R, C);
		write_to_file(output_file, arrInverseMatrix, sizeOFmatrix);
	}
	else
	{
		fprintf(output_file, "no_solution\n");
	}

	fclose(output_file);
	free(arrInverseMatrix);
	free(arrMatrix);

	return 0;
}
