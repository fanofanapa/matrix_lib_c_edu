#ifndef RUNNER_H
#define RUNNER_H

#include <check.h>

#include "../matrix.h"

int run_suite(Suite *s);
void fill(matrix_t *m, double vals[]);
void assert_matrix_eq_vals(matrix_t *m, double expected[]);

#endif
