#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "arrays.h"
#include <math.h>

double calculate(double x) {
    return x * x + 3.0 * x - 1.0;
}

double* full_elements(double* ptr_array, int size) {
    double step;
    if (size > 1) {
        step = (B - A) / (size - 1);
    }
    else {
        step = 0.0;
    }

    for (int i = 0; i < size; i++) {
        double x = A + i * step;
        ptr_array[i] = calculate(x);
    }
    return ptr_array;
}

double* calc_elements(double* ptr_array, int size) {
    double* new_array = (double*)malloc(size * sizeof(double));
    if (new_array == NULL) {
        return NULL;
    }

    for (int i = 0; i < size; i++) {
        if (i % 2 == 0) {
            new_array[i] = ptr_array[i];
        }
        else {
            new_array[i] = ptr_array[i] + 1.0;
        }
    }
    return new_array;
}

int put_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%.2lf, ", ptr_array[i]);
    }
    return size;
}



double averageWithoutMin(double* ptr_array, int size) {
    if (size <= 0) {
        return 0.0;
    }

    double minVal = ptr_array[0];
    for (int i = 1; i < size; i++) {
        if (ptr_array[i] < minVal) {
            minVal = ptr_array[i];
        }
    }

    double sum = 0.0;
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (ptr_array[i] != minVal) {
            sum = sum + ptr_array[i];
            count++;
        }
    }

    if (count == 0) {
        return 0.0;
    }
    return sum / count;
}

double sum_elements(double* begin,double* end) {
    double sum = 0.0;
    for (double* p = begin; p <= end; p++) {
        sum = sum + *p;
    }
    return sum;
}

int find_element(double* ptr_array, int n, double element) {
    for (int i = 0; i < n; i++) {
        if (fabs(ptr_array[i] - element) < 0.009) {
            return i;
        }
    }
    return -1;
}

int find_min_index(double* ptr_array, int n) {
    if (n <= 0) {
        return -1;
    }
    int min_index = 0;
    for (int i = 1; i < n; i++) {
        if (ptr_array[i] < ptr_array[min_index]) {
            min_index = i;
        }
    }
    return min_index;
}

int delete_k(double* ptr_arr, int size, int k) {
    int n = size - 1;
    for (int i = k; i < (size - 1); i++) {
        ptr_arr[i] = ptr_arr[i + 1];
    }
    return n;
}

int delete_each_k(double** ptr_arr, int size, int k) {
    if (k <= 0 || size <= 0) {
        return size;
    }

    int last = (size / k) * k - 1;
    for (int i = last; i >= k - 1; i -= k) {
        size = delete_k(*ptr_arr, size, i);
    }

    if (size > 0) {
        double* tmp = (double*)realloc(*ptr_arr, size * sizeof(double));
        if (tmp != NULL) {
            *ptr_arr = tmp;
        }
    }
    return size;
}

int insert_at(double* ptr_arr, int size, int pos, double value) {
    for (int i = size; i > pos; i--) {
        ptr_arr[i] = ptr_arr[i - 1];
    }
    ptr_arr[pos] = value;
    return size + 1;
}

double* insert_after_each_k(double* ptr_arr, int* size, int k, double value) {
    if (k <= 0 || *size <= 0) {
        return ptr_arr;
    }
    int count = *size / k;
    int new_size = *size + count;
    double* tmp = (double*)realloc(ptr_arr, new_size * sizeof(double));
    if (tmp == NULL) {
        puts("error");
        return ptr_arr;
    }
    ptr_arr = tmp;
    int cur_size = *size;
    for (int pos = count * k; pos >= k; pos -= k) {
        cur_size = insert_at(ptr_arr, cur_size, pos, value);
    }
    *size = cur_size;
    return ptr_arr;
}

void sort_kokteil(double* ptrarr, int n) {
    int left = 0;
    int right = n - 1;
    int swapped = 1;
    while (left < right) {
        swapped = 0;
        for (int i = left; i < right; i++) {
            if (ptrarr[i] > ptrarr[i + 1]) {
                double temp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = temp;
                swapped = 1;
            }
        }
        right--;
        for (int i = right; i > left; i--) {
            if (ptrarr[i - 1] > ptrarr[i]) {
                double temp = ptrarr[i - 1];
                ptrarr[i - 1] = ptrarr[i];
                ptrarr[i] = temp;
                swapped = 1;
            }
        }
        left++;
    }
}

void sort_insert(double* ptrarr, int n) {
    for (int i = 1; i < n; i++) {
        double temp = ptrarr[i];
        int j = i - 1;

        while (j >= 0 && ptrarr[j] > temp) {
            ptrarr[j + 1] = ptrarr[j];
            j--;
        }
        ptrarr[j + 1] = temp;
    }
}

Node* create_list(double* arr, int size) {
    Node* head = NULL;
    for (int i = size - 1; i >= 0; i--) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->data = arr[i];
        node->next = head;
        node->prev = NULL;
        if (head != NULL) {
            head->prev = node;
        }
        head = node;

    }
    return head;
}

void print_list(Node* head) {
    Node* p = head;
    int i = 0;
    while (p != NULL) {
        printf("%.2lf, ",p->data);
        p = p->next;
        i++;
    }
}

void free_list(Node* head) {
    while (head != NULL) {
        Node* tmp = head;
        head = head->next;
        free(tmp);
    }
}

Node* insert_sort(Node* head) {
    Node* sorted = NULL;
    Node* curr = head;
    while (curr != NULL) {
        Node* next = curr->next;
        if (sorted == NULL || curr->data <= sorted->data) {
            curr->next = sorted;
            sorted = curr;
        }
        else {
            Node* p = sorted;
            while (p->next != NULL && p->next->data < curr->data) {
                p = p->next;
            }
            curr->next = p->next;
            p->next = curr;
        }
        curr = next;
    }
    return sorted;
}

void kokteil_sort(Node* head) {
    if (head == NULL) return;
    Node* left = head;
    Node* right = head;
    while (right->next != NULL) {
        right = right->next;
    }
    int swapped = 1;
    while (left != right && swapped) {
        swapped = 0;
        for (Node* p = left; p != right; p = p->next) {
            if (p->data > p->next->data) {
                double tmp = p->data;
                p->data = p->next->data;
                p->next->data = tmp;
                swapped = 1;
            }
        }
        right = right->prev;
        if (left == right || !swapped) break;
        for (Node* p = right; p != left; p = p->prev) {
            if (p->prev->data > p->data) {
                double tmp = p->prev->data;
                p->prev->data = p->data;
                p->data = tmp;
                swapped = 1;
            }
        }
        left = left->next;
    }
}
