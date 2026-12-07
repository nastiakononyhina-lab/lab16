/*
 * Домашнее задание к работе 16 «Динамический массив», вариант 11.
 *
 * Сформировать массив d0, d1, ..., dh, содержащий:
 *   1) все значения массива a, расположенные между его минимальным
 *      и максимальным элементами;
 *   2) затем элементы массива b от начала до его минимального элемента;
 *   3) затем элементы массива c от его максимального элемента до конца.
 *
 * Принятые уточнения:
 *   - минимальный и максимальный элементы массива a в результат не входят
 *     (берутся значения строго между ними);
 *   - из массива b берутся элементы с первого по минимальный включительно;
 *   - из массива c берутся элементы с максимального включительно по последний;
 *   - если экстремум встречается несколько раз, берётся первое вхождение.
 *
 * Массивы a, b, c и d - динамические; размеры вводятся с клавиатуры,
 * значения генерируются случайно (целые от -20 до 20).
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define MAX_SIZE 100000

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

/* Создание динамического массива из n случайных целых чисел */
int *create_random(int n)
{
    int i;
    int *p = (int *)malloc(n * sizeof(int));
    if (p == NULL)
        return NULL;
    for (i = 0; i < n; i++)
        p[i] = rand() % 41 - 20;
    return p;
}

void put_array(const char *name, const int *p, int n)
{
    int i;
    printf("%s (%d эл.):", name, n);
    for (i = 0; i < n; i++)
        printf(" %d", p[i]);
    printf("\n");
}

/* Индекс первого минимального (want_max = 0) или максимального элемента */
int index_of_extreme(const int *p, int n, int want_max)
{
    int i, best = 0;
    for (i = 1; i < n; i++)
        if (want_max ? p[i] > p[best] : p[i] < p[best])
            best = i;
    return best;
}

/*
 * Формирование массива d.
 * Возвращает указатель на новый массив, в *dn записывает его размер.
 */
int *build_d(const int *a, int n, const int *b, int m, const int *c, int l, int *dn)
{
    int ia_min = index_of_extreme(a, n, 0);
    int ia_max = index_of_extreme(a, n, 1);
    int lo = (ia_min < ia_max) ? ia_min : ia_max;
    int hi = (ia_min < ia_max) ? ia_max : ia_min;
    int ib_min = index_of_extreme(b, m, 0);
    int ic_max = index_of_extreme(c, l, 1);
    int cnt_a = (hi - lo > 1) ? hi - lo - 1 : 0;   /* элементы строго между lo и hi */
    int cnt_b = ib_min + 1;                        /* b[0..ib_min] */
    int cnt_c = l - ic_max;                        /* c[ic_max..l-1] */
    int *d, k = 0, i;

    *dn = cnt_a + cnt_b + cnt_c;
    d = (int *)malloc((*dn) * sizeof(int));
    if (d == NULL)
        return NULL;

    for (i = lo + 1; i < hi; i++)
        d[k++] = a[i];
    for (i = 0; i <= ib_min; i++)
        d[k++] = b[i];
    for (i = ic_max; i < l; i++)
        d[k++] = c[i];
    return d;
}

int main(void)
{
    int n, m, l, dn;
    int *a, *b, *c, *d;

    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    n = read_int("Размер массива a: ", 1, MAX_SIZE);
    m = read_int("Размер массива b: ", 1, MAX_SIZE);
    l = read_int("Размер массива c: ", 1, MAX_SIZE);

    a = create_random(n);
    b = create_random(m);
    c = create_random(l);
    if (a == NULL || b == NULL || c == NULL) {
        puts("error");
        free(a);
        free(b);
        free(c);
        return -1;
    }

    printf("\n");
    put_array("a", a, n);
    put_array("b", b, m);
    put_array("c", c, l);

    printf("\nmin(a) = %d (индекс %d), max(a) = %d (индекс %d)\n",
           a[index_of_extreme(a, n, 0)], index_of_extreme(a, n, 0),
           a[index_of_extreme(a, n, 1)], index_of_extreme(a, n, 1));
    printf("min(b) = %d (индекс %d), max(c) = %d (индекс %d)\n",
           b[index_of_extreme(b, m, 0)], index_of_extreme(b, m, 0),
           c[index_of_extreme(c, l, 1)], index_of_extreme(c, l, 1));

    d = build_d(a, n, b, m, c, l, &dn);
    if (d == NULL) {
        puts("error");
        free(a);
        free(b);
        free(c);
        return -1;
    }

    printf("\n");
    put_array("d", d, dn);

    free(a);
    free(b);
    free(c);
    free(d);
    return 0;
}
