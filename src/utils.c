#include <stdio.h>

#include "my_matrix.h"

int my_correct_matrix(matrix_t *A) {
  int flag = 0;
  if (A == NULL || !A->rows || !A->columns) {
    flag = 1;
  }
  return flag;
}

int my_eq_sizes(matrix_t *A, matrix_t *B) {
  int flag = 0;
  if (A->rows != B->rows || A->columns != B->columns) {
    flag = 1;
  }
  return flag;
}