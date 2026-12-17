CC      ?= gcc
CFLAGS  ?= -O2 -Wall -Wextra -std=gnu11
LDLIBS  += -lpthread

COMMON = fb.o game.o draw.o

whack: main.o buttons.o $(COMMON)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

preview: preview.o $(COMMON)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

clean:
	rm -f *.o whack preview *.ppm

.PHONY: clean
