#include "matrixfunc.h"

int find_max_indices(const int *matptr, size_t rows, size_t cols, size_t *max_row, size_t *max_col) {
    if (matptr == NULL || max_row == NULL || max_col == NULL || rows == 0 || cols == 0) {
        return -1;
    }

    int max_val = *matptr;
    *max_row = 0;
    *max_col = 0;

    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            int current = *(matptr + i * cols + j);
            if (current > max_val) {
                max_val = current;
                *max_row = i;
                *max_col = j;
            }
        }
    }

    return 0;
}

long long sum_below_k(const int *matptr, size_t rows, size_t cols, int k) {
    if (matptr == NULL || rows == 0 || cols == 0) {
        return 0;
    }

    long long sum = 0;
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            int current = *(matptr + i * cols + j);
            if (current < k) {
                sum += current;
            }
        }
    }

    return sum;
}

long long sum_main_diagonal(const int *matptr, size_t rows, size_t cols) {
    if (matptr == NULL || rows == 0 || cols == 0) {
        return 0;
    }

    long long sum = 0;
    size_t limit = (rows < cols) ? rows : cols;

    for (size_t i = 0; i < limit; ++i) {
        sum += *(matptr + i * cols + i);
    }

    return sum;
}
