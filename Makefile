.PHONY: clean all

all: a.out

stack.o: stack.h stack.c
	cc -c -o stack.o stack.c

main.o: main.c sort.h stack.h input.h
	cc -c -o main.o main.c

sort.o: sort.c sort.h stack.h
	cc -c -o sort.o sort.c

input.o: input.h stack.h input.c sort.h
	cc -c -o input.o input.c

a.out: main.o stack.o sort.o input.o
	cc main.o stack.o sort.o input.o

clean:
	rm -rf a.out *.o
