#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
int main(){
    pid_t pid=fork();
    if(pid<0) return 1;
    if(pid==0){
        printf("Child: PID=%d PPID=%d\n",(int)getpid(),(int)getppid());
        exit(7);
    } else {
        int status;
        pid_t w=waitpid(pid,&status,0);
        if(w>0){
            if(WIFEXITED(status)) printf("Parent: child %d exited with %d\n",(int)w,WEXITSTATUS(status));
            else printf("Parent: child %d terminated abnormally\n",(int)w);
        }
    }
    return 0;
}
