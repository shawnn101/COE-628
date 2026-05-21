#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGS 100

int main() {
    char line[MAX_LINE];
    char *left_args[MAX_ARGS];
    char *right_args[MAX_ARGS];
    int pipefd[2];
    pid_t pid;

    // Read input line
    printf("Enter command: ");
    fgets(line, MAX_LINE, stdin);

    // Remove newline
    line[strcspn(line, "\n")] = '\0';

    // Split at '|'
    char *left = strtok(line, "|");
    char *right = strtok(NULL, "|");

    if (right == NULL) {
        printf("Error: No pipe found\n");
        return 1;
    }

    // Parse left command into arguments
    int i = 0;
    char *token = strtok(left, " ");
    while (token != NULL) {
        left_args[i++] = token;
        token = strtok(NULL, " ");
    }
    left_args[i] = NULL;

    // Parse right command into arguments
    i = 0;
    token = strtok(right, " ");
    while (token != NULL) {
        right_args[i++] = token;
        token = strtok(NULL, " ");
    }
    right_args[i] = NULL;

    // Create pipe
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(1);
    }

    // Fork
    pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    // Parent → Executes LEFT command
    if (pid > 0) {
        close(pipefd[0]);               // close read end
        dup2(pipefd[1], STDOUT_FILENO); // redirect stdout to pipe
        close(pipefd[1]);

        execvp(left_args[0], left_args);
        perror("execvp");
        exit(1);
    }

    // Child → Executes RIGHT command (pid == 0)
    else {
        close(pipefd[1]);               // close write end
        dup2(pipefd[0], STDIN_FILENO);  // redirect stdin from pipe
        close(pipefd[0]);

        execvp(right_args[0], right_args);
        perror("execvp");
        exit(1);
    }

    return 0;
}
