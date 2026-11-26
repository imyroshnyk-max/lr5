#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <execinfo.h>

void handle_sigquit(int sig) {
    (void)sig;
    void *buffer[50];
    const char *header = "\n--- Stack Trace (SIGQUIT) ---\n";
    write(STDOUT_FILENO, header, strlen(header));

    int n = backtrace(buffer, 50);
    backtrace_symbols_fd(buffer, n, STDOUT_FILENO);
}

int main(void) {
    printf("Програму запущено. PID процесу: %d\n", getpid());
    printf("Команда для надсилання сигналу з іншого терміналу:\n");
    printf("  kill -3 %d\n\n", getpid());
    printf("Очікування сигналу... (Натисніть Ctrl+\\ у цьому терміналі для перевірки)\n");

    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = handle_sigquit;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGQUIT, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    while (1) sleep(1);     /* вихід: Ctrl+C */
    return 0;
}