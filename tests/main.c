#include "algebra/test_algebra.h"
#include "arithmetic/test_arithmetic.h"
#include "general/test_general.h"

int main(void) {
  int failed = 0;
  failed += run_arithmetic_tests();
  failed += run_general_tests();
  failed += run_algebra_tests();

  return failed;
}