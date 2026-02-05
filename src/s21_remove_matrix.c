#include "s21_matrix.h"
#include<stdlib.h>

void s21_remove_matrix(matrix_t *A) {
    free(A -> matrix[0]);
    free(A -> matrix);
    A -> rows = 0;
    A -> columns = 0;
}