CFLAGS = -Werror -Wextra -Wall 
GCC = gcc

all : main.c s21*.c useful.c 
	$(GCC) $(CFLAGS) $^ -o test

test: 
	./test

clean:
	rm -rf test