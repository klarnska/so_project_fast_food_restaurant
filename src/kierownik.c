#include <stdio.h>
#include <unistd.h>

int main(void) {
    printf("[KIEROWNIK] Uruchomiony (PID: %d)\n", getpid());
    return 0;
}
