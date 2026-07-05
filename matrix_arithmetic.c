#include "matrix.h"

static int base_matrix_process(matrix_t *A, matrix_t *B, matrix_t *result,
                               double (*action)(double, double)) {
  if (A == NULL || B == NULL || result == NULL) return 1;
  if (A->matrix == NULL || B->matrix == NULL) return 1;
  if (A->columns != B->columns || A->rows != B->rows) return 2;

  *result = (matrix_t){0};
  int error_code = create_matrix(A->rows, A->columns, result);

  for (int i = 0; i < A->rows && error_code == 0; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = action(A->matrix[i][j], B->matrix[i][j]);
    }
  }
  return error_code;
}

static double sum_doubles(double a, double b) { return a + b; }

static double sub_doubles(double a, double b) { return a - b; }

int sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  return base_matrix_process(A, B, result, &sum_doubles);
}

int sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  return base_matrix_process(A, B, result, &sub_doubles);
}

int mult_number(matrix_t *A, double number, matrix_t *result) {
  if (A == NULL || result == NULL) return 1;
  if (A->matrix == NULL) return 1;

  *result = (matrix_t){0};
  int error_code = create_matrix(A->rows, A->columns, result);

  for (int i = 0; i < A->rows && error_code == 0; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] * number;
    }
  }
  return error_code;
}

int mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (A == NULL || B == NULL || result == NULL) return 1;
  if (A->matrix == NULL || B->matrix == NULL) return 1;
  if (A->columns != B->rows) return 2;

  *result = (matrix_t){0};
  int error_code = create_matrix(A->rows, B->columns, result);

  for (int i = 0; i < result->rows && error_code == 0; i++) {
    for (int j = 0; j < result->columns; j++) {
      result->matrix[i][j] = 0;

      for (int k = 0; k < A->columns; k++) {
        result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
      }
    }
  }
  return error_code;
}