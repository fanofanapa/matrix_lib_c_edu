#include "matrix.h"

int transpose(matrix_t *A, matrix_t *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) return 1;

  *result = (matrix_t){0};
  int error_code = create_matrix(A->columns, A->rows, result);

  for (int i = 0; i < A->rows && error_code == 0; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[j][i] = A->matrix[i][j];
    }
  }

  return error_code;
}

static void build_minor(matrix_t *minor, matrix_t *A, int skip_row,
                        int skip_col) {
  int size = A->rows;
  int minor_row = 0;
  for (int i = 0; i < size; i++) {
    if (i == skip_row) continue;

    int minor_col = 0;

    for (int k = 0; k < size; k++) {
      if (k == skip_col) continue;

      minor->matrix[minor_row][minor_col] = A->matrix[i][k];
      minor_col++;
    }
    minor_row++;
  }
}

int determinant(matrix_t *A, double *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) return 1;
  if ((A->rows != A->columns) || (A->rows <= 0)) return 2;

  int size = A->rows;
  double det = 0.0;
  int error_code = 0;

  if (size == 1) {
    det = A->matrix[0][0];
  } else if (size == 2) {
    det = A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
  } else {
    for (int j = 0; j < size && error_code == 0; j++) {
      matrix_t minor = {0};
      error_code = create_matrix(size - 1, size - 1, &minor);

      /*
          всегда работаем от нулевой строки
          но можно улучшить - находить строку с начибольшим количеством нулей
          тогда вычисления будут быстрее
      */
      if (error_code == 0) build_minor(&minor, A, 0, j);
      double minor_det = 0;
      if (error_code == 0) {
        error_code = determinant(&minor, &minor_det);
      }

      if (error_code == 0 && j % 2 == 0) {
        det += A->matrix[0][j] * minor_det;
      } else if (error_code == 0) {
        det += -1 * A->matrix[0][j] * minor_det;
      }
      remove_matrix(&minor);
    }
  }
  if (error_code == 0) *result = det;
  return error_code;
}

int calc_complements(matrix_t *A, matrix_t *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) return 1;
  if ((A->rows != A->columns) || (A->rows <= 0)) return 2;

  int size = A->rows;
  *result = (matrix_t){0};
  int err = create_matrix(A->columns, A->rows, result);

  // базовый случай
  if (err == 0 && size == 1) {
    result->matrix[0][0] = 1.0;

  } else {
    for (int i = 0; i < size && err == 0; i++) {
      for (int j = 0; j < size && err == 0; j++) {
        matrix_t minor = {0};
        err = create_matrix(size - 1, size - 1, &minor);

        if (err == 0) build_minor(&minor, A, i, j);
        double minor_det = 0.0;
        err = determinant(&minor, &minor_det);

        if ((i + j) % 2) minor_det = -minor_det;

        if (err == 0) result->matrix[i][j] = minor_det;
        remove_matrix(&minor);
      }
    }
  }
  return err;
}

static void div_by_det(double det, matrix_t *m, matrix_t *res) {
  for (int i = 0; i < m->rows; i++) {
    for (int j = 0; j < m->columns; j++) {
      res->matrix[i][j] = m->matrix[i][j] / det;
    }
  }
}

int inverse_matrix(matrix_t *A, matrix_t *result) {
  if (A == NULL || result == NULL || A->matrix == NULL) return 1;
  if ((A->rows != A->columns) || (A->rows <= 0)) return 2;

  double det = 0.0;
  int err = determinant(A, &det);
  if (fabs(det) < EPS) err = 2;  // вырожденная матрица

  if (!err) {
    *result = (matrix_t){0};
    err = create_matrix(A->columns, A->rows, result);
  }

  matrix_t temp_res = {0};
  matrix_t temp_res_transposed = {0};

  if (!err) err = calc_complements(A, &temp_res);
  if (!err) err = transpose(&temp_res, &temp_res_transposed);
  if (!err) div_by_det(det, &temp_res_transposed, result);

  remove_matrix(&temp_res);
  remove_matrix(&temp_res_transposed);

  return err;
}