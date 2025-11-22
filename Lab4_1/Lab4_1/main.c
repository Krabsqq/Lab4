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
// Основна програма
int main() {
    unsigned int Size;

    printf("Laboratory Work: Dynamic Arrays\n");
    printf("Enter array size: ");
    if (scanf_s("%u", &Size) != 1) {
        printf("Error: invalid input!\n");
        return 1;
    }

    if (Size == 0) {
        printf("Error: array size cannot be 0!\n");
        return 1;
    }

    unsigned int* A = (unsigned int*)malloc(Size * sizeof(unsigned int));
    float* B = (float*)malloc(Size * sizeof(float));

    if (A == NULL || B == NULL) {
        printf("Memory allocation error!\n");
        if (A) free(A);
        if (B) free(B);
        return 1;
    }

    fill_int_array(A, Size);
    fill_float_array(B, Size);

    printf("Array A: ");
    print_int_array(A, Size);
    printf("Array B: ");
    print_float_array(B, Size);

    double average_value = mean_value(A, Size);
    unsigned int min_value = find_min(A, Size);
    float max_value = find_max(B, Size);

    printf("Mean value: %.2f\n", average_value);
    printf("Minimum value: %u\n", min_value);
    printf("Maximum value: %.2f\n", max_value);

    free(A);
    free(B);

    return 0;
}
