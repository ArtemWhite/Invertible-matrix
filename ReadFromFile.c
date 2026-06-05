#include "ReadFromFile.h"

#include <stdio.h>
#include <stdlib.h>

int read_from_file(FILE *file, double *arrMatrix, int sizeOFmatrix)
{
	// Считываем элементы матрицы по строкам и столбцам
	for (int i = 0; i < sizeOFmatrix; ++i)
	{
		for (int j = 0; j < sizeOFmatrix; ++j)
		{
			if (fscanf(file, "%lf", &arrMatrix[i * sizeOFmatrix + j]) != 1)	   // Читаем по одному элементу
			{
				return 0;	 // Ошибка: некорректный ввод
			}
		}
	}
	return 1;	 // Успешное считывание
}
