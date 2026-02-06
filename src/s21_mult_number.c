#include"s21_matrix.h"

int s21_mult_number(matrix_t *A, double number, matrix_t *result){
    int flag = 0;
    if (s21_correct_matrix(A)){
        flag = 1;
    }
    if (!flag) {
        flag = s21_create_matrix(A -> rows, A -> columns, result);
    }
    for (int i = 0; !flag && i < A -> rows; i ++){
        for (int j = 0; j < A -> columns; j++) {
            result -> matrix[i][j] = number * (A -> matrix[i][j]);
        }
    }
    return flag;
}