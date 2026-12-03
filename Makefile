CFLAGS = -Wall -Wextra

lab: main.o deque.o sort.o io.o compare.o
	cc $(CFLAGS) main.o deque.o sort.o io.o compare.o -o lab

main.o: main.c io.h deque.h
	cc $(CFLAGS) -c main.c

deque.o: deque.c deque.h
	cc $(CFLAGS) -c deque.c

sort.o: sort.c sort.h deque.h
	cc $(CFLAGS) -c sort.c

io.o: io.c io.h deque.h sort.h compare.h
	cc $(CFLAGS) -c io.c

compare.o: compare.c compare.h io.h deque.h sort.h
	cc $(CFLAGS) -c compare.c

clean:
	rm -f *.o lab
