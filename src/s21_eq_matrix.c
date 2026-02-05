#include<stdio.h>
#include"s21_matrix.h"

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
    int flag = SUCCESS;
    if (A == NULL || B == NULL || !A -> rows || !A -> columns || !B -> rows || !B -> columns) {
        flag = FAILURE;
    }
    if (!flag || A -> rows != B -> rows || A -> columns != B -> columns) {
        flag = FAILURE;
    }
    for (int i = 0; flag && i < A -> rows; i++) {
        for (int j = 0; flag && j < A -> columns; j++) {
            if (A -> matrix[i][j] != B -> matrix[i][j]) {
                flag = FAILURE;
            }
        }
    }
    return flag;
}