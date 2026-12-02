#include <stdio.h>
#include "matrixfunc.h"

#define MAX_SIZE 100

void clear_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int read_int(int *val) {
    while (1) {
        int res = scanf("%d", val);
        if (res == EOF) {
            return 0;
        }
        if (res == 1) {
            clear_input();
            return 1;
        }
        printf("Ошибка ввода. Введите целое число: ");
        clear_input();
    }
}

int main(void) {
    int matrix[MAX_SIZE][MAX_SIZE];
    int *matptr = &matrix[0][0];
    size_t rows = 0, cols = 0;
    int is_sized = 0, is_filled = 0;

    while (1) {
        printf("\n=== Меню ===\n");
        printf("a Задать размер матрицы (строки, столбцы)\n");
        printf("b Заполнить матрицу\n");
        printf("c Представление матрицы (значения, адреса элементов)\n");
        printf("d Поиск индексов максимального элемента матрицы\n");
        printf("e Вычисление суммы элементов, значения которых ниже заданного k\n");
        printf("f Вычисление суммы элементов главной диагонали матрицы\n");
        printf("g Выход\n");
        printf("Выберите пункт: ");

        int choice = getchar();
        if (choice == EOF) {
            printf("\nЗавершение работы.\n");
            break;
        }
        if (choice == '\n') {
            continue;
        }
        clear_input();

        switch (choice) {
            case 'a': {
                int r = 0, c = 0;
                printf("Введите количество строк (1-%d): ", MAX_SIZE);
                if (!read_int(&r)) return 0;
                printf("Введите количество столбцов (1-%d): ", MAX_SIZE);
                if (!read_int(&c)) return 0;

                if (r <= 0 || r > MAX_SIZE || c <= 0 || c > MAX_SIZE) {
                    printf("Неверный размер.\n");
                    break;
                }
                rows = (size_t)r;
                cols = (size_t)c;
                is_sized = 1;
                is_filled = 0;
                printf("Размер установлен: %zu x %zu.\n", rows, cols);
                break;
            }

            case 'b': {
                if (!is_sized) {
                    printf("Сначала задайте размер (пункт a).\n");
                    break;
                }
                for (size_t i = 0; i < rows; ++i) {
                    for (size_t j = 0; j < cols; ++j) {
                        printf("Элемент [%zu][%zu]: ", i, j);
                        if (!read_int(matptr + i * cols + j)) return 0;
                    }
                }
                is_filled = 1;
                printf("Матрица заполнена.\n");
                break;
            }

            case 'c': {
                if (!is_filled) {
                    printf("Матрица не заполнена (пункты a и b).\n");
                    break;
                }
                printf("\nЗначения:\n");
                for (size_t i = 0; i < rows; ++i) {
                    for (size_t j = 0; j < cols; ++j) {
                        printf("%5d ", *(matptr + i * cols + j));
                    }
                    printf("\n");
                }
                printf("\nАдреса:\n");
                for (size_t i = 0; i < rows; ++i) {
                    for (size_t j = 0; j < cols; ++j) {
                        printf("%p ", (void *)(matptr + i * cols + j));
                    }
                    printf("\n");
                }
                break;
            }

            case 'd': {
                if (!is_filled) {
                    printf("Матрица не заполнена.\n");
                    break;
                }
                size_t max_r = 0, max_c = 0;
                if (find_max_indices(matptr, rows, cols, &max_r, &max_c) == 0) {
                    printf("Максимум %d на позиции: строка %zu, столбец %zu.\n",
                           *(matptr + max_r * cols + max_c), max_r, max_c);
                }
                break;
            }

            case 'e': {
                if (!is_filled) {
                    printf("Матрица не заполнена.\n");
                    break;
                }
                int k = 0;
                printf("Введите k: ");
                if (!read_int(&k)) return 0;
                printf("Сумма элементов меньше %d: %lld\n", k, sum_below_k(matptr, rows, cols, k));
                break;
            }

            case 'f': {
                if (!is_filled) {
                    printf("Матрица не заполнена.\n");
                    break;
                }
                printf("Сумма главной диагонали: %lld\n", sum_main_diagonal(matptr, rows, cols));
                break;
            }

            case 'g':
                return 0;

            default:
                printf("Неизвестный пункт.\n");
                break;
        }
    }

    return 0;
}

