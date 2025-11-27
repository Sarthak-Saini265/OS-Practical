#include <stdio.h>
#include <stdlib.h>

int main(){
    FILE *f1 = fopen("/proc/version", "r");
    char buffer[256];
    if(f1){
        if(fgets(buffer, sizeof(buffer), f1)){
            printf("Kernel: %s", buffer);
        }
        fclose(f1);
    }
    
    FILE *f2 = fopen("/proc/cpuinfo", "r");
    if(f2){
        while(fgets(buffer, sizeof(buffer), f2)){
            printf("%s", buffer);
        }
        fclose(f2);
    }
    
    return 0;
}
