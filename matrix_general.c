#include "matrix.h"

int create_matrix(int rows, int columns, matrix_t *result) {
  if (result == NULL) return 1;
  if (rows <= 0 || columns <= 0) return 1;
  double **matrix =
      malloc(sizeof(double *) * rows + sizeof(double) * (rows * columns));
  if (matrix == NULL) return 1;

  double *ptr = (double *)(matrix + rows);
  for (int i = 0; i < rows; i++) {
    matrix[i] = ptr + (columns * i);
  }

  result->columns = columns;
  result->rows = rows;
  result->matrix = matrix;
  clear_to_zeros_matrix(result);
  return 0;
}

int eq_matrix(matrix_t *A, matrix_t *B) {
  if (A == NULL || B == NULL) return FAILURE;
  if (A->matrix == NULL || B->matrix == NULL) return FAILURE;

  int res_code = SUCCESS;
  if (A->columns != B->columns || A->rows != B->rows) {
    res_code = FAILURE;

  } else {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        double a = A->matrix[i][j], b = B->matrix[i][j];
        if ((fabs(a - b) < EPS) != 1) res_code = FAILURE;
      }
    }
  }
  return res_code;
}

void remove_matrix(matrix_t *A) {
  if (!A || !A->matrix || A->rows <= 0 || A->columns <= 0) return;

  free(A->matrix);
  A->matrix = NULL;
  A->rows = 0;
  A->columns = 0;
}

void clear_to_zeros_matrix(matrix_t *m) {
  if (m == NULL || m->matrix == NULL) return;
  for (int i = 0; i < m->rows; i++) {
    for (int j = 0; j < m->columns; j++) {
      m->matrix[i][j] = 0.0;
    }
  }
}