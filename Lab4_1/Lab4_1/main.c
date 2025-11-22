#define _CRT_END_C_HEADER
#include <stdio.h>
#include <stdlib.h>

// Функції обчислення
double mean_value(const unsigned int* A, unsigned int Size) {
    if (Size == 0) return 0.0;
    unsigned long long sum = 0;
    for (unsigned int i = 0; i < Size; i++) {
        sum += A[i];
    }
    return (double)sum / Size;
}

unsigned int find_min(const unsigned int* A, unsigned int Size) {
    if (Size == 0) return 0;
    unsigned int min = A[0];
    for (unsigned int i = 1; i < Size; i++) {
        if (A[i] < min) min = A[i];
    }
    return min;
}

float find_max(const float* B, unsigned int Size) {
    if (Size == 0) return 0.0f;
    float max = B[0];
    for (unsigned int i = 1; i < Size; i++) {
        if (B[i] > max) max = B[i];
    }
    return max;
}
// Функції роботи з масивами
void fill_int_array(unsigned int* A, unsigned int Size) {
    for (unsigned int j = 0; j < Size; j++) {
        A[j] = Size - (j + 1);
    }
}

void fill_float_array(float* B, unsigned int Size) {
    for (unsigned int j = 0; j < Size; j++) {
        B[j] = 5.0f * j + 5.0f;
    }
}

void print_int_array(const unsigned int* A, unsigned int Size) {
    printf("[");
    for (unsigned int i = 0; i < Size; i++) {
        printf("%u%s", A[i], (i < Size - 1) ? ", " : "");
    }
    printf("]\n");
}

void print_float_array(const float* B, unsigned int Size) {
    printf("[");
    for (unsigned int i = 0; i < Size; i++) {
        printf("%.1f%s", B[i], (i < Size - 1) ? ", " : "");
    }
    printf("]\n");
}