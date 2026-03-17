CFLAGS = -Werror -Wextra -Wall -std=c11
CC = gcc
CHECK_LIBS = -lcheck -lsubunit -pthread -lm
GCOV_FLAGS = -fprofile-arcs -ftest-coverage

all : my_matrix.a
	$(CC) $(GCC) ../tests/*.c my_matrix.a -o test $(CHECK_LIBS)

object : utils.c my*.c 
	$(CC) $(CFLAGS) -c $^ 

my_matrix.a : clean object
	ar rcs my_matrix.a *.o 

gcov_report: clean 
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c *.c 
	ar rcs my_matrix.a *.o 
	$(CC) $(CFLAGS) $(GCOV_FLAGS) ../tests/*.c my_matrix.a -o test $(CHECK_LIBS) $(ADD)
	./test
	gcovr -r . --html --html-details -o coverage.html

test: all
	./test

clean:
	rm -rf test *.o s21*.a *.gcno *.html *.gcda *.css *.a

rebuild : clean all