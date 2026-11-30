CC = cc
CFLAGS = -std=c11 -Wall -Wextra -O2
OBJECTS = main.o deque.o sort.o io.o compare.o
HEADERS = deque.h sort.h io.h compare.h

# Сборка программы из объектных файлов
lab: $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o lab

# Каждый .c компилируется отдельно в свой .o
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f *.o lab
