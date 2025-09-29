#include <stdio.h>
#include <signal.h>
#include <unistd.h>

static volatile sig_atomic_t fired = 0;

static void handler(int signum) {
    if (signum == SIGALRM) {
        printf("Hello World!\n");
        fired = 1;
    }
}

int main(void) {
    struct sigaction sa = {0};
    sa.sa_handler = handler;
    sa.sa_flags = SA_RESTART;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL) == -1) return 1;

    alarm(5);
    while (!fired) pause();

    printf("Turing was right!\n");
    return 0;
}
