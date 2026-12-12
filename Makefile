CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -g

TARGETS = main kierownik kucharz obsluga klient

all: $(TARGETS)

main: src/main.c src/ipc.c include/common.h
	$(CC) $(CFLAGS) src/main.c src/ipc.c -o main

kierownik: src/kierownik.c src/ipc.c include/common.h
	$(CC) $(CFLAGS) src/kierownik.c src/ipc.c -o kierownik

kucharz: src/kucharz.c src/ipc.c include/common.h
	$(CC) $(CFLAGS) src/kucharz.c src/ipc.c -o kucharz

obsluga: src/obsluga.c src/ipc.c include/common.h
	$(CC) $(CFLAGS) src/obsluga.c src/ipc.c -o obsluga

klient: src/klient.c src/ipc.c include/common.h
	$(CC) $(CFLAGS) src/klient.c src/ipc.c -o klient

clean:
	rm -f $(TARGETS) *.o
