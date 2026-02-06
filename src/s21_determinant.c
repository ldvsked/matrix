#include"s21_matrix.h"

int s21_determinant(matrix_t *A, double *result) {
    int flag = 0;
    if (s21_correct_matrix(A)) {
        flag = 1;
    }
    if (!flag && A->rows != A->columns) {
        flag = 2;
    }
    matrix_t calc_comp;
    if (!flag) {
        flag = s21_calc_complements(A, &calc_comp);
    }
    for (int j = 0; !flag && j < A->columns; j++) {
        *result += A->matrix[0][j] * (calc_comp.matrix[0][j]);
    }
    return flag;
}