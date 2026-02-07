CFLAGS = -Werror -Wextra -Wall -std=c11
CC = gcc
CHECK_LIBS = -lcheck -lsubunit -pthread -lm

all : s21_matrix.a
	$(CC) $(GCC) ../tests/*.c s21_matrix.a -o test $(CHECK_LIBS)

object : utils.c s21*.c 
	$(CC) $(CFLAGS) -c $^ 

s21_matrix.a : object
	ar rcs s21_matrix.a *.o 

test: all
	./test

clean:
	rm -rf test *.o s21*.a 

valgrind: all
	valgrind --tool=memcheck --leak-check=yes  ./test

rebuild : clean all