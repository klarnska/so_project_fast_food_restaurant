#include <stdio.h>
#include <unistd.h>

int main(void) {
    printf("[OBSLUGA] Uruchomiona (PID: %d)\n", getpid());
    return 0;
}
