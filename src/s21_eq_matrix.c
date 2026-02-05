#include<stdio.h>
#include"s21_matrix.h"
#include<math.h>

#define SUCCESS 1
#define FAILURE 0

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
    int flag = SUCCESS;
    if (correct_matrix(A) || correct_matrix(B) || eq_sizes(A, B)) {
        flag = FAILURE;
    }
    for (int i = 0; flag && i < A -> rows; i++) {
        for (int j = 0; flag && j < A -> columns; j++) {
            if (!(fabs(A -> matrix[i][j] - B -> matrix[i][j]) < 1e-6))  {
                flag = FAILURE;
            }
        }
    }
    return flag;
}