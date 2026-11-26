#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>

static char logLevel[32] = "info";
static int  logInterval  = 5;

void loadConfig(void) {
    FILE *f = fopen("config.txt", "r");
    if (!f) { perror("config.txt"); return; }

    char level[32];
    int interval;
    if (fscanf(f, "%31s %d", level, &interval) == 2) {
        strcpy(logLevel, level);
        logInterval = interval;
        printf("\n[CONFIG LOADED] logLevel: \"%s\", logInterval: %d\n\n",
               logLevel, logInterval);
    } else {
        fprintf(stderr, "Невірний формат config.txt\n");
    }
    fclose(f);
}

void handle_sigusr1(int sig) {
    (void)sig;
    loadConfig();
}

int main(void) {
    loadConfig();

    printf("PID процесу: %d\n", getpid());
    printf("Команда для перезавантаження конфігурації:\n");
    printf("  kill -USR1 %d\n\n", getpid());
    fflush(stdout);

    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = handle_sigusr1;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    while (1) {
        printf("[%s] Повідомлення системи (інтервал %d сек)...\n",
               logLevel, logInterval);
        fflush(stdout);
        sleep(logInterval);
    }
}