#include"s21_matrix.h"
#include<math.h>
#include<stdio.h>

int det_next_row_without_column(matrix_t *A, int *pat, int row, int count){
    double result = 0;
    int flag = 0;
    int count_crossed = 0;
    for (int j = 0 ; !flag && j < A->columns; j++){
        if (pat[j] && count == 1){
            // printf("1: %lf\n", A->matrix[row][j]);
            result = A->matrix[row][j];
            flag = 1;
        }
        if (pat[j] && count != 1){
            // printf("%lf\n", A->matrix[row][j]);
            pat[j] = 0; // вычеркнули стобец
            int pow = 1;
            if ((j - count_crossed) % 2 != 0){ // всегда по верхней строке
                pow = -1;
            }
            double plus = pow * A->matrix[row][j] * det_next_row_without_column(A, pat, row + 1, count - 1);
            result += plus;
            // printf("plus: %lf\n", plus);
            pat[j] = 1; // вернули столбец
        }  else {
            count_crossed++;
        }
    }
    // printf("res: %f\n", result);
    return result;
}

int s21_calc_complements(matrix_t *A, matrix_t *result){
    int flag = 0;
    if (correct_matrix(A)){
        flag = 1;
    }
    if (!flag && A->rows != A->columns) {
        flag = 2;
    }
    if (!flag){
        flag = s21_create_matrix(A->rows, A->columns, result);
    }
    int pat[A->columns];
    for (int i = 0; i < A->columns; i++){
        pat[i] = 1;
    }
    double det = det_next_row_without_column(A, pat, 0, A->columns);
    printf("%lf\n", det);
    return flag;
}