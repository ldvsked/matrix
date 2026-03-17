#include "my_matrix.h"

int my_determinant(matrix_t *A, double *result) {
  int flag = 0;
  int flag_1 = 0;
  if (my_correct_matrix(A)) {
    flag = 1;
  }
  if (!flag && A->rows != A->columns) {
    flag = 2;
  }
  if (!flag && A->rows == 1) {
    flag_1 = 1;
  }
  matrix_t calc_comp;
  if (!flag && !flag_1) {
    flag = my_calc_complements(A, &calc_comp);
    *result = 0;
  }
  for (int j = 0; !flag && !flag_1 && j < A->columns; j++) {
    *result += A->matrix[0][j] * (calc_comp.matrix[0][j]);
  }
  if (!flag && !flag_1) {
    my_remove_matrix(&calc_comp);
  }
  if (!flag && flag_1) {
    *result = A->matrix[0][0];
  }
  return flag;
}