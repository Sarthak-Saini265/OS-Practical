#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <string.h>

// 1. Same program, same code (Parent and Child run same logic)
void part1() {
    printf("\n[Part 1] Forking...\n");
    pid_t pid = fork();
    if (pid == 0) {
        printf("   Child (PID %d): I am running the same code!\n", getpid());
    } else {
        wait(NULL); // Wait for child to keep output clean
        printf("   Parent (PID %d): I ran the same code too.\n", getpid());
    }
}

// 2. Same program, different code (Child becomes a new instance)
void part2(char *program_name) {
    printf("\n[Part 2] Executing self...\n");
    pid_t pid = fork();
    if (pid == 0) {
        // The Child replaces itself with a new instance of THIS program
        // We pass "child_mode" as an argument so the new instance knows what to do
        char *args[] = {program_name, "child_mode", NULL};
        execv(program_name, args);
    } else {
        wait(NULL);
        printf("   Parent: Child has finished its separate execution.\n");
    }
}

// 3. Parent waits for child
void part3() {
    printf("\n[Part 3] Waiting simulation...\n");
    pid_t pid = fork();
    if (pid == 0) {
        printf("   Child: Working for 2 seconds...\n");
        sleep(2);
        printf("   Child: Done!\n");
    } else {
        printf("   Parent: Waiting for child...\n");
        wait(NULL);
        printf("   Parent: Resumed.\n");
    }
}

int main(int argc, char **argv) {
    // --- TRAP: CHECK IF I AM THE RE-EXECUTED CHILD ---
    if (argc > 1 && strcmp(argv[1], "child_mode") == 0) {
        printf("   [Re-exec'd Child]: I am a fresh instance of the program executing different logic!\n");
        return 0; // Exit immediately so we don't run the rest of main
    }

    // --- NORMAL PARENT EXECUTION ---
    // We use "/proc/self/exe" to get our own filename automatically
    // This prevents the "File not found" error if you rename the file
    char my_path[1024];
    readlink("/proc/self/exe", my_path, sizeof(my_path) - 1);
    my_path[sizeof(my_path) - 1] = '\0'; // Null terminate

    part1();
    part2(my_path);
    part3();

    return 0;
}
