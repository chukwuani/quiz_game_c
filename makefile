CC = gcc
CFLAGS = -Wall -Wextra -Werror -g

SRCS = src/main.c

build:
	$(CC) $(CFLAGS) -o quiz.exe $(SRCS)

run: build
	clear && ./quiz.exe

clean:
	rm -f quiz.exe