#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 100
#define MAX_ARGS 10

int main(void) {

    char line[MAX_LINE];
    char *args[MAX_ARGS];
    int background;
    int i;

    while (1) {

        /* 1. Print prompt */
        printf("Your command> ");
        fflush(stdout);

        /* 2. Read input using getchar() */
        int ch, pos = 0;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            if (pos < MAX_LINE - 1) {
                line[pos++] = ch;
            }
        }
        line[pos] = '\0';

        /* Empty line  */
        if (pos == 0) continue;

        /* 3. Check for '&' */
        background = 0;
        if (line[strlen(line) - 1] == '&') {
            background = 1;
            line[strlen(line) - 1] = '\0';
        }

        /* 4. Parse command into args[] */
        i = 0;
        args[i] = line;
        i++;

        for (int j = 0; line[j] != '\0'; j++) {
            if (line[j] == ' ') {
                line[j] = '\0';
                args[i++] = &line[j + 1];
            }
        }
        args[i] = NULL;

        /* 5. fork() */
        pid_t pid = fork();

        if (pid == 0) {
            /* Child process */
            execvp(args[0], args);
            perror("exec failed");
            exit(1);
        }
        else if (pid > 0) {
            /* Parent process */
            if (!background) {
                wait(NULL);
            }
        }
        else {
            perror("fork failed");
        }
    }

    return 0;
}
