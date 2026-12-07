/*
 * Лабораторная работа 16. Динамический массив.
 * Задание 2. Массив хранит значения типа double и заполняется
 *            случайными числами от -1 до 1.
 *
 * 2.1 Удаление элементов (8 вариантов):
 *     1 - элемент с заданным номером;
 *     2 - каждый k-й элемент;
 *     3 - K элементов, начиная с заданного номера;
 *     4 - элементы, значение которых превышает A;
 *     5 - два максимальных элемента;
 *     6 - все отрицательные элементы;
 *     7 - максимальный и минимальный элементы;
 *     8 - все элементы, меньшие среднего арифметического.
 *
 * 2.2 Вставка значения -999 (8 вариантов):
 *     1 - в случайную позицию;
 *     2 - после каждого k-го элемента;
 *     3 - K элементов после минимального;
 *     4 - после последнего отрицательного;
 *     5 - перед максимальным;
 *     6 - после каждого положительного;
 *     7 - до и после минимального;
 *     8 - перед первым отрицательным.
 *
 * Номера вариантов выбираются в меню, так что программа покрывает все пункты.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define NEW_VALUE (-999.0)
#define MAX_SIZE  1000000

/* ---------- ввод ---------- */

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

double read_double(const char *prompt)
{
    double x;
    int r;
    for (;;) {
        printf("%s", prompt);
        r = scanf("%lf", &x);
        if (r == EOF)
            exit(0);
        if (r == 1)
            return x;
        printf("  Ошибка: нужно вещественное число.\n");
        while (getchar() != '\n' && !feof(stdin))
            ;
    }
}

/* ---------- базовые функции ---------- */

/* Заполнение случайными числами от -1 до 1 */
void fill_random(double *a, int n)
{
    int i;
    for (i = 0; i < n; i++)
        a[i] = -1.0 + 2.0 * rand() / RAND_MAX;
}

void put_elements(const char *title, double *a, int n)
{
    int i;
    printf("%s (элементов: %d)\n", title, n);
    if (n == 0) {
        printf("  (массив пуст)\n\n");
        return;
    }
    for (i = 0; i < n; i++) {
        printf("%10.3f", a[i]);
        if ((i + 1) % 8 == 0)
            printf("\n");
    }
    if (n % 8 != 0)
        printf("\n");
    printf("\n");
}

/* Удаление элемента с индексом k сдвигом; возвращает новое число элементов */
int delete_k(double *ptr_arr, int size, int k)
{
    int i, n = size - 1;
    for (i = k; i < n; i++)
        ptr_arr[i] = ptr_arr[i + 1];
    return n;
}

/* Вставка значения num перед элементом с индексом index (0..size) */
double *insert(double *ptr_arr, int *size, int index, double num)
{
    int i, size_n = (*size) + 1;
    double *ptr_arr_n;

    if (ptr_arr == NULL)
        return NULL;
    ptr_arr_n = (double *)realloc(ptr_arr, size_n * sizeof(double));
    if (ptr_arr_n == NULL)
        return ptr_arr;
    ptr_arr = ptr_arr_n;
    for (i = size_n - 1; i > index; i--)
        ptr_arr[i] = ptr_arr[i - 1];
    ptr_arr[index] = num;
    *size = size_n;
    return ptr_arr;
}

/* Уменьшение выделенной памяти до n элементов (не менее одного) */
double *shrink(double *a, int n)
{
    double *p = (double *)realloc(a, (n > 0 ? n : 1) * sizeof(double));
    return p ? p : a;
}

/* Индекс первого максимального (want_max=1) или минимального элемента,
   элемент с индексом skip пропускается; -1, если подходящих нет */
int find_extreme(double *a, int n, int want_max, int skip)
{
    int i, best = -1;
    for (i = 0; i < n; i++) {
        if (i == skip)
            continue;
        if (best < 0 || (want_max ? a[i] > a[best] : a[i] < a[best]))
            best = i;
    }
    return best;
}

/* ---------- 2.1 удаление ---------- */

int op_delete(int variant, double *a, int size)
{
    int i, k, s, t, im, in;
    double x, mean = 0;

    switch (variant) {
    case 1:
        k = read_int("Номер удаляемого элемента: ", 1, size);
        size = delete_k(a, size, k - 1);
        break;
    case 2:
        k = read_int("k (удалять каждый k-й элемент): ", 1, size);
        for (i = k - 1; i < size; i += k - 1)
            size = delete_k(a, size, i);
        break;
    case 3:
        s = read_int("Номер, с которого удалять: ", 1, size);
        k = read_int("Сколько элементов удалить (K): ", 1, size);
        if (s - 1 + k > size)
            k = size - s + 1;
        for (t = 0; t < k; t++)
            size = delete_k(a, size, s - 1);
        break;
    case 4:
        x = read_double("A (удалить элементы, большие A): ");
        for (i = 0; i < size;)
            if (a[i] > x)
                size = delete_k(a, size, i);
            else
                i++;
        break;
    case 5:
        for (t = 0; t < 2 && size > 0; t++)
            size = delete_k(a, size, find_extreme(a, size, 1, -1));
        break;
    case 6:
        for (i = 0; i < size;)
            if (a[i] < 0)
                size = delete_k(a, size, i);
            else
                i++;
        break;
    case 7:
        in = find_extreme(a, size, 0, -1);
        im = find_extreme(a, size, 1, in);
        if (im < 0) {                       /* в массиве один элемент */
            size = delete_k(a, size, in);
        } else if (im > in) {               /* сначала удаляем элемент с большим индексом */
            size = delete_k(a, size, im);
            size = delete_k(a, size, in);
        } else {
            size = delete_k(a, size, in);
            size = delete_k(a, size, im);
        }
        break;
    case 8:
        for (i = 0; i < size; i++)
            mean += a[i];
        mean /= size;
        printf("Среднее арифметическое: %.3f\n", mean);
        for (i = 0; i < size;)
            if (a[i] < mean)
                size = delete_k(a, size, i);
            else
                i++;
        break;
    }
    return size;
}

/* ---------- 2.2 вставка ---------- */

double *op_insert(int variant, double *a, int *size)
{
    int i, k, t, pos;

    if (*size == 0 && variant != 1) {
        printf("Массив пуст, вставка невозможна.\n");
        return a;
    }

    switch (variant) {
    case 1:
        pos = rand() % (*size + 1);
        printf("Позиция вставки: %d\n", pos + 1);
        a = insert(a, size, pos, NEW_VALUE);
        break;
    case 2:
        k = read_int("k (вставлять после каждого k-го): ", 1, *size);
        for (i = k - 1; i < *size; i += k + 1)
            a = insert(a, size, i + 1, NEW_VALUE);
        break;
    case 3:
        k = read_int("K (сколько элементов вставить): ", 1, 1000);
        pos = find_extreme(a, *size, 0, -1);
        for (t = 0; t < k; t++)
            a = insert(a, size, pos + 1, NEW_VALUE);
        break;
    case 4:
        for (pos = *size - 1; pos >= 0 && a[pos] >= 0; pos--)
            ;
        if (pos < 0)
            printf("Отрицательных элементов нет.\n");
        else
            a = insert(a, size, pos + 1, NEW_VALUE);
        break;
    case 5:
        pos = find_extreme(a, *size, 1, -1);
        a = insert(a, size, pos, NEW_VALUE);
        break;
    case 6:
        for (i = 0; i < *size;)
            if (a[i] > 0) {
                a = insert(a, size, i + 1, NEW_VALUE);
                i += 2;
            } else {
                i++;
            }
        break;
    case 7:
        pos = find_extreme(a, *size, 0, -1);
        a = insert(a, size, pos + 1, NEW_VALUE);   /* после минимального */
        a = insert(a, size, pos, NEW_VALUE);       /* перед минимальным  */
        break;
    case 8:
        for (pos = 0; pos < *size && a[pos] >= 0; pos++)
            ;
        if (pos == *size)
            printf("Отрицательных элементов нет.\n");
        else
            a = insert(a, size, pos, NEW_VALUE);
        break;
    }
    return a;
}

/* ---------- главная программа ---------- */

int main(void)
{
    double *a;
    int size, choice, variant;

    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    size = read_int("Введите размер массива: ", 1, MAX_SIZE);
    a = (double *)malloc(size * sizeof(double));
    if (a == NULL) {
        puts("error");
        return -1;
    }
    fill_random(a, size);
    put_elements("Исходный массив", a, size);

    for (;;) {
        printf("1 - удаление (2.1), 2 - вставка -999 (2.2), 0 - выход\n");
        choice = read_int("Ваш выбор: ", 0, 2);
        if (choice == 0)
            break;
        if (choice == 1) {
            if (size == 0) {
                printf("Массив пуст.\n");
                continue;
            }
            variant = read_int("Вариант удаления (1-8): ", 1, 8);
            size = op_delete(variant, a, size);
            a = shrink(a, size);
            put_elements("Массив после удаления", a, size);
        } else {
            variant = read_int("Вариант вставки (1-8): ", 1, 8);
            a = op_insert(variant, a, &size);
            put_elements("Массив после вставки", a, size);
        }
    }

    free(a);
    return 0;
}
