#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Базові операції з матрицями
int** create_matrix(int rows, int cols) {
    int** matrix = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
    }
    return matrix;
}

void free_matrix(int** matrix, int rows) {
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

void print_matrix(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d", matrix[i][j]);
        }
        printf("\n");
    }
}
// Аналітичні функції
void max_min_above_diagonal(int** A, int n, int* max_val, int* min_val) {
    *max_val = A[0][1];
    *min_val = A[0][1];

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (A[i][j] > *max_val) *max_val = A[i][j];
            if (A[i][j] < *min_val) *min_val = A[i][j];
        }
    }
}

void print_row_col_sums(int** A, int rows_a, int cols_a, int** B, int rows_b, int cols_b) {
    printf("Row sums of matrix A:\n");
    for (int i = 0; i < rows_a; i++) {
        int sum = 0;
        for (int j = 0; j < cols_a; j++) {
            sum += A[i][j];
        }
        printf("Row %d: %d\n", i, sum);
    }

    printf("\nColumn sums of matrix B:\n");
    for (int j = 0; j < cols_b; j++) {
        int sum = 0;
        for (int i = 0; i < rows_b; i++) {
            sum += B[i][j];
        }
        printf("Column %d: %d\n", j, sum);
    }
}
// Трансформації матриць
int** transpose_matrix(int** B, int rows, int cols) {
    int** transposed = create_matrix(cols, rows);

    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++) {
            transposed[i][j] = B[j][i];
        }
    }
    return transposed;
}

int** multiply_matrices(int** A, int rows_a, int cols_a, int** B, int rows_b, int cols_b) {
    if (cols_a != rows_b) {
        printf("Error: Cannot multiply matrices - incompatible dimensions!\n");
        return NULL;
    }

    int** result = create_matrix(rows_a, cols_b);

    for (int i = 0; i < rows_a; i++) {
        for (int j = 0; j < cols_b; j++) {
            result[i][j] = 0;
            for (int k = 0; k < cols_a; k++) {
                result[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return result;
}
// Сортування
void sort_matrix_row(int** A, int row, int cols) {
    for (int i = 0; i < cols - 1; i++) {
        for (int j = 0; j < cols - i - 1; j++) {
            if (A[row][j] > A[row][j + 1]) {
                int temp = A[row][j];
                A[row][j] = A[row][j + 1];
                A[row][j + 1] = temp;
            }
        }
    }
}
// Головна програма
int main() {
    srand(time(NULL));
    int n, choice;

    printf("Enter matrix size: ");
    scanf("%d", &n);

    // Створення матриць
    int** A = create_matrix(n, n);
    int** B = create_matrix(n, n);

    // Заповнення матриць випадковими значеннями
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A[i][j] = rand() % 10;
            B[i][j] = rand() % 10;
        }
    }

    printf("\n=== Matrix Operations ===\n");
    printf("1. Find max/min above main diagonal\n");
    printf("2. Transpose matrix B\n");
    printf("3. Matrix multiplication A*B\n");
    printf("4. Sort first row of matrix A\n");
    printf("5. Print row/column sums\n");
    printf("Enter your choice (1-5): ");
    scanf("%d", &choice);

    printf("\nMatrix A:\n");
    print_matrix(A, n, n);
    printf("\nMatrix B:\n");
    print_matrix(B, n, n);

    switch (choice) {
    case 1: {
        int max_val, min_val;
        max_min_above_diagonal(A, n, &max_val, &min_val);
        printf("\nMax above diagonal: %d\n", max_val);
        printf("Min above diagonal: %d\n", min_val);
        break;
    }

    case 2: {
        int** transposed = transpose_matrix(B, n, n);
        printf("\nTransposed matrix B:\n");
        print_matrix(transposed, n, n);
        free_matrix(transposed, n);
        break;
    }

    case 3: {
        int** product = multiply_matrices(A, n, n, B, n, n);
        if (product != NULL) {
            printf("\nMatrix multiplication A*B:\n");
            print_matrix(product, n, n);
            free_matrix(product, n);
        }
        break;
    }

    case 4: {
        printf("\nMatrix A before sorting first row:\n");
        print_matrix(A, n, n);
        sort_matrix_row(A, 0, n);
        printf("\nMatrix A after sorting first row:\n");
        print_matrix(A, n, n);
        break;
    }

    case 5: {
        print_row_col_sums(A, n, n, B, n, n);
        break;
    }

    default:
        printf("Invalid choice!\n");
    }

    free_matrix(A, n);
    free_matrix(B, n);

    printf("\nProgram completed.\n");
    return 0;
}