#include <math.h>
#include <stdio.h>

#include "my_matrix.h"

int my_inverse_matrix(matrix_t *A, matrix_t *result) {
  int flag = 0;
  if (my_correct_matrix(A)) {
    flag = 1;
  }
  if (!flag && A->rows != A->columns) {
    flag = 2;
  }
  double det;
  flag = flag ? flag : my_determinant(A, &det);
  if (!flag && fabs(det) < 1e-6) {
    flag = 2;
  }
  matrix_t miidle = {NULL, 0, 0};
  matrix_t miidle_1 = {NULL, 0, 0};
  flag = flag ? flag : my_calc_complements(A, &miidle);
  flag = flag ? flag : my_transpose(&miidle, &miidle_1);
  flag = flag ? flag : my_mult_number(&miidle_1, 1.0 / det, result);
  my_remove_matrix(&miidle);
  my_remove_matrix(&miidle_1);
  return flag;
}