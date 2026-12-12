#include "common.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h> 
#include <sys/sem.h>
#include <sys/shm.h>

void die(const char *msg) {
perror(msg);
exit(EXIT_FAILURE);
} 

key_t get_ipc_key(char proj_id) {
	key_t key = ftok(".", proj_id);
	if (key == -1) {
		die("ftok failed");
	}
	return key;
}

int create_shm() {return 0;}
int get_shm() {return 0;}
Shared *attach_shm(int shmid){return NULL;}
void detach_shm(Shared *state) {return;};
void remove_shm(int shmid){return;}


int create_sem() {
	key_t key = get_ipc_key('S');
	int semid = semget(key, SEM_COUNT, IPC_CREAT | IPC_EXCL | IPC_PERMS);
	if (semid == -1) {die("semget failed (create_sem)");}
return semid;
}

int get_sem() {
	key_t key = get_ipc_key('S');
	int semid = semget(key, SEM_COUNT, IPC_PERMS);
	if (semid == -1) {die("semget failed (get_sem)");}
return semid;
}

void init_sem(int semid, int sem_num, int val) {
	if ( semctl(semid, sem_num, SETVAL, val) == -1)
	{
		die("semctl failed (init_sem)");
	}
}

int sem_wait(int semid, int sem_num, int flags) {
	struct sembuf op = { (unsigned short)sem_num, -1, (short) flags };
	if ( semop(semid, &op, 1) == -1) {
		if (errno != EINTR && errno != EAGAIN) {
			perror("semop failed (wait)");
		}
		return -1;
	}
	return 0;
}

void sem_signal(int semid, int sem_num) {
	struct sembuf op = {(unsigned short)sem_num, 1, 0 };
	if ( semop(semid, &op, 1) == -1) {
		die("semop failed (sem_signal)");
}
return;
}

void remove_sem(int semid) {
	if (semctl(semid, 0, IPC_RMID) == -1) {die("semctl failed (remove_sem)");}
};

int create_msg() {return 0;}
int get_msg() {return 0;}
void remove_msg() {return;}


