#include <spawn.h>
#include <sys/wait.h>
#include <signal.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

extern char **environ;

#define CHILD_PROGRAM "/bin/sleep"

pid_t spawn_child() {
    pid_t pid;
    char *argv[] = {"sleep", "1000", NULL};

    if (posix_spawn(&pid, CHILD_PROGRAM, NULL, NULL, argv, environ) != 0) {
        perror("posix_spawn");
        return -1;
    }

    printf("Created child PID = %d\n", pid);
    return pid;
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s <number_of_children>\n", argv[0]);
        return 1;
    }

    int childCount = atoi(argv[1]);

    if (childCount <= 0) {
        printf("Child count must be > 0\n");
        return 1;
    }

    pid_t children[100];

    for (int i = 0; i < childCount; i++) {
        children[i] = spawn_child();
    }

    printf("Parent PID = %d\n", getpid());
    printf("Program maintains %d child processes\n", childCount);

    while (1) {

        int status;
        pid_t deadPid = waitpid(-1, &status, 0);

        if (deadPid > 0) {

            printf("Child %d finished\n", deadPid);

            for (int i = 0; i < childCount; i++) {

                if (children[i] == deadPid) {

                    printf("Starting replacement process...\n");

                    children[i] = spawn_child();

                    break;
                }
            }
        }
    }

    return 0;
}