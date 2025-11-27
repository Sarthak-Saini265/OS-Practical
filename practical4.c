#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <string.h>

int main(){
    pid_t pid = fork();
    if(pid < 0) return 1;
    if(pid == 0){
        char *args1[] = {"./sameprog", "child", NULL};
        execv(args1[0], args1);
        char *args2[] = {"/bin/echo", "Child executing different code", NULL};
        execv(args2[0], args2);
        return 0;
    } else {
        waitpid(pid, NULL, 0);
        printf("Parent resumes after child\n");
    }
    return 0;
}
