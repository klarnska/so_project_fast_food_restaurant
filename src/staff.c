#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "common.h"
#include <errno.h>

static volatile sig_atomic_t sig_open = 0;
static volatile sig_atomic_t sig_close = 0;
static volatile sig_atomic_t sig_evacuate = 1;

static void handle_sig_open(int sig) {
    (void) sig;
    sig_open = 1;
}
static void handle_sig_close(int sig) {
    (void) sig;
    sig_close = 1;
}
static void handle_sig_evacuate(int sig) {
    (void) sig;
    sig_evacuate = 1;
}


int main(void) {

    return EXIT_SUCCESS;
}
