/*
 * Лабораторная работа 16. Динамический массив.
 * Задание 1. Программа, которая работает с динамическим массивом.
 *
 * 1) объявляется указатель на одномерный динамический массив;
 * 2) размер массива вводится с клавиатуры;
 * 3) память выделяется функцией malloc() с проверкой на NULL;
 * 4) массив заполняется функцией full_elements();
 * 5) над элементами выполняется преобразование calc_elements(),
 *    результат записывается в новый массив;
 * 6) оба массива выводятся функцией put_elements();
 * 7) память освобождается функцией free().
 */
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#define MAX_SIZE 1000000

/* Ввод целого числа в диапазоне [lo; hi] с проверкой */
int read_int(const char *prompt, int lo, int hi)
{
    int x, r;
    for (;;) {
        printf("%s", prompt);
        r = scanf("%d", &x);
        if (r == EOF)
            exit(0);
        if (r == 1 && x >= lo && x <= hi)
            return x;
        printf("  Ошибка: нужно целое число от %d до %d.\n", lo, hi);
        while (getchar() != '\n' && !feof(stdin))
            ;
    }
}

/* Заполнение массива значениями собственной функции f(i) = 0.5*i^2 - 3*i + 2 */
double *full_elements(double *ptr_array, int size)
{
    int i;
    for (i = 0; i < size; i++)
        ptr_array[i] = 0.5 * i * i - 3.0 * i + 2.0;
    return ptr_array;
}

/*
 * Обработка элементов: новый массив, в котором каждый элемент
 * равен квадрату соответствующего элемента исходного массива.
 * Возвращает указатель на новый массив (или NULL при нехватке памяти).
 */
double *calc_elements(double *ptr_array, int size)
{
    int i;
    double *res = (double *)malloc(size * sizeof(double));
    if (res == NULL)
        return NULL;
    for (i = 0; i < size; i++)
        res[i] = ptr_array[i] * ptr_array[i];
    return res;
}

/* Печать элементов массива; возвращает число напечатанных элементов */
int put_elements(double *ptr_array, int size)
{
    int i;
    for (i = 0; i < size; i++) {
        printf("[%d]=%-10.2f", i, ptr_array[i]);
        if ((i + 1) % 4 == 0)
            printf("\n");
    }
    if (size % 4 != 0)
        printf("\n");
    return size;
}

int main(void)
{
    double *ptr_array;      /* 1. указатель на динамический массив */
    double *result;
    int size;

    setlocale(LC_ALL, "Russian");

    size = read_int("Введите размер массива: ", 1, MAX_SIZE);   /* 2 */

    ptr_array = (double *)malloc(size * sizeof(double));         /* 3 */
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements(ptr_array, size);                              /* 4 */

    result = calc_elements(ptr_array, size);                     /* 5 */
    if (result == NULL) {
        puts("error");
        free(ptr_array);
        return -1;
    }

    printf("\nИсходный массив:\n");                              /* 6 */
    put_elements(ptr_array, size);
    printf("\nРезультат преобразования (квадраты элементов):\n");
    put_elements(result, size);

    free(ptr_array);                                             /* 7 */
    free(result);
    return 0;
}
