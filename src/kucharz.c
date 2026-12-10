#include <stdio.h>
#include <unistd.h>

int main(void) {
    printf("[KUCHARZ] Uruchomiony (PID: %d)\n", getpid());
    return 0;
}
