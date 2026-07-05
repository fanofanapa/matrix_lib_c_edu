#include "test_general.h"

#include <check.h>

#include "../common.h"

START_TEST(create_basic) {
  matrix_t m;
  ck_assert_int_eq(create_matrix(3, 4, &m), 0);
  ck_assert_int_eq(m.rows, 3);
  ck_assert_int_eq(m.columns, 4);
  ck_assert_ptr_nonnull(m.matrix);

  for (int i = 0; i < m.rows; i++)
    for (int j = 0; j < m.columns; j++)
      ck_assert_double_eq(m.matrix[i][j], 0.0);

  remove_matrix(&m);
}
END_TEST

START_TEST(create_1x1) {
  matrix_t m;
  ck_assert_int_eq(create_matrix(1, 1, &m), 0);
  ck_assert_ptr_nonnull(m.matrix);
  remove_matrix(&m);
}
END_TEST

START_TEST(create_invalid_size) {
  matrix_t m;
  ck_assert_int_eq(create_matrix(0, 3, &m), 1);
  ck_assert_int_eq(create_matrix(3, 0, &m), 1);
  ck_assert_int_eq(create_matrix(-1, 2, &m), 1);
}
END_TEST

START_TEST(create_null) { ck_assert_int_eq(create_matrix(2, 2, NULL), 1); }
END_TEST

START_TEST(remove_clears_struct) {
  matrix_t m;
  create_matrix(3, 3, &m);
  remove_matrix(&m);

  ck_assert_ptr_null(m.matrix);
  ck_assert_int_eq(m.rows, 0);
  ck_assert_int_eq(m.columns, 0);
}
END_TEST

START_TEST(remove_double_safe) {
  matrix_t m;
  create_matrix(2, 2, &m);
  remove_matrix(&m);
  remove_matrix(&m);
}
END_TEST

START_TEST(remove_null) { remove_matrix(NULL); }
END_TEST

START_TEST(eq_equal) {
  matrix_t A, B;
  create_matrix(2, 2, &A);
  create_matrix(2, 2, &B);
  A.matrix[0][0] = B.matrix[0][0] = 1.5;
  A.matrix[1][1] = B.matrix[1][1] = 3.0;

  ck_assert_int_eq(eq_matrix(&A, &B), SUCCESS);

  remove_matrix(&A);
  remove_matrix(&B);
}
END_TEST

START_TEST(eq_not_equal) {
  matrix_t A, B;
  create_matrix(2, 2, &A);
  create_matrix(2, 2, &B);
  A.matrix[0][0] = 1.0;
  B.matrix[0][0] = 2.0;

  ck_assert_int_eq(eq_matrix(&A, &B), FAILURE);

  remove_matrix(&A);
  remove_matrix(&B);
}
END_TEST

START_TEST(eq_size_mismatch) {
  matrix_t A, B;
  create_matrix(2, 2, &A);
  create_matrix(2, 3, &B);

  ck_assert_int_eq(eq_matrix(&A, &B), FAILURE);

  remove_matrix(&A);
  remove_matrix(&B);
}
END_TEST

START_TEST(eq_precision) {
  matrix_t A, B;
  create_matrix(1, 1, &A);
  create_matrix(1, 1, &B);

  A.matrix[0][0] = 1.0;
  B.matrix[0][0] = 1.0 + 1e-7;
  ck_assert_int_eq(eq_matrix(&A, &B), SUCCESS);

  B.matrix[0][0] = 1.0 + 1e-5;
  ck_assert_int_eq(eq_matrix(&A, &B), FAILURE);

  remove_matrix(&A);
  remove_matrix(&B);
}
END_TEST

START_TEST(eq_null) { ck_assert_int_eq(eq_matrix(NULL, NULL), FAILURE); }
END_TEST

START_TEST(clear_zeros) {
  matrix_t m, zero;
  create_matrix(3, 3, &m);
  create_matrix(3, 3, &zero);

  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++) m.matrix[i][j] = (double)(i * 3 + j + 1);

  clear_to_zeros_matrix(&m);
  ck_assert_int_eq(eq_matrix(&m, &zero), SUCCESS);

  remove_matrix(&m);
  remove_matrix(&zero);
}
END_TEST

START_TEST(clear_null) { clear_to_zeros_matrix(NULL); }
END_TEST

int run_general_tests(void) {
  Suite *s = suite_create("matrix_general");
  TCase *tc = tcase_create("core");

  tcase_add_test(tc, create_basic);
  tcase_add_test(tc, create_1x1);
  tcase_add_test(tc, create_invalid_size);
  tcase_add_test(tc, create_null);

  tcase_add_test(tc, remove_clears_struct);
  tcase_add_test(tc, remove_double_safe);
  tcase_add_test(tc, remove_null);

  tcase_add_test(tc, eq_equal);
  tcase_add_test(tc, eq_not_equal);
  tcase_add_test(tc, eq_size_mismatch);
  tcase_add_test(tc, eq_precision);
  tcase_add_test(tc, eq_null);

  tcase_add_test(tc, clear_zeros);
  tcase_add_test(tc, clear_null);

  suite_add_tcase(s, tc);
  return run_suite(s);
}