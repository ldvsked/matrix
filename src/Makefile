CFLAGS = -Werror -Wextra -Wall 
GCC = gcc

all : main.c s21*.c utils.c 
	$(GCC) $(CFLAGS) $^ -o test -lm

test: 
	./test

clean:
	rm -rf test

rebuild : clean all