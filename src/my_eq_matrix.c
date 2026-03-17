#include <math.h>

#include "my_matrix.h"

#define SUCCESS 1
#define FAILURE 0

int my_eq_matrix(matrix_t *A, matrix_t *B) {
  int flag = SUCCESS;
  if (my_correct_matrix(A) || my_correct_matrix(B) || my_eq_sizes(A, B)) {
    flag = FAILURE;
  }
  for (int i = 0; flag && i < A->rows; i++) {
    for (int j = 0; flag && j < A->columns; j++) {
      if (!(fabs(A->matrix[i][j] - B->matrix[i][j]) < 1e-6)) {
        flag = FAILURE;
      }
    }
  }
  return flag;
}