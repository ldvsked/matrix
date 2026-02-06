#include"s21_matrix.h"

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result){
    int flag = 0;
    if (s21_correct_matrix(A) || s21_correct_matrix(B)) {
        flag = 1;
    }
    if (!flag && A -> columns != B -> rows) {
        flag = 2;
    }
    if (!flag) {
        flag = s21_create_matrix(A -> rows, B -> columns, result);
    }
    for (int i = 0; !flag && i < A -> rows; i++) {
        for (int j = 0; j < B -> columns; j++){
            result -> matrix[i][j] = 0;
            for (int k = 0; k < A -> columns; k++) {
                result -> matrix[i][j] += A -> matrix[i][k]  * B -> matrix[k][j];
            }
        }
    }
    return flag;
}