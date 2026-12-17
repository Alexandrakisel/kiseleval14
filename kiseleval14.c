/*
 * Лабораторная работа 14. Передача массивов по ссылке
 * Задания 1-3 + вариант 7 (минимум в интервале значений (A, B))
 */
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <windows.h>

#define N 100   /* максимальный размер массива */
#define K 2.5   /* константа, на которую уменьшается каждый элемент */

/* Функция из задания 2 лабы 8: y = x - 3*cos^2(1.04*x) */
double f(double x)
{
    return x - 3.0 * cos(1.04 * x) * cos(1.04 * x);
}


/* ---------- Задание 1. Заполнение массива ---------- */
/* Заполнение массива значениями функции с шагом h (табулирование из лабы 8) */
double *full_elements(double *ptr_array, int n)
{
    double h, x;
    int i;

    printf("Введите шаг табуляции h: ");
    scanf("%lf", &h);

    for (i = 0; i < n; i++)
    {
        x = i * h;
        ptr_array[i] = f(x);
        printf("| %5.2f | %6.4f |\n", x, ptr_array[i]);
    }
    return ptr_array;
}

/* ---------- Задание 1. Печать массива ---------- */
int put_elements(double *ptr_array, int n)
{
    int i;

    printf("\n индекс | значение\n");
    printf("-------------------\n");
    for (i = 0; i < n; i++)
        printf("%6d  %9.3f\n", i, ptr_array[i]);
    return n;
}


/* ---------- Задание 2. Сумма элементов от begin до end включительно ---------- */
double sum_elements(double *ptr_array, int begin, int end)
{
    int i;
    double sum = 0.0;

    for (i = begin; i <= end; i++)
        sum += ptr_array[i];
    return sum;
}

/* ---------- Задание 2. Поиск элемента, равного заданному ---------- */
int find_element(double *ptr_array, int n, double element)
{
    int i;

    for (i = 0; i < n; i++)
        if (ptr_array[i] == element)
            return i;
    return -1;
}

/* ---------- Задание 3, вариант 7. Минимум среди элементов в интервале (A, B) ---------- */
double min_in_interval(double *ptr_array, int n, double A, double B)
{
    int i;
    int found = 0;
    double min = 0.0;

    for (i = 0; i < n; i++)
        if (ptr_array[i] > A && ptr_array[i] < B)
            if (!found || ptr_array[i] < min)
            {
                min = ptr_array[i];
                found = 1;
            }

    if (!found)
        printf("В интервале (%.3f, %.3f) элементов нет\n", A, B);
    return min;
}

int main()
{
    double array[N];
    int size = 0, k = 0;
    double A, B, element;
    int begin, end, index;
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, "Russian");
    while (k != 5)
    {
        printf("1 - Задание 1 (заполнение, обработка, печать массива)\n");
        printf("2 - Задание 2 (сумма на отрезке индексов, поиск элемента)\n");
        printf("3 - Задание 3 вар.7 (минимум в интервале значений (A,B))\n");
        printf("4 - Все задания подряд\n");
        printf("5 - Выход\n");
        printf("Ваш выбор: ");
        if (scanf("%d", &k) != 1)
            break;

        switch (k)
        {
            case 1:
            case 4:
                printf("Введите размер массива (1..%d) > ", N);
                if (scanf("%d", &size) != 1 || size < 1 || size > N)
                {
                    printf("Неверный размер\n");
                    break;
                }

                printf("Заполнение массива:\n");
                full_elements(array, size);
                put_elements(array, size);

                if (k == 1)
                    break;
                /* fall through: пункт 4 выполняет и задания 2, 3 */

            case 2:
                printf("\n--- Задание 2 ---\n");
                if (size == 0)   /* массив ещё не заполнен */
                {
                    printf("Массив пуст - сначала выполните задание 1\n");
                    break;
                }
                printf("Введите begin и end (0..%d): ", size - 1);
                scanf("%d %d", &begin, &end);
                if (begin < 0 || end >= size || begin > end)
                    printf("Неверные индексы\n");
                else
                    printf("Сумма элементов [%d..%d] = %.4f\n", begin, end, sum_elements(array, begin, end));

                printf("Введите искомый элемент: ");
                scanf("%lf", &element);
                index = find_element(array, size, element);
                if (index != -1)
                    printf("Элемент %.3f найден на позиции %d\n", element, index);
                else
                    printf("Элемент %.3f не найден\n", element);
                if (k == 2)
                    break;
                /* fall through: пункт 4 выполняет и задание 3 */

            case 3:
                printf("\n--- Задание 3, вариант 7 ---\n");
                if (size == 0)   /* массив ещё не заполнен */
                {
                    printf("Массив пуст - сначала выполните задание 1\n");
                    break;
                }
                printf("Введите границы интервала A и B: ");
                scanf("%lf %lf", &A, &B);
                printf("Минимум в интервале (%.3f, %.3f) = %.4f\n", A, B, min_in_interval(array, size, A, B));
                break;

            case 5: printf("Выход\n"); break;
            default: printf("Нет такого пункта\n");
        }
    }
    return 0;
}
