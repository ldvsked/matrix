#include <math.h>
#include <stdio.h>

#include "s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int flag = 0;
  if (s21_correct_matrix(A)) {
    flag = 1;
  }
  if (!flag && A->rows != A->columns) {
    flag = 2;
  }
  double det;
  flag = flag ? flag : s21_determinant(A, &det);
  if (!flag && fabs(det) < 1e-6) {
    flag = 2;
  }
  matrix_t miidle = {NULL, 0, 0};
  matrix_t miidle_1 = {NULL, 0, 0};
  flag = flag ? flag : s21_calc_complements(A, &miidle);
  flag = flag ? flag : s21_transpose(&miidle, &miidle_1);
  flag = flag ? flag : s21_mult_number(&miidle_1, 1.0 / det, result);
  s21_remove_matrix(&miidle);
  s21_remove_matrix(&miidle_1);
  return flag;
}