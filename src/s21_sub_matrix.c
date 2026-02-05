#include"s21_matrix.h"
#include<stdio.h>

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result){
    int flag = 0;
    if (correct_matrix(A)|| correct_matrix(B) || correct_matrix(result)) {
        flag = 1;
    }
    if (!flag || eq_sizes(A, B) || eq_sizes(B, result)) {
        flag = 2;
    }
    if (!flag) {
        result -> rows = A -> rows;
        result -> columns = A -> columns;
    }
    for (int i = 0; !flag && i < result -> rows; i++) {
        for (int j = 0; !flag && j < result -> columns; j++) {
            result -> matrix[i][j] = A -> matrix[i][j] - B -> matrix[i][j];
        }
    }
    return flag;
}