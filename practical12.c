#include <stdio.h>
#include <string.h>

void firstfit(int mem[], int m, int req[], int p){
    int temp[100];
    memcpy(temp, mem, m*sizeof(int));
    for(int j=0; j<p; j++){
        int r = req[j];
        int i;
        for(i=0; i<m; i++) if(temp[i]>=r){ printf("Alloc %d->block%d\n", r, i); temp[i]-=r; break; }
        if(i==m) printf("Alloc %d->NotAllocated\n", r);
    }
}

void bestfit(int mem[], int m, int req[], int p){
    int temp[100];
    memcpy(temp, mem, m*sizeof(int));
    for(int j=0; j<p; j++){
        int r = req[j];
        int best=-1;
        for(int i=0; i<m; i++) if(temp[i]>=r && (best==-1 || temp[i]<temp[best])) best=i;
        if(best==-1) printf("Alloc %d->NotAllocated\n", r);
        else { printf("Alloc %d->block%d\n", r, best); temp[best]-=r; }
    }
}

void worstfit(int mem[], int m, int req[], int p){
    int temp[100];
    memcpy(temp, mem, m*sizeof(int));
    for(int j=0; j<p; j++){
        int r = req[j];
        int worst=-1;
        for(int i=0; i<m; i++) if(temp[i]>=r && (worst==-1 || temp[i]>temp[worst])) worst=i;
        if(worst==-1) printf("Alloc %d->NotAllocated\n", r);
        else { printf("Alloc %d->block%d\n", r, worst); temp[worst]-=r; }
    }
}

int main(){
    int m;
    scanf("%d", &m);
    int mem[100];
    for(int i=0; i<m; i++) scanf("%d", &mem[i]);
    int p;
    scanf("%d", &p);
    int req[100];
    for(int i=0; i<p; i++) scanf("%d", &req[i]);
    printf("First Fit\n"); firstfit(mem, m, req, p);
    printf("Best Fit\n"); bestfit(mem, m, req, p);
    printf("Worst Fit\n"); worstfit(mem, m, req, p);
    return 0;
}
