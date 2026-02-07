#include"s21_matrix.h"
#include<math.h>
#include<stdio.h>
#include<stdlib.h>

double s21_det_upper_row_without_column(matrix_t *A, int *pat_c, int crossed_row, int row, int count){
    double result = 0;
    int flag = 0;
    int count_crossed = 0;
    if (row == crossed_row) {
        row++;
    }

    for (int j = 0 ; !flag && j < A->columns; j++){
        if (pat_c[j] && count == 1){
            result = A->matrix[row][j];
            flag = 1;
        }
        if (pat_c[j] && count != 1){
            pat_c[j] = 0; // вычеркнули стобец
            int pow = 1;
            if ((j - count_crossed) % 2 != 0){ // всегда по верхней строке
                pow = -1;
            }
            double plus = pow * A->matrix[row][j] * s21_det_upper_row_without_column(A, pat_c, crossed_row, row + 1, count - 1);
            result += plus;
            pat_c[j] = 1; // вернули столбец
        }  else {
            count_crossed++;
        }
    }

    return result;
}

int s21_calc_complements(matrix_t *A, matrix_t *result){
    int flag = 0;
    if (s21_correct_matrix(A)){
        flag = 1;
    }
    if (!flag && A->rows != A->columns) {
        flag = 2;
    }
    int flag_1 = 0;
    if (!flag && A->rows == 1){
        flag_1 = 1;
    }
    if (!flag){
        flag = s21_create_matrix(A->rows, A->columns, result);
    }
    if (!flag && flag_1) {
        result->matrix[0][0] = 1;
    }
    int *pat_c = NULL;
    if (!flag) {
        pat_c = calloc(A->columns, sizeof(int));
        if (!pat_c) flag = 1;
    }
    for (int i = 0; !flag && !flag_1 && i < A->columns; i++){
        pat_c[i] = 1;
    }
    for (int i = 0; !flag && !flag_1 && i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
            pat_c[j] = 0;
            int pow = 1;
            if ((i + j) % 2) {
                pow = -1;
            }
            result->matrix[i][j] = pow * s21_det_upper_row_without_column(A, pat_c, i, 0, A->columns - 1);
            pat_c[j] = 1;
        }
    }
    if (pat_c) free(pat_c);
    return flag;
}

