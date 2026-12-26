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

//tworzy klucz systemowy 
key_t get_ipc_key(char proj_id) {
	key_t key = ftok(".", proj_id);
	if (key == -1) {
		die("ftok failed");
	}
	return key;
}

//tworzy pamiec dzielona
int create_shm() {
key_t key = get_ipc_key(PROJ_SHM);
int shmid = shmget(key, sizeof(Shared), IPC_CREAT | IPC_EXCL | IPC_PERMS);
if (shmid == -1) {die("shmget failed (create_shm)");}
return shmid;
}

//zwraca id pamieci dzielonej 
int get_shm() {
key_t key = get_ipc_key(PROJ_SHM);
int shmid = shmget(key, sizeof(Shared), IPC_PERMS);
if (shmid == -1) {die("shmget failed (get_shm)");}
return shmid;}

//dolacza pamiec dzielona
Shared *attach_shm(int shmid) {
	Shared *state = (Shared *)shmat(shmid, NULL, 0);
	if (state == (void *)-1) {
		die("shmat failed (attach_shm)");
	}
	return (Shared *)state;
}

//odlacza pamiec dzielona
void detach_shm(Shared *state) {
if (shmdt(state) == -1) {perror("shmdt failed (detach_shm)");}
}

//usuwa pamiec dzielona
void remove_shm(int shmid){
if (shmctl(shmid, IPC_RMID, NULL)== -1) {perror("shmctl failed (remove_shm)");}
}

//tworzy semafor
int create_sem() {
	key_t key = get_ipc_key(PROJ_SEM);
	int semid = semget(key, SEM_COUNT, IPC_CREAT | IPC_EXCL | IPC_PERMS);
	if (semid == -1) {die("semget failed (create_sem)");}
return semid;
}

//zwraca id semafora
int get_sem() {
	key_t key = get_ipc_key(PROJ_SEM);
	int semid = semget(key, SEM_COUNT, IPC_PERMS);
	if (semid == -1) {die("semget failed (get_sem)");}
return semid;
}

//inicjalizuje semafor i ustawia wartosc
void init_sem(int semid, int sem_num, int val) {
	if ( semctl(semid, sem_num, SETVAL, val) == -1)
	{ 
		die("semctl failed (init_sem)");
	}
}

//opuszcza semafor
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

//podnosi semafor
void sem_signal(int semid, int sem_num) {
	struct sembuf op = {(unsigned short)sem_num, 1, 0 };
	if ( semop(semid, &op, 1) == -1) {
		die("semop failed (sem_signal)");
}
return;
}

//usuwa zasoby semafora
void remove_sem(int semid) {
	if (semctl(semid, 0, IPC_RMID) == -1) {perror("semctl failed (remove_sem)");}
};

//tworzy kolejke komunikatow
int create_msg() {
key_t key = get_ipc_key(PROJ_MSG);
int msgid = msgget(key, IPC_CREAT | IPC_EXCL | IPC_PERMS);
if (msgid == -1)  {die("msgget failed (create_msg)");}
return msgid;}

//zwraca id kolejki komunikatow
int get_msg() {
key_t key = get_ipc_key(PROJ_MSG);
int msgid = msgget(key, IPC_PERMS);
if (msgid == -1) {die("msgget failed (get_msg)");}
return msgid;
}

//usuwa zasoby kolejki komunikatow
void remove_msg(int msgid) {
if (msgctl(msgid, IPC_RMID, NULL) == -1) {perror("msgctl failed (remove_msg)");}
}


