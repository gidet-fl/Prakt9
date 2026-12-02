#ifndef MATRIXFUNC_H
#define MATRIXFUNC_H

#include <stddef.h>

// Функция №3: Поиск индексов максимального элемента матрицы.
int find_max_indices(const int *matptr, size_t rows, size_t cols, size_t *max_row, size_t *max_col);

// Функция №16: Вычисление суммы элементов, значения которых строго меньше k.
long long sum_below_k(const int *matptr, size_t rows, size_t cols, int k);

// Функция №25: Вычисление суммы элементов главной диагонали матрицы.
long long sum_main_diagonal(const int *matptr, size_t rows, size_t cols);

#endif
