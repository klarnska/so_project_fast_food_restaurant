CC = gcc
CFLAGS = -Wall -Wextra -g

TARGETS = main kierownik kucharz obsluga klient

all: $(TARGETS)

main: src/main.c
	$(CC) $(CFLAGS) src/main.c -o main

kierownik: src/kierownik.c
	$(CC) $(CFLAGS) src/kierownik.c -o kierownik

kucharz: src/kucharz.c
	$(CC) $(CFLAGS) src/kucharz.c -o kucharz

obsluga: src/obsluga.c
	$(CC) $(CFLAGS) src/obsluga.c -o obsluga

klient: src/klient.c
	$(CC) $(CFLAGS) src/klient.c -o klient

clean:
	rm -f $(TARGETS) *.o
