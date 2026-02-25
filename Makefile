# Define Compiler
CC      = gcc

## Define flags

#CFLAGS  = -std=c99 -Wall -Wshadow -Wvla -g -pedantic -fstack-protector-strong --param ssp-buffer-size=1

#CFLAGS  = -std=c99 -Wall -Wshadow -Werror -Wvla -g -pedantic -fstack-protector-strong --param ssp-buffer-size=1


## if you want to compile with the -O3 flag, comment the preceding CFLAGS and
## uncomment the following CFLAGS

 CFLAGS        = -std=c99 -Wall -Wshadow  -Wvla -O3 -pedantic -fstack-protector-strong --param ssp-buffer-size=1

## Build rule to build executable

a9: a9.o answer09.o
	$(CC) $(CFLAGS) a9.o answer09.o -o a9

## rule to test with argument option 0

test1: a9
	./a9

## rule to test with argument option 1

test2: a9
	./a9

test3: a9
	./a9

## rule to test all

test_all: test3 test1 test2

## rule to run valgrind

memory: a9
	valgrind --log-file=log0.txt ./a9
	valgrind --log-file=log1.txt ./a9

## rule to clean up object files and executable so that you can rebuild

clean:
	rm -f a9.o answer09.o a9

## rule to compile .c to .o

%.o: %.c
	$(CC) $(CFLAGS) -c $<
