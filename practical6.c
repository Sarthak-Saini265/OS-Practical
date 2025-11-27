#include <stdio.h>
#include <stdlib.h>

int main(){
    FILE *f = fopen("/proc/meminfo", "r");
    char line[256];
    if(f){
        while(fgets(line, sizeof(line), f)){
            printf("%s", line);
        }
        fclose(f);
    }
    return 0;
}
