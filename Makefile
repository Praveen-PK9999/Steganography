CC = gcc
CFLAGS = -Wall -Wextra -std=c11

all: main.o encode.o decode.o
	$(CC) $(CFLAGS) main.o encode.o decode.o -o steganography

main.o: main.c
	$(CC) $(CFLAGS) -c main.c

encode.o: encode.c encode.h
	$(CC) $(CFLAGS) -c encode.c

decode.o: decode.c decode.h
	$(CC) $(CFLAGS) -c decode.c

clean:
	rm -f *.o steganography