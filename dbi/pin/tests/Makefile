CC=gcc
CXX=g++

.PHONY: all clean

all: simple simple2 udp-loopback data-exfil

simple: simple.c
	$(CC) -o simple simple.c

simple2: simple2.c
	$(CC) -o simple2 simple2.c

udp-loopback: udp-loopback.c
	$(CC) -o udp-loopback udp-loopback.c

data-exfil: data-exfil.c
	$(CC) -o data-exfil data-exfil.c

clean:
	rm -f simple
	rm -f simple2
	rm -f udp-loopback
	rm -f data-exfil

