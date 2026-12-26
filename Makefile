CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -g

TARGETS = main manager cook client staff

all: $(TARGETS)

main: src/main.c src/ipc.c include/common.h
	$(CC) $(CFLAGS) src/main.c src/ipc.c -o main

manager: src/manager.c src/ipc.c include/common.h
	$(CC) $(CFLAGS) src/manager.c src/ipc.c -o manager

cook: src/cook.c src/ipc.c include/common.h
	$(CC) $(CFLAGS) src/cook.c src/ipc.c -o cook

staff: src/staff.c src/ipc.c include/common.h
	$(CC) $(CFLAGS) src/staff.c src/ipc.c -o staff

client: src/client.c src/ipc.c include/common.h
	$(CC) $(CFLAGS) src/client.c src/ipc.c -o client

clean:
	rm -f $(TARGETS) *.o
