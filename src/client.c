#include <stdio.h>
#include <unistd.h>

int main(void) {
    printf("[KLIENT] Uruchomiony (PID: %d)\n", getpid());
    return 0;
}
