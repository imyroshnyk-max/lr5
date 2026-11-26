#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>
#include <limits.h>
#include <sys/stat.h>

#define VERSION "1.0.0"
#define AUTHOR  "Мирошник Іван"
#define NAME    "pwd_79_10"

static void print_help(void) {
    printf("Використання: %s [-L | -P] [ОПЦІЇ]\n", NAME);
    printf("Виводить ім'я поточної робочої директорії.\n\n");
    printf("  -L         Вивести логічний шлях (з $PWD, враховуючи символічні лінки)\n");
    printf("  -P         Вивести фізичний шлях (розкриваючи всі символічні лінки)\n");
    printf("  --help     Показати цю допомогу та завершити роботу\n");
    printf("  --version  Показати версію утиліти\n");
    printf("  --author   Показати ім'я та прізвище розробника\n");
}

/* Перевіряє, що $PWD дійсно вказує на поточну директорію */
static int pwd_is_valid(const char *pwd) {
    struct stat a, b;
    if (!pwd || pwd[0] != '/') return 0;
    if (stat(pwd, &a) != 0 || stat(".", &b) != 0) return 0;
    return a.st_dev == b.st_dev && a.st_ino == b.st_ino;
}

int main(int argc, char *argv[]) {
    int physical = 0;   /* за замовчуванням -L */
    int opt;

    static struct option long_opts[] = {
        {"help",    no_argument, NULL, 'h'},
        {"version", no_argument, NULL, 'v'},
        {"author",  no_argument, NULL, 'a'},
        {0, 0, 0, 0}
    };

    while ((opt = getopt_long(argc, argv, "LP", long_opts, NULL)) != -1) {
        switch (opt) {
            case 'L': physical = 0; break;
            case 'P': physical = 1; break;
            case 'h': print_help(); return 0;
            case 'v': printf("%s версія %s\n", NAME, VERSION); return 0;
            case 'a': printf("Розробник: %s\n", AUTHOR); return 0;
            default:
                fprintf(stderr, "Спробуйте '%s --help'.\n", NAME);
                return 1;
        }
    }

    if (physical) {
        char *path = realpath(".", NULL);
        if (!path) { perror("realpath"); return 1; }
        printf("%s\n", path);
        free(path);
    } else {
        const char *pwd = getenv("PWD");
        if (pwd_is_valid(pwd)) {
            printf("%s\n", pwd);
        } else {                       /* запасний варіант */
            char buf[PATH_MAX];
            if (!getcwd(buf, sizeof buf)) { perror("getcwd"); return 1; }
            printf("%s\n", buf);
        }
    }
    return 0;
}