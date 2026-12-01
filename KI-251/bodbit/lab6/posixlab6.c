#include <spawn.h>
#include <sys/wait.h>
#include <stdio.h>

extern char **environ;

int main(void) {
    pid_t pid;
    int status;
    char *args[] = {"git", "status", NULL};

    if (posix_spawn(&pid, "/usr/bin/git", NULL, NULL, args, environ) != 0) {
        perror("posix_spawn");
        return 1;
    }

    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid");
        return 1;
    }

    if (WIFEXITED(status) && WEXITSTATUS(status) != 0) {
        fprintf(stderr, "Command failed with exit code %d\n", WEXITSTATUS(status));
        return 1;
    }

    return 0;
}