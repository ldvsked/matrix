#include"s21_matrix.h"

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result){
    int flag = 0;
    if (s21_correct_matrix(A)|| s21_correct_matrix(B)) {
        flag = 1;
    }
    if (!flag && s21_eq_sizes(A, B)) {
        flag = 2;
    }
    if (!flag) {
        flag = s21_create_matrix(A -> rows, A -> columns, result);
    }
    for (int i = 0; !flag && i < result -> rows; i++) {
        for (int j = 0; !flag && j < result -> columns; j++) {
            result -> matrix[i][j] = A -> matrix[i][j] + B -> matrix[i][j];
        }
    }
    return flag;
}