CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror 
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
LIBS = -lcheck -lsubunit -lm -lpthread

SRC_FILES = matrix_general.c \
			matrix_arithmetic.c \
			matrix_algebra.c

OBJ_FILES = $(SRC_FILES:.c=.o)

TEST_SRC = tests/main.c \
           tests/common.c \
           tests/arithmetic/test_arithmetic.c \
		   tests/general/test_general.c \
		   tests/algebra/test_algebra.c

TEST_OBJ = $(TEST_SRC:.c=.o)

TEST_EXEC = test_app

all: matrix.a

matrix.a: $(OBJ_FILES)
	ar rc matrix.a $(OBJ_FILES)
	ranlib matrix.a

%.o: %.c matrix.h
	$(CC) $(CFLAGS) -c $< -o $@

test: matrix.a $(TEST_OBJ)
	$(CC) $(CFLAGS) $(TEST_OBJ) matrix.a -o $(TEST_EXEC) $(LIBS)
	./$(TEST_EXEC)

gcov_report: clean
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(SRC_FILES) $(TEST_SRC) -o gcov_app $(LIBS)
	./gcov_app
	lcov -c -d . -o coverage.info
	genhtml coverage.info -o report

copy_clang_file:
	cp ../materials/linters/.clang-format ./
	cp ../materials/linters/.clang-format ./tests/
	cp ../materials/linters/.clang-format ./tests/algebra/
	cp ../materials/linters/.clang-format ./tests/general/
	cp ../materials/linters/.clang-format ./tests/arithmetic/

check_clang: copy_clang_file
	clang-format -n *.c *.h
	clang-format -n tests/*.c tests/*.h
	clang-format -n tests/arithmetic/*.c tests/arithmetic/*.h
	clang-format -n tests/algebra/*.c tests/algebra/*.h
	clang-format -n tests/general/*.c tests/general/*.h

format_clang: copy_clang_file
	clang-format -i *.c *.h
	clang-format -i tests/*.c tests/*.h
	clang-format -i tests/arithmetic/*.c tests/arithmetic/*.h
	clang-format -i tests/algebra/*.c tests/algebra/*.h
	clang-format -i tests/general/*.c tests/general/*.h

clean:
	rm -f *.a $(TEST_EXEC) gcov_app *.gcda *.gcno coverage.info *.o
	rm -rf report
	rm -f tests/*.o
	rm -f tests/arithmetic/*.o
	rm -f tests/algebra/*.o
	rm -f tests/general/*.o

.PHONY: all clean test gcov_report format_clang copy_clang_file check_clang