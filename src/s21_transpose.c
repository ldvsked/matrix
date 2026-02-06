#include"s21_matrix.h"

int s21_transpose(matrix_t *A, matrix_t *result){
    int flag = 0;
    if (s21_correct_matrix(A)){
        flag = 1;
    }
    if (!flag){
        flag = s21_create_matrix(A -> columns, A -> rows, result);
    }
    for (int i = 0; !flag && i < A -> rows; i++) {
        for (int j = 0; j < A -> columns; j++) {
            result -> matrix[j][i] = A -> matrix[i][j];
        }
    }
    return flag;

}