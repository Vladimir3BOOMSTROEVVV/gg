#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "arrays.h"
#include <math.h>
#include <time.h>

int main(void) {
    setlocale(LC_CTYPE, "RUS");

    double* ptr_array;
    
    int size;

    printf("задание 1 Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Ошибка: некорректный размер массива.\n");
        return -1;
    }

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements(ptr_array, size);

    double* calc_array = calc_elements(ptr_array, size);
    if (calc_array == NULL) {
        puts("error");
        free(ptr_array);
        return -1;
    }

    double* sort_array = calc_elements(ptr_array, size);
    if (sort_array == NULL) {
        puts("error");
        free(ptr_array);
        return -1;
    }
    //printf("\nИсходный массив (f(x) = x^2 + 3x - 1 на [%.1lf; %.1lf]):\n", A, B);
    //put_elements(ptr_array, size);

    Node* list = create_list(calc_array, size);
    //print_list(list);

    Node* list2 = create_list(calc_array, size);
    //print_list(list);
    printf("\nМассив:\n");
    //put_elements(calc_array, size);

    clock_t t,k,i,j;
    double sort_time;
    t = clock();
    kokteil_sort(list);
    sort_time = (clock() - t) * 1. / CLOCKS_PER_SEC;
    printf("\nШейкерная сортировка:\n");
    //put_elements(calc_array, size);
    printf("\nВремя шейкеной списка сортировки: %.6lf\n", sort_time);
    
    double sort_time2;
    k = clock();
    sort_kokteil(sort_array, size);
    sort_time2 = (clock() - k) * 1. / CLOCKS_PER_SEC;
    printf("\nШейкерная сортировка:\n");
    //put_elements(calc_array, size);
    printf("\nВремя шейкеной  массива сортировки: %.6lf\n", sort_time2);
    
    double sort_time3;
    i = clock();
    list2 =insert_sort(list2);
    sort_time3 = (clock() - i) * 1. / CLOCKS_PER_SEC;
    printf("\nСортировка вставкой:\n");
    //put_elements(calc_array, size);
    printf("\nВремz сортировки списка вставкой: %.6lf\n", sort_time3);

    double sort_time4;
    j = clock();
    sort_insert(calc_array, size);
    sort_time2 = (clock() - j) * 1. / CLOCKS_PER_SEC;
    printf("\nСортировка вставкой:\n");
    //put_elements(calc_array, size);
    printf("\nВремz сортировки массива вставкой: %.6lf\n", sort_time2);

    free(ptr_array);
    free(calc_array);
    free_list(list);
    return 0;
}






//void t1() {
//    int size;
//    double* ptr_array;
//    printf("\nДЗ 14 максимум в интервале [K, M]\n");
//    int K, M;
//    printf("Введите индекс K (от 0 до %d): ", size - 1);
//    scanf("%d", &K);
//    printf("Введите индекс M (от 0 до %d): ", size - 1);
//    scanf("%d", &M);
//
//    if (K < 0 || K >= size || M < 0 || M >= size) {
//        printf("Ошибка: индексы выходят за границы [0, %d].\n", size - 1);
//    }
//    else {
//        double sumRes = sum_elements(ptr_array + K, ptr_array + M);
//        printf("Сумма элементов на интервале [%d, %d] = %.2lf\n", K, M, sumRes);
//    }
//    printf("\nДЗ 13 среднее без минимального значения \n");
//    double avgRes = averageWithoutMin(ptr_array, size);
//    printf("Среднее арифметическое (кроме минимума) = %.2lf\n", avgRes);
//
//    printf("\nзадание 2.1 сумма элементов от begin до end \n");
//    int begin, end;
//    printf("Введите индекс begin (от 0 до %d): ", size - 1);
//    scanf("%d", &begin);
//    printf("Введите индекс end (от 0 до %d): ", size - 1);
//    scanf("%d", &end);
//    if (begin < 0 || begin >= size || end < 0 || end >= size) {
//        printf("Ошибка: индексы выходят за границы [0, %d].\n", size - 1);
//    }
//    else {
//        double sumRes = sum_elements(ptr_array + begin, ptr_array + end);
//        printf("Сумма элементов на интервале [%d, %d] = %.2lf\n", begin, end, sumRes);
//    }
//    printf("\nзадание 2.2 поиск элемента\n");
//    double target;
//    printf("Введите искомое значение элемента: ");
//    if (scanf("%lf", &target) == 1) {
//        int foundIdx = find_element(ptr_array, size, target);
//        if (foundIdx != -1) {
//            printf("Элемент %.2lf найден на индексе %d\n", target, foundIdx);
//        }
//        else {
//            printf("Элемент %.2lf не найден (результат: -1)\n", target);
//        }
//    }
//    printf("\nзадание 2.3 индекс минимального элемента \n");
//    int minIdx = find_min_index(ptr_array, size);
//    if (minIdx != -1) {
//        printf("Индекс минимального элемента: %d (значение = %.2lf)\n", minIdx, ptr_array[minIdx]);
//    }
//
//    printf("\nЗадание 3.1 удаление каждого k-го элемента\n");
//    int k_del;
//    printf("Введите k (k >= 1): ");
//    if (scanf("%d", &k_del) == 1 && k_del >= 1) {
//        size = delete_each_k(&ptr_array, size, k_del);
//        printf("Массив после удаления каждого %d-го элемента:\n", k_del);
//        put_elements(ptr_array, size);
//    }
//    else {
//        printf("Ошибка: некорректное значение k.\n");
//    }
//
//    printf("\nЗадание 3.2 вставка -999 после каждого k-го элемента\n");
//    if (size > 0) {
//        int k_ins;
//        printf("Введите k (k >= 1): ");
//        if (scanf("%d", &k_ins) == 1 && k_ins >= 1) {
//            ptr_array = insert_after_each_k(ptr_array, &size, k_ins, -999.0);
//            printf("Массив после вставки -999 после каждого %d-го элемента:\n", k_ins);
//            put_elements(ptr_array, size);
//        }
//        else {
//            printf("Ошибка: некорректное значение k.\n");
//        }
//    }
//    else {
//        printf("Массив пуст, вставка невозможна.\n");
//    }
//}
