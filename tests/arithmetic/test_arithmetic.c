#include "test_arithmetic.h"

#include <check.h>

#include "../common.h"

START_TEST(sum_general) {
  matrix_t A = {0}, B = {0}, R = {0};
  create_matrix(2, 2, &A);
  create_matrix(2, 2, &B);
  fill(&A, (double[]){1, 2, 3, 4});
  fill(&B, (double[]){5, 6, 7, 8});

  ck_assert_int_eq(sum_matrix(&A, &B, &R), 0);
  assert_matrix_eq_vals(&R, (double[]){6, 8, 10, 12});

  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);
}
END_TEST

START_TEST(sum_commutative) {
  matrix_t A, B, R1, R2;
  create_matrix(2, 3, &A);
  create_matrix(2, 3, &B);
  fill(&A, (double[]){1, -2, 3, 0, 5, -6});
  fill(&B, (double[]){7, 8, 9, 1, 2, 3});

  sum_matrix(&A, &B, &R1);
  sum_matrix(&B, &A, &R2);
  ck_assert_int_eq(eq_matrix(&R1, &R2), SUCCESS);

  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R1);
  remove_matrix(&R2);
}
END_TEST

START_TEST(sum_size_mismatch) {
  matrix_t A, B, R;
  create_matrix(2, 2, &A);
  create_matrix(2, 3, &B);
  ck_assert_int_eq(sum_matrix(&A, &B, &R), 2);
  remove_matrix(&A);
  remove_matrix(&B);
}
END_TEST

START_TEST(sum_null) { ck_assert_int_eq(sum_matrix(NULL, NULL, NULL), 1); }
END_TEST

START_TEST(sub_general) {
  matrix_t A, B, R;
  create_matrix(2, 2, &A);
  create_matrix(2, 2, &B);
  fill(&A, (double[]){5, 6, 7, 8});
  fill(&B, (double[]){1, 2, 3, 4});

  ck_assert_int_eq(sub_matrix(&A, &B, &R), 0);
  assert_matrix_eq_vals(&R, (double[]){4, 4, 4, 4});

  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);
}
END_TEST

START_TEST(sub_self_zero) {
  matrix_t A, R, zero;
  create_matrix(3, 3, &A);
  fill(&A, (double[]){1, 2, 3, 4, 5, 6, 7, 8, 9});

  sub_matrix(&A, &A, &R);
  create_matrix(3, 3, &zero);

  ck_assert_int_eq(eq_matrix(&R, &zero), SUCCESS);

  remove_matrix(&A);
  remove_matrix(&R);
  remove_matrix(&zero);
}
END_TEST

START_TEST(sub_size_mismatch) {
  matrix_t A, B, R;
  create_matrix(3, 2, &A);
  create_matrix(2, 2, &B);
  ck_assert_int_eq(sub_matrix(&A, &B, &R), 2);
  remove_matrix(&A);
  remove_matrix(&B);
}
END_TEST

START_TEST(mult_number_general) {
  matrix_t A, R;
  create_matrix(2, 3, &A);
  fill(&A, (double[]){1, 2, 3, 4, 5, 6});

  ck_assert_int_eq(mult_number(&A, 2.0, &R), 0);
  assert_matrix_eq_vals(&R, (double[]){2, 4, 6, 8, 10, 12});

  remove_matrix(&A);
  remove_matrix(&R);
}
END_TEST

START_TEST(mult_number_zero) {
  matrix_t A, R, zero;
  create_matrix(2, 2, &A);
  fill(&A, (double[]){1, 2, 3, 4});

  mult_number(&A, 0.0, &R);
  create_matrix(2, 2, &zero);

  ck_assert_int_eq(eq_matrix(&R, &zero), SUCCESS);

  remove_matrix(&A);
  remove_matrix(&R);
  remove_matrix(&zero);
}
END_TEST

START_TEST(mult_number_negative) {
  matrix_t A, R;
  create_matrix(2, 2, &A);
  fill(&A, (double[]){1, 2, 3, 4});

  ck_assert_int_eq(mult_number(&A, -1.0, &R), 0);
  assert_matrix_eq_vals(&R, (double[]){-1, -2, -3, -4});

  remove_matrix(&A);
  remove_matrix(&R);
}
END_TEST

START_TEST(mult_number_null) {
  ck_assert_int_eq(mult_number(NULL, 2.0, NULL), 1);
}
END_TEST

START_TEST(mult_matrix_general) {
  matrix_t A, B, R;
  create_matrix(3, 2, &A);
  create_matrix(2, 3, &B);
  fill(&A, (double[]){1, 4, 2, 5, 3, 6});
  fill(&B, (double[]){1, -1, 1, 2, 3, 4});

  ck_assert_int_eq(mult_matrix(&A, &B, &R), 0);
  ck_assert_int_eq(R.rows, 3);
  ck_assert_int_eq(R.columns, 3);
  assert_matrix_eq_vals(&R, (double[]){9, 11, 17, 12, 13, 22, 15, 15, 27});

  remove_matrix(&A);
  remove_matrix(&B);
  remove_matrix(&R);
}
END_TEST

START_TEST(mult_matrix_identity) {
  matrix_t A, I, R;
  create_matrix(3, 3, &A);
  create_matrix(3, 3, &I);
  fill(&A, (double[]){1, 2, 3, 4, 5, 6, 7, 8, 9});
  I.matrix[0][0] = I.matrix[1][1] = I.matrix[2][2] = 1.0;

  mult_matrix(&I, &A, &R);
  ck_assert_int_eq(eq_matrix(&R, &A), SUCCESS);

  remove_matrix(&A);
  remove_matrix(&I);
  remove_matrix(&R);
}
END_TEST

START_TEST(mult_matrix_size_mismatch) {
  matrix_t A, B, R;
  create_matrix(2, 3, &A);
  create_matrix(2, 3, &B);
  ck_assert_int_eq(mult_matrix(&A, &B, &R), 2);
  remove_matrix(&A);
  remove_matrix(&B);
}
END_TEST

START_TEST(mult_matrix_null) {
  ck_assert_int_eq(mult_matrix(NULL, NULL, NULL), 1);
}
END_TEST

int run_arithmetic_tests(void) {
  Suite *s = suite_create("matrix_arithmetic");
  TCase *tc = tcase_create("core");

  tcase_add_test(tc, sum_general);
  tcase_add_test(tc, sum_commutative);
  tcase_add_test(tc, sum_size_mismatch);
  tcase_add_test(tc, sum_null);

  tcase_add_test(tc, sub_general);
  tcase_add_test(tc, sub_self_zero);
  tcase_add_test(tc, sub_size_mismatch);

  tcase_add_test(tc, mult_number_general);
  tcase_add_test(tc, mult_number_zero);
  tcase_add_test(tc, mult_number_negative);
  tcase_add_test(tc, mult_number_null);

  tcase_add_test(tc, mult_matrix_general);
  tcase_add_test(tc, mult_matrix_identity);
  tcase_add_test(tc, mult_matrix_size_mismatch);
  tcase_add_test(tc, mult_matrix_null);

  suite_add_tcase(s, tc);
  return run_suite(s);
}