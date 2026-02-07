CFLAGS = -Werror -Wextra -Wall -std=c11
CC = gcc
CHECK_LIBS = -lcheck -lsubunit -pthread -lm
GCOV_FLAGS = -fprofile-arcs -ftest-coverage

all : s21_matrix.a
	$(CC) $(GCC) ../tests/*.c s21_matrix.a -o test $(CHECK_LIBS)

object : utils.c s21*.c 
	$(CC) $(CFLAGS) -c $^ 

s21_matrix.a : clean object
	ar rcs s21_matrix.a *.o 

gcov_report: clean 
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c *.c 
	ar rcs s21_matrix.a *.o 
	$(CC) $(CFLAGS) $(GCOV_FLAGS) ../tests/*.c s21_matrix.a -o test $(CHECK_LIBS) $(ADD)
	./test
	gcovr -r . --html --html-details -o coverage.html

test: all
	./test

clean:
	rm -rf test *.o s21*.a *.gcno *.html *.gcda *.css

valgrind: all
	valgrind --tool=memcheck --leak-check=yes  ./test

clang-format-fix:
	mv ../materials/linters/.clang-format ../src
	clang-format -i *.c
	clang-format -i *.h
	mv ../src/.clang-format ../tests
	clang-format -i *.c
	mv ../tests/.clang-format ../materials/linters


clang-format:
	mv ../materials/linters/.clang-format ../src
	clang-format -n *.c
	clang-format -n *.h
	mv ../src/.clang-format ../tests
	clang-format -n *.c
	mv ../tests/.clang-format ../materials/linters


rebuild : clean all