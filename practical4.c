// Same program, same code
#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>

void same_program_same_code() {
    pid_t pid = fork();
    if (pid < 0) return;
    if (pid == 0) {
        printf("child: pid=%d\n", getpid());
    } else {
        printf("parent: pid=%d child=%d\n", getpid(), pid);
    }
}

// Same program, different code
#include <string.h>

void same_program_different_code(int argc, char **argv) {
    if (argc > 1 && strcmp(argv[1], "child") == 0) {
        printf("re-exec'd child: pid=%d argv[1]=%s\n", getpid(), argv[1]);
        return;
    }
    pid_t pid = fork();
    if (pid < 0) return;
    if (pid == 0) {
        char *args[] = {"/proc/self/exe", "child", NULL};
        execv(args[0], args);
    } else {
        printf("parent: pid=%d child=%d\n", getpid(), pid);
    }
}

// Parent waits for child before terminating
void parent_waits_for_child() {
    pid_t pid = fork();
    if (pid < 0) return;
    if (pid == 0) {
        printf("child: starting work pid=%d\n", getpid());
        sleep(2);
        printf("child: finished work\n");
    } else {
        waitpid(pid, NULL, 0);
        printf("parent: child finished, parent resumes\n");
    }
}

int main(int argc, char **argv) {
    printf("\n--- Same program, same code ---\n");
    same_program_same_code();

    printf("\n--- Same program, different code ---\n");
    same_program_different_code(argc, argv);

    printf("\n--- Parent waits for child before terminating ---\n");
    parent_waits_for_child();

    return 0;
}
