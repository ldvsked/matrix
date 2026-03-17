#include <stdio.h>
#include <stdlib.h>

#include "my_matrix.h"

void my_remove_matrix(matrix_t *A) {
  if (A != NULL) {
    if (A->matrix != NULL) {
      if (A->matrix[0] != NULL) {
        free(A->matrix[0]);
      }
      free(A->matrix);
      A->matrix = NULL;
    }
    A->rows = 0;
    A->columns = 0;
  }
}