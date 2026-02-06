CFLAGS = -Werror -Wextra -Wall -std=c11
CC = gcc

all : s21_matrix.a
	$(CC) $(GCC) main.c s21_matrix.a -o test
object : utils.c s21*.c 
	$(CC) $(CFLAGS) -c $^ 

s21_matrix.a : object
	ar rcs s21_matrix.a *.o 

test: all
	./test

clean:
	rm -rf test *.o s21*.a 

rebuild : clean all