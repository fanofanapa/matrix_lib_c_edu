#include "common.h"

int run_suite(Suite *s) {
  SRunner *sr = srunner_create(s);
  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_NORMAL);
  int failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return failed;
}

void fill(matrix_t *m, double vals[]) {
  for (int i = 0; i < m->rows; i++) {
    for (int j = 0; j < m->columns; j++) {
      int index = i * m->columns + j;
      m->matrix[i][j] = vals[index];
    }
  }
}

void assert_matrix_eq_vals(matrix_t *m, double expected[]) {
  for (int i = 0; i < m->rows; i++) {
    for (int j = 0; j < m->columns; j++) {
      int index = i * m->columns + j;
      ck_assert_double_eq_tol(m->matrix[i][j], expected[index], EPS);
    }
  }
}