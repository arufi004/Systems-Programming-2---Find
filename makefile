CC=gcc
CFLAGS=-I. -g -w
OBJ = find.o
%.o: %.c 
	$(CC) -c -o $@ $< $(CFLAGS)
find: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)