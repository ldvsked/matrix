CFLAGS = -Werror -Wextra -Wall 
GCC = gcc

all : main.c s21_create_matrix.c s21_remove_matrix.c s21_eq_matrix.c
	$(GCC) $(CFLAGS) $^ -o test

test: 
	./test

clean:
	rm -rf test