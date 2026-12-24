#ifndef ARRAYS_H
#define ARRAYS_H
#define A 0.0 
#define B 2.0 
// задание 1
// функция для чисел в массиве
double calculate(double x);
// заполнение массива значениями функции
double* full_elements(double* ptr_array, int size);
// выполнение преобразования на значениями массива
double* calc_elements(double* ptr_array, int size);
// печать элементов массива
int put_elements(double* ptr_array, int size);
// ДЗ 13
double averageWithoutMin(double* ptr_array, int size);

// задание 2
// сумма элементов от begin до end включительно + ДЗ 14
double sum_elements(double* begin, double* end);
// нахождение индекса числа
int find_element(double* ptr_array, int n, double element);
// нахождение индекса минимального числа
int find_min_index(double* ptr_array, int n);

// задание 3
// удаление одного элемента k со сдвигом
int delete_k(double* ptr_arr, int size, int k);
// Удаление из массива каждого k-го элемента
int delete_each_k(double** ptr_arr, int size, int k);
// вставка элемента в указанную позицию со сдвигом 
int insert_at(double* ptr_arr, int size, int pos, double value);
// Вставка после каждого k-го элемента
double* insert_after_each_k(double* ptr_arr, int* size, int k, double value);
void sort_kokteil(double* ptrarr, int n);
void sort_insert(double* ptrarr, int n);

typedef struct Node {
    double data;
    struct Node* next;
    struct Node* prev;
} Node;
Node* create_list(double* arr, int size);
void print_list(Node* head);
void free_list(Node* head);
Node* insert_sort(Node* head);
void kokteil_sort(Node* head);
#endif
