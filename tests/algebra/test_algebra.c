#include "test_algebra.h"

#include <check.h>

#include "../common.h"

START_TEST(transpose_rect) {
  matrix_t A, R;
  create_matrix(2, 3, &A);
  fill(&A, (double[]){1, 2, 3, 4, 5, 6});

  ck_assert_int_eq(transpose(&A, &R), 0);
  ck_assert_int_eq(R.rows, 3);
  ck_assert_int_eq(R.columns, 2);
  ck_assert_double_eq(R.matrix[0][1], 4);
  ck_assert_double_eq(R.matrix[2][0], 3);
  ck_assert_double_eq(R.matrix[2][1], 6);

  remove_matrix(&A);
  remove_matrix(&R);
}
END_TEST

START_TEST(transpose_square_involution) {
  matrix_t A, T, TT;
  create_matrix(3, 3, &A);
  fill(&A, (double[]){1, 2, 3, 4, 5, 6, 7, 8, 9});

  transpose(&A, &T);
  transpose(&T, &TT);

  ck_assert_int_eq(eq_matrix(&A, &TT), SUCCESS);

  remove_matrix(&A);
  remove_matrix(&T);
  remove_matrix(&TT);
}
END_TEST

START_TEST(transpose_null) { ck_assert_int_eq(transpose(NULL, NULL), 1); }
END_TEST

START_TEST(det_1x1) {
  matrix_t A;
  create_matrix(1, 1, &A);
  A.matrix[0][0] = 7.0;
  double det = 0;
  ck_assert_int_eq(determinant(&A, &det), 0);
  ck_assert_double_eq_tol(det, 7.0, EPS);
  remove_matrix(&A);
}
END_TEST

START_TEST(det_2x2) {
  matrix_t A;
  create_matrix(2, 2, &A);
  fill(&A, (double[]){3, 8, 4, 6});
  double det = 0;
  ck_assert_int_eq(determinant(&A, &det), 0);
  ck_assert_double_eq_tol(det, -14.0, EPS);
  remove_matrix(&A);
}
END_TEST

START_TEST(det_3x3_zero) {
  matrix_t A;
  create_matrix(3, 3, &A);
  fill(&A, (double[]){1, 2, 3, 4, 5, 6, 7, 8, 9});
  double det = 0;
  ck_assert_int_eq(determinant(&A, &det), 0);
  ck_assert_double_eq_tol(det, 0.0, EPS);
  remove_matrix(&A);
}
END_TEST

START_TEST(det_3x3_nonzero) {
  matrix_t A;
  create_matrix(3, 3, &A);
  fill(&A, (double[]){2, 5, 7, 6, 3, 4, 5, -2, -3});
  double det = 0;
  ck_assert_int_eq(determinant(&A, &det), 0);
  ck_assert_double_eq_tol(det, -1.0, EPS);
  remove_matrix(&A);
}
END_TEST

START_TEST(det_non_square) {
  matrix_t A;
  create_matrix(2, 3, &A);
  double det = 0;
  ck_assert_int_eq(determinant(&A, &det), 2);
  remove_matrix(&A);
}
END_TEST

START_TEST(det_null) {
  matrix_t *A = NULL;
  double det = 0;
  ck_assert_int_eq(determinant(A, &det), 1);
  remove_matrix(A);
}
END_TEST

START_TEST(complements_1x1) {
  matrix_t A, R;
  create_matrix(1, 1, &A);
  A.matrix[0][0] = 42.0;
  ck_assert_int_eq(calc_complements(&A, &R), 0);
  ck_assert_double_eq_tol(R.matrix[0][0], 1.0, EPS);
  remove_matrix(&A);
  remove_matrix(&R);
}
END_TEST

START_TEST(complements_3x3) {
  matrix_t A, R;
  create_matrix(3, 3, &A);
  fill(&A, (double[]){1, 2, 3, 0, 4, 2, 5, 2, 1});

  ck_assert_int_eq(calc_complements(&A, &R), 0);

  double expected[] = {0, 10, -20, 4, -14, 8, -8, -2, 4};
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      ck_assert_double_eq_tol(R.matrix[i][j], expected[i * 3 + j], EPS);

  remove_matrix(&A);
  remove_matrix(&R);
}
END_TEST

START_TEST(complements_non_square) {
  matrix_t A, R;
  create_matrix(2, 3, &A);
  ck_assert_int_eq(calc_complements(&A, &R), 2);
  remove_matrix(&A);
}
END_TEST

START_TEST(complements_null) {
  matrix_t *A = NULL, *R = NULL;
  create_matrix(2, 3, A);
  ck_assert_int_eq(calc_complements(A, R), 1);
  remove_matrix(A);
}
END_TEST

START_TEST(inverse_mul_identity) {
  matrix_t A, inv, product, identity;
  create_matrix(3, 3, &A);
  fill(&A, (double[]){2, 5, 7, 6, 3, 4, 5, -2, -3});

  ck_assert_int_eq(inverse_matrix(&A, &inv), 0);
  mult_matrix(&A, &inv, &product);

  create_matrix(3, 3, &identity);
  identity.matrix[0][0] = identity.matrix[1][1] = identity.matrix[2][2] = 1.0;

  ck_assert_int_eq(eq_matrix(&product, &identity), SUCCESS);

  remove_matrix(&A);
  remove_matrix(&inv);
  remove_matrix(&product);
  remove_matrix(&identity);
}
END_TEST

START_TEST(inverse_singular) {
  matrix_t A, R;
  create_matrix(3, 3, &A);
  fill(&A, (double[]){1, 2, 3, 4, 5, 6, 7, 8, 9});
  ck_assert_int_eq(inverse_matrix(&A, &R), 2);
  remove_matrix(&A);
}
END_TEST

START_TEST(inverse_non_square) {
  matrix_t A, R;
  create_matrix(2, 3, &A);
  ck_assert_int_eq(inverse_matrix(&A, &R), 2);
  remove_matrix(&A);
}
END_TEST

START_TEST(inverse_null) {
  ck_assert_int_eq(inverse_matrix(NULL, NULL), 1);
}
END_TEST

int run_algebra_tests(void) {
  Suite *s = suite_create("matrix_algebra");
  TCase *tc = tcase_create("core");

  tcase_add_test(tc, transpose_rect);
  tcase_add_test(tc, transpose_square_involution);
  tcase_add_test(tc, transpose_null);

  tcase_add_test(tc, det_1x1);
  tcase_add_test(tc, det_2x2);
  tcase_add_test(tc, det_3x3_zero);
  tcase_add_test(tc, det_3x3_nonzero);
  tcase_add_test(tc, det_non_square);
  tcase_add_test(tc, det_null);

  tcase_add_test(tc, complements_1x1);
  tcase_add_test(tc, complements_3x3);
  tcase_add_test(tc, complements_non_square);
  tcase_add_test(tc, complements_null);

  tcase_add_test(tc, inverse_mul_identity);
  tcase_add_test(tc, inverse_singular);
  tcase_add_test(tc, inverse_non_square);
  tcase_add_test(tc, inverse_null);

  suite_add_tcase(s, tc);
  return run_suite(s);
}